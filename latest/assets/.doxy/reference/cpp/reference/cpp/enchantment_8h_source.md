

# File enchantment.h

[**File List**](files.md) **>** [**enchantments**](dir_5154bf3e53eefb0e1f350f5612107967.md) **>** [**enchantment.h**](enchantment_8h.md)

[Go to the documentation of this file](enchantment_8h.md)


```C++
// Copyright (c) 2023, The Endstone Project. (https://endstone.dev) All Rights Reserved.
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

#include "endstone/registry.h"

namespace endstone {
class ItemStack;
using EnchantmentId = Identifier<class Enchantment>;
class Enchantment : public Registry<Enchantment>::Type {
public:
    ENDSTONE_REGISTRY_TYPE(Enchantment)
    static inline const auto Protection = EnchantmentId::minecraft("protection");

    static inline const auto FireProtection = EnchantmentId::minecraft("fire_protection");

    static inline const auto FeatherFalling = EnchantmentId::minecraft("feather_falling");

    static inline const auto BlastProtection = EnchantmentId::minecraft("blast_protection");

    static inline const auto ProjectileProtection = EnchantmentId::minecraft("projectile_protection");

    static inline const auto Thorns = EnchantmentId::minecraft("thorns");

    static inline const auto Respiration = EnchantmentId::minecraft("respiration");

    static inline const auto DepthStrider = EnchantmentId::minecraft("depth_strider");

    static inline const auto AquaAffinity = EnchantmentId::minecraft("aqua_affinity");

    static inline const auto Sharpness = EnchantmentId::minecraft("sharpness");

    static inline const auto Smite = EnchantmentId::minecraft("smite");

    static inline const auto BaneOfArthropods = EnchantmentId::minecraft("bane_of_arthropods");

    static inline const auto Knockback = EnchantmentId::minecraft("knockback");

    static inline const auto FireAspect = EnchantmentId::minecraft("fire_aspect");

    static inline const auto Looting = EnchantmentId::minecraft("looting");

    static inline const auto Efficiency = EnchantmentId::minecraft("efficiency");

    static inline const auto SilkTouch = EnchantmentId::minecraft("silk_touch");

    static inline const auto Unbreaking = EnchantmentId::minecraft("unbreaking");

    static inline const auto Fortune = EnchantmentId::minecraft("fortune");

    static inline const auto Power = EnchantmentId::minecraft("power");

    static inline const auto Punch = EnchantmentId::minecraft("punch");

    static inline const auto Flame = EnchantmentId::minecraft("flame");

    static inline const auto Infinity = EnchantmentId::minecraft("infinity");

    static inline const auto LuckOfTheSea = EnchantmentId::minecraft("luck_of_the_sea");

    static inline const auto Lure = EnchantmentId::minecraft("lure");

    static inline const auto FrostWalker = EnchantmentId::minecraft("frost_walker");

    static inline const auto Mending = EnchantmentId::minecraft("mending");

    static inline const auto CurseOfBinding = EnchantmentId::minecraft("binding");

    static inline const auto CurseOfVanishing = EnchantmentId::minecraft("vanishing");

    static inline const auto Impaling = EnchantmentId::minecraft("impaling");

    static inline const auto Riptide = EnchantmentId::minecraft("riptide");

    static inline const auto Loyalty = EnchantmentId::minecraft("loyalty");

    static inline const auto Channeling = EnchantmentId::minecraft("channeling");

    static inline const auto Multishot = EnchantmentId::minecraft("multishot");

    static inline const auto Piercing = EnchantmentId::minecraft("piercing");

    static inline const auto QuickCharge = EnchantmentId::minecraft("quick_charge");

    static inline const auto SoulSpeed = EnchantmentId::minecraft("soul_speed");

    static inline const auto SwiftSneak = EnchantmentId::minecraft("swift_sneak");

    static inline const auto WindBurst = EnchantmentId::minecraft("wind_burst");

    static inline const auto Density = EnchantmentId::minecraft("density");

    static inline const auto Breach = EnchantmentId::minecraft("breach");

    static inline const auto Lunge = EnchantmentId::minecraft("lunge");

    [[nodiscard]] virtual int getMaxLevel() const = 0;

    [[nodiscard]] virtual int getStartLevel() const = 0;

    [[nodiscard]] virtual bool conflictsWith(const NotNull<Enchantment> &other) const = 0;

    [[nodiscard]] virtual bool canEnchantItem(const ItemStack &item) const = 0;
};
}  // namespace endstone
```


