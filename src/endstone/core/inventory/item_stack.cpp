// Copyright (c) 2024, The Endstone Project. (https://endstone.dev) All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "endstone/core/inventory/item_stack.h"

#include "bedrock/world/item/item.h"
#include "bedrock/world/item/registry/item_registry_manager.h"
#include "endstone/core/inventory/item_factory.h"
#include "endstone/core/inventory/item_metas.h"
#include "endstone/core/inventory/meta/item_meta.h"
#include "endstone/core/inventory/recipe.h"
#include "endstone/core/nbt.h"

namespace endstone::core {

EndstoneItemStack::EndstoneItemStack(const ::ItemStackBase &item) : item_(item) {}

EndstoneItemStack::EndstoneItemStack(const EndstoneItemStack &other) : item_(other.item_) {}

EndstoneItemStack &EndstoneItemStack::operator=(const EndstoneItemStack &other)
{
    if (this != &other) {
        item_ = ItemInstance(other.item_);
    }
    return *this;
}

std::unique_ptr<ItemStack::Impl> EndstoneItemStack::clone() const
{
    return std::make_unique<EndstoneItemStack>(*this);
}

const ItemType &EndstoneItemStack::getType() const
{
    return getType(&item_);
}

void EndstoneItemStack::setType(ItemTypeId type)
{
    if (getType() == type) {
        return;
    }
    if (type == ItemType::Air) {
        item_ = ItemInstance();
        return;
    }
    Preconditions::checkArgument(ItemType::get(type) != nullptr, "Unknown item type: {}", type);
    if (item_.isNull()) {
        item_ = ItemInstance(std::string(type), 1, 0, nullptr);
        return;
    }
    const auto old_type = getType().getId();
    auto user_data = item_.hasUserData() ? item_.getUserData()->clone() : nullptr;
    item_.reinit(std::string(type), getAmount(), getData());
    if (user_data) {
        item_.setUserData(std::move(user_data));
    }
    if (hasItemMeta()) {
        adjustTagForItemMeta(old_type);
    }
}

void EndstoneItemStack::adjustTagForItemMeta(ItemTypeId old_type)
{
    const auto old_meta = EndstoneItemFactory::instance().getItemMeta(old_type);
    const auto new_meta = getItemMeta();
    auto tag = item_.getUserData()->clone();
    if (old_meta) {
        old_meta->getExtras().applyToItem(*tag);
    }
    if (new_meta) {
        new_meta->getExtras().applyToItem(*tag);
    }
    item_.setUserData(tag->isEmpty() ? nullptr : std::move(tag));
}

int EndstoneItemStack::getAmount() const
{
    return !item_.isNull() ? item_.getCount() : 0;
}

void EndstoneItemStack::setAmount(int amount)
{
    Preconditions::checkArgument(amount >= 1 && amount <= 0xff, "Item stack amount must be between 1 to 255, got {}.",
                                 amount);
    item_.set(amount & 0xff);
}

int EndstoneItemStack::getData() const
{
    return !item_.isNull() ? item_.getAuxValue() : 0;
}

void EndstoneItemStack::setData(const int data)
{
    const auto aux_value = static_cast<std::int16_t>(data & 0x7fff);
    if (item_.isNull()) {
        return;
    }
    item_.setAuxValue(aux_value);
}

std::string EndstoneItemStack::getTranslationKey() const
{
    if (item_.isNull()) {
        return "item.air.name";
    }
    return item_.getDescriptionId();
}

int EndstoneItemStack::getMaxStackSize() const
{
    if (item_.isNull()) {
        return 0;
    }
    return item_.getMaxStackSize();
}

bool EndstoneItemStack::isSimilar(const Impl &other) const
{
    if (&other == this) {
        return true;
    }
    const auto &rhs = static_cast<const EndstoneItemStack &>(other);
    if (&item_ == &rhs.item_) {
        return true;
    }
    if (getType() != rhs.getType() || getData() != rhs.getData()) {
        return false;
    }
    return hasItemMeta() ? rhs.hasItemMeta() && item_.getUserData()->equals(*rhs.item_.getUserData())
                         : !rhs.hasItemMeta();
}

Nullable<ItemMeta> EndstoneItemStack::getItemMeta() const
{
    return getItemMeta(&item_);
}

bool EndstoneItemStack::hasItemMeta() const
{
    return hasItemMeta(&item_) && !EndstoneItemFactory::instance().equals(getItemMeta(), nullptr);
}

bool EndstoneItemStack::setItemMeta(const Nullable<ItemMeta> &meta)
{
    return setItemMeta(&item_, meta);
}

CompoundTag EndstoneItemStack::getNbt() const
{
    const auto *tag = item_.getUserData();
    if (!tag) {
        return {};
    }
    auto result = nbt::fromMinecraft(*tag);
    return result.get<CompoundTag>();
}

void EndstoneItemStack::setNbt(const CompoundTag &nbt)
{
    if (item_.isNull()) {
        return;
    }
    if (nbt.empty()) {
        item_.setUserData(nullptr);
        return;
    }
    auto tag = nbt::toMinecraft(endstone::nbt::Tag{nbt});
    item_.setUserData(std::unique_ptr<::CompoundTag>(static_cast<::CompoundTag *>(tag.release())));
}

bool EndstoneItemStack::matchesItemType(const std::vector<ItemTypeId> &item_types) const
{
    const auto registry = ::ItemRegistryManager::getItemRegistry();
    std::vector<::ItemDescriptor> alternatives;
    for (const auto &item_type : item_types) {
        if (const auto entry = registry.getItem(std::string(item_type)); !entry.isNull()) {
            alternatives.emplace_back(*entry.get(), ::ItemDescriptor::ANY_AUX_VALUE);
        }
    }
    return EndstoneRecipeChoice::test(item_, alternatives);
}

bool EndstoneItemStack::matchesItem(const std::vector<ItemStack> &items) const
{
    std::vector<::ItemDescriptor> alternatives;
    for (const auto &item : items) {
        const auto stack = toMinecraft(item);
        alternatives.emplace_back(*stack.getItem(), stack.getAuxValue());
    }
    return EndstoneRecipeChoice::test(item_, alternatives);
}

::ItemStack EndstoneItemStack::toMinecraft(const ItemStack &item)
{
    const auto &impl = static_cast<const EndstoneItemStack &>(*item.impl_);
    if (impl.item_.isNull()) {
        return ::ItemStack::EMPTY_ITEM;
    }
    return ::ItemStack(impl.item_);
}

ItemStack EndstoneItemStack::fromMinecraft(const ::ItemStackBase &item)
{
    return ItemStack(std::make_unique<EndstoneItemStack>(item));
}

const ItemType &EndstoneItemStack::getType(const ItemStackBase *item)
{
    return (item && *item) ? *ItemType::get(item->getItem()->getFullItemName()) : *ItemType::get(ItemType::Air);
}

Nullable<ItemMeta> EndstoneItemStack::getItemMeta(const ItemStackBase *item)
{
    const auto &type = getType(item);
    if (!hasItemMeta(item)) {
        return EndstoneItemFactory::instance().getItemMeta(getType(item));
    }
    return EndstoneItemMetas::getItemMetaDetails(type).fromItemStack(*item);
}

bool EndstoneItemStack::hasItemMeta(const ItemStackBase *item)
{
    return item != nullptr && !item->isNull() && item->getUserData() != nullptr && !item->getUserData()->isEmpty();
}

bool EndstoneItemStack::setItemMeta(ItemStackBase *item, const Nullable<ItemMeta> &meta)
{
    if (item == nullptr || item->isNull()) {
        return false;
    }

    if (EndstoneItemFactory::instance().equals(meta, nullptr)) {
        item->setUserData(nullptr);
        return true;
    }

    const auto &type = getType(item);
    if (!EndstoneItemFactory::instance().isApplicable(meta, type)) {
        return false;
    }

    const auto item_meta = EndstoneItemFactory::instance().asMetaFor(meta.value(), type);
    if (!item_meta) {
        return true;
    }

    if (auto &m = item_meta->getExtras(); !m.isEmpty()) {
        auto tag = item->hasUserData() ? item->getUserData()->clone() : std::make_unique<::CompoundTag>();
        m.applyToItem(*tag);
        item->setUserData(std::move(tag));
    }

    return true;
}
}  // namespace endstone::core
