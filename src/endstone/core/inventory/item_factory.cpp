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

#include "endstone/core/inventory/item_factory.h"

#include "bedrock/world/item/item_instance.h"
#include "endstone/check.h"
#include "endstone/core/inventory/item_metas.h"
#include "endstone/core/inventory/item_stack.h"
#include "endstone/core/inventory/meta/item_meta.h"

namespace endstone::core {
EndstoneItemFactory &EndstoneItemFactory::instance()
{
    static EndstoneItemFactory factory;
    return factory;
}

Nullable<ItemMeta> EndstoneItemFactory::getItemMeta(const ItemTypeId type) const
{
    return getItemMeta(type, nullptr);
}

bool EndstoneItemFactory::isApplicable(const Nullable<ItemMeta> &meta, const ItemTypeId type) const
{
    if (!meta) {
        return false;
    }
    return meta->getExtras().applicableTo(type);
}

static bool equals0(const ItemMeta &meta1, const ItemMeta &meta2)
{
    auto &e1 = meta1.getExtras();
    auto &e2 = meta2.getExtras();
    return e1.equalsCommon(meta2) && e1.notUncommon(meta2) && e2.notUncommon(meta1);
}

bool EndstoneItemFactory::equals(const Nullable<ItemMeta> &meta1, const Nullable<ItemMeta> &meta2) const
{
    if (meta1 == meta2) {
        return true;
    }
    if (!meta1) {
        return meta2->getExtras().isEmpty();
    }
    if (!meta2) {
        return meta1->getExtras().isEmpty();
    }
    return equals0(*meta1, *meta2);
}

Nullable<ItemMeta> EndstoneItemFactory::asMetaFor(const NotNull<ItemMeta> &meta, ItemTypeId type) const
{
    Preconditions::checkArgument(meta.get() != nullptr, "ItemMeta cannot be null");
    return getItemMeta(type, meta);
}

Nullable<ItemMeta> EndstoneItemFactory::getItemMeta(const ItemTypeId &type, const Nullable<ItemMeta> &meta) const
{
    return EndstoneItemMetas::getItemMetaDetails(type).fromItemMeta(type, meta);
}
}  // namespace endstone::core
