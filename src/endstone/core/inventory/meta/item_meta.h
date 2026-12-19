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

#pragma once

#include <memory>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>

#include "bedrock/world/item/enchanting/enchant.h"
#include "bedrock/world/item/item.h"
#include "endstone/core/enchantments/enchantment.h"
#include "endstone/core/inventory/item_metas.h"
#include "endstone/core/nbt.h"
#include "endstone/core/server.h"
#include "endstone/core/type.h"
#include "endstone/inventory/item_type.h"
#include "endstone/inventory/meta/item_meta.h"

namespace endstone::core {
class ItemMetaExtras {
public:
    virtual ~ItemMetaExtras() = default;
    [[nodiscard]] virtual bool isEmpty() const = 0;
    virtual void applyToItem(::CompoundTag &tag) const = 0;
    [[nodiscard]] virtual bool applicableTo(ItemTypeId type) const = 0;
    [[nodiscard]] virtual bool equalsCommon(const ItemMeta &meta) const = 0;
    [[nodiscard]] virtual bool notUncommon(const ItemMeta &meta) const = 0;

private:
    template <typename Interface>
        requires std::is_base_of_v<ItemMeta, Interface>
    friend class EndstoneItemMetaBase;

    std::string display_name_;
    std::vector<std::string> lore_;
    std::unordered_map<std::string, int> enchantments_;
    int repair_cost_ = 0;
    int damage_ = 0;
    bool unbreakable_ = false;
};

template <typename Interface>
    requires std::is_base_of_v<ItemMeta, Interface>
class EndstoneItemMetaBase : public Interface, public ItemMetaExtras {
public:
    using InterfaceType = Interface;

    explicit EndstoneItemMetaBase(const Nullable<ItemMeta> &meta)
    {
        if (!meta) {
            return;
        }
        const auto &m = meta->getExtras();
        display_name_ = m.display_name_;
        lore_ = m.lore_;
        enchantments_ = m.enchantments_;
        repair_cost_ = m.repair_cost_;
        damage_ = m.damage_;
        unbreakable_ = m.unbreakable_;
    }

    explicit EndstoneItemMetaBase(const ::CompoundTag &tag)
    {
        if (const auto *display = tag.getCompound(ItemStackBase::TAG_DISPLAY)) {
            if (const auto &display_name = display->getString(ItemStackBase::TAG_DISPLAY_NAME); !display_name.empty()) {
                display_name_ = display_name;
            }
            if (const auto *lines = display->getList(ItemStackBase::TAG_LORE)) {
                lore_.clear();
                for (auto i = 0; i < lines->size(); i++) {
                    lore_.emplace_back(lines->getString(i));
                }
            }
        }
        if (const auto *enchants = tag.getList(ItemStackBase::TAG_ENCHANTS)) {
            enchantments_ = buildEnchantments(*enchants);
        }
        if (const auto repair_cost = tag.getInt(ItemStackBase::TAG_REPAIR_COST)) {
            repair_cost_ = repair_cost;
        }
        if (const auto unbreakable = tag.getBoolean(ItemStackBase::TAG_UNBREAKABLE)) {
            unbreakable_ = unbreakable;
        }
        if (const auto damage = tag.getInt(::Item::TAG_DAMAGE)) {
            damage_ = damage;
        }
    }

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(Interface); }

    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override { return core::isInstanceOf(*this, target); }

    [[nodiscard]] bool hasDisplayName() const override { return !display_name_.empty(); }

    [[nodiscard]] std::string getDisplayName() const override { return display_name_; }

    void setDisplayName(std::optional<std::string> name) override { display_name_ = std::move(name.value_or("")); }

    [[nodiscard]] bool hasLore() const override { return !lore_.empty(); }

    [[nodiscard]] std::vector<std::string> getLore() const override { return lore_; }

    void setLore(std::optional<std::vector<std::string>> lore) override
    {
        if (!lore.has_value() || lore.value().empty()) {
            lore_.clear();
        }
        else {
            lore_ = std::move(lore.value());
        }
    }

    [[nodiscard]] bool hasEnchants() const override { return !enchantments_.empty(); }

    [[nodiscard]] bool hasEnchant(EnchantmentId id) const override
    {
        if (!hasEnchants()) {
            return false;
        }
        return enchantments_.contains(std::string(id));
    }

    [[nodiscard]] int getEnchantLevel(EnchantmentId id) const override
    {
        auto it = enchantments_.find(std::string(id));
        return it != enchantments_.end() ? it->second : 0;
    }

    [[nodiscard]] std::unordered_map<NotNull<Enchantment>, int> getEnchants() const override
    {
        if (hasEnchants()) {
            std::unordered_map<NotNull<Enchantment>, int> enchants;
            for (const auto &[id, lvl] : enchantments_) {
                if (const auto enchantment = Enchantment::get(EnchantmentId(id))) {
                    enchants.emplace(enchantment.value(), lvl);
                }
            }
            return enchants;
        }
        return {};
    }

    bool addEnchant(EnchantmentId id, int level, bool force) override
    {
        const auto ench = Enchantment::get(id);
        if (!ench) {
            return false;
        }
        if (force || level >= ench->getStartLevel() && level <= ench->getMaxLevel()) {
            const auto old = getEnchantLevel(id);
            enchantments_[std::string(id)] = level;
            return old == 0 || old != level;
        }
        return false;
    }

    bool removeEnchant(EnchantmentId id) override { return enchantments_.erase(std::string(id)) > 0; }

    void removeEnchants() override { enchantments_.clear(); }

    [[nodiscard]] bool hasConflictingEnchant(EnchantmentId id) const override
    {
        const auto ench = Enchantment::get(id);
        if (!ench || enchantments_.empty()) {
            return false;
        }
        for (const auto &key : enchantments_ | std::views::keys) {
            const auto enchant = Enchantment::get(EnchantmentId(key));
            if (!enchant) {
                continue;
            }
            if (enchant->conflictsWith(ench.value())) {
                return true;
            }
        }
        return false;
    }

    [[nodiscard]] bool isUnbreakable() const override { return unbreakable_; }

    void setUnbreakable(bool unbreakable) override { unbreakable_ = unbreakable; }

    [[nodiscard]] bool hasDamage() const override { return damage_ > 0; }

    [[nodiscard]] int getDamage() const override { return damage_; }

    void setDamage(int damage) override { damage_ = damage; }

    [[nodiscard]] bool hasRepairCost() const override { return repair_cost_ > 0; }

    [[nodiscard]] int getRepairCost() const override { return repair_cost_; }

    void setRepairCost(int cost) override { repair_cost_ = cost; }

    [[nodiscard]] const ItemMetaExtras &getExtras() const override { return *this; }

    [[nodiscard]] bool isEmpty() const override
    {
        return !(hasDisplayName() || hasLore() || hasEnchants() || hasRepairCost() || isUnbreakable() || hasDamage());
    }

    void applyToItem(::CompoundTag &tag) const override
    {
        if (auto *display = tag.getCompound(ItemStackBase::TAG_DISPLAY)) {
            display->remove(ItemStackBase::TAG_DISPLAY_NAME);
            display->remove(ItemStackBase::TAG_LORE);
        }
        if (hasDisplayName()) {
            setDisplayTag(tag, ItemStackBase::TAG_DISPLAY_NAME, std::make_unique<::StringTag>(getDisplayName()));
        }
        if (hasLore()) {
            setDisplayTag(tag, ItemStackBase::TAG_LORE, createStringList(getLore()));
        }

        applyEnchantments(enchantments_, tag);

        tag.remove(ItemStackBase::TAG_REPAIR_COST);
        if (hasRepairCost()) {
            tag.putInt(ItemStackBase::TAG_REPAIR_COST, getRepairCost());
        }

        tag.remove(ItemStackBase::TAG_UNBREAKABLE);
        if (isUnbreakable()) {
            tag.putBoolean(ItemStackBase::TAG_UNBREAKABLE, isUnbreakable());
        }

        tag.remove(::Item::TAG_DAMAGE);
        if (hasDamage()) {
            tag.putInt(::Item::TAG_DAMAGE, getDamage());
        }
    }

    [[nodiscard]] bool applicableTo(ItemTypeId type) const override
    {
        if (type == ItemType::Air) {
            return false;
        }
        if constexpr (std::is_same_v<Interface, ItemMeta>) {
            return true;
        }
        else {
            return EndstoneItemMetas::getItemMetaDetails(type).getMetaType() == typeid(Interface);
        }
    }

    [[nodiscard]] bool equalsCommon(const ItemMeta &meta) const override
    {
        const auto &that = meta.getExtras();
        return (hasDisplayName() ? meta.hasDisplayName() && display_name_ == that.display_name_
                                 : !meta.hasDisplayName())                                                            //
            && (hasEnchants() ? meta.hasEnchants() && enchantments_ == that.enchantments_ : !meta.hasEnchants())      //
            && (lore_ == that.lore_)                                                                                  //
            && (hasRepairCost() ? meta.hasRepairCost() && repair_cost_ == that.repair_cost_ : !meta.hasRepairCost())  //
            && (isUnbreakable() == meta.isUnbreakable())                                                              //
            && (hasDamage() ? meta.hasDamage() && damage_ == that.damage_ : !meta.hasDamage());                       //
    }

    [[nodiscard]] bool notUncommon(const ItemMeta &meta) const override { return true; }

private:
    static std::unique_ptr<::ListTag> createStringList(const std::vector<std::string> &list)
    {
        auto list_tag = std::make_unique<::ListTag>();
        for (const auto &value : list) {
            list_tag->add(std::make_unique<::StringTag>(value));
        }
        return list_tag;
    }

    static void setDisplayTag(::CompoundTag &tag, std::string key, std::unique_ptr<::Tag> value)
    {
        auto *display = tag.getCompound(ItemStackBase::TAG_DISPLAY);
        if (!display) {
            display = tag.putCompound(ItemStackBase::TAG_DISPLAY, std::make_unique<::CompoundTag>());
        }
        display->put(std::move(key), std::move(value));
    }

    static std::unordered_map<std::string, int> buildEnchantments(const ::ListTag &tag)
    {
        std::unordered_map<std::string, int> enchantments;
        tag.forEachCompoundTag([&](const ::CompoundTag &enchant_tag) {
            auto type = enchant_tag.getShort("id");
            auto lvl = enchant_tag.getShort("lvl") & 0xffff;
            const auto *enchant = Enchant::getEnchant(static_cast<EnchantmentType>(type));
            if (!enchant) {
                EndstoneServer::getInstance().getLogger().warning(
                    "Unknown enchantment type {} on an item, it will be dropped when the item meta is applied.", type);
                return;
            }
            const auto id = EnchantmentId::minecraft(enchant->getStringId().getStringView());
            if (const auto ench = Enchantment::get(id)) {
                enchantments[std::string(ench->getId())] = lvl;
            }
            else {
                EndstoneServer::getInstance().getLogger().warning(
                    "Unknown enchantment {} on an item, it will be dropped when the item meta is applied.", id);
            }
        });
        return enchantments;
    }

    static void applyEnchantments(const std::unordered_map<std::string, int> &enchantments, ::CompoundTag &tag)
    {
        tag.remove(ItemStackBase::TAG_ENCHANTS);
        if (enchantments.empty()) {
            return;
        }

        auto list = std::make_unique<::ListTag>();
        for (const auto &[id, lvl] : enchantments) {
            const auto ench = Enchantment::get(EnchantmentId(id));
            if (!ench) {
                continue;
            }
            const auto &handle = static_cast<const EndstoneEnchantment &>(*ench).getHandle();
            auto subtag = std::make_unique<::CompoundTag>();
            subtag->putShort("id", static_cast<std::int16_t>(handle.getEnchantType()));
            subtag->putShort("lvl", static_cast<std::int16_t>(lvl));
            list->add(std::move(subtag));
        }
        tag.put(ItemStackBase::TAG_ENCHANTS, std::move(list));
    }
};

class EndstoneItemMeta : public EndstoneItemMetaBase<ItemMeta> {
public:
    using Base = EndstoneItemMetaBase;
    using Base::Base;

    [[nodiscard]] NotNull<ItemMeta> clone() const override { return std::make_shared<EndstoneItemMeta>(*this); }
};
}  // namespace endstone::core
