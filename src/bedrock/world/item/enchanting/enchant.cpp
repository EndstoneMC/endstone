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

#include "bedrock/world/item/enchanting/enchant.h"

#include <utility>

#include "bedrock/symbol.h"

int Enchant::getMinLevel() const
{
    return 1;
}

int Enchant::getMaxLevel() const
{
    return definition_.max_level;
}

bool Enchant::canEnchant(int slot, bool allow_non_vanilla) const
{
    // If we’re allowing “non-vanilla” enchants, everything’s permitted
    if (allow_non_vanilla) {
        return true;
    }
    // Otherwise, vanilla rules only: item must declare at least one slot
    if (slot == NONE) {
        return false;
    }

    if (slot & definition_.primary_slots || slot & definition_.secondary_slots) {
        return true;
    }
    return false;
}

std::string Enchant::getDescriptionId() const
{
    return description_;
}

const HashedString &Enchant::getStringId() const
{
    return string_id_;
}

EnchantmentType Enchant::getEnchantType() const
{
    return definition_.type;
}

const Enchant *Enchant::getEnchant(const EnchantmentType &type)
{
    const auto &enchants = getEnchants();
    if (enchants.size() > std::to_underlying(type)) {
        return enchants[std::to_underlying(type)].get();
    }
    return nullptr;
}

const Enchant *Enchant::getEnchantFromName(const HashedString &name)
{
    static auto &registry = *BEDROCK_VAR(EnchantmentRegistry *, "EnchantmentRegistry::instanceMutable::me");
    auto type = EnchantmentType::NumEnchantments;
    if (const auto it = registry.enchant_name_to_type_.find(name); it != registry.enchant_name_to_type_.end()) {
        const auto index = std::to_underlying(it->second);
        if (registry.enchants_.size() > index && registry.enchants_[index]) {
            type = registry.enchants_[index]->getEnchantType();
        }
    }
    return getEnchant(type);
}

const std::vector<std::unique_ptr<Enchant>> &Enchant::getEnchants()
{
    static auto &registry = *BEDROCK_VAR(EnchantmentRegistry *, "EnchantmentRegistry::instanceMutable::me");
    return registry.enchants_;
}
