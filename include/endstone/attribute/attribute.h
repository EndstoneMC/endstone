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

#include "endstone/identifier.h"

namespace endstone {
using AttributeId = Identifier<class Attribute>;
/**
 * @brief All attribute types.
 */
class Attribute {
public:
    /** @brief Health of an entity. */
    static inline const auto Health = AttributeId::minecraft("health");

    /** @brief Range at which an entity will follow others. */
    static inline const auto FollowRange = AttributeId::minecraft("follow_range");

    /** @brief Resistance of an entity to knockback. */
    static inline const auto KnockbackResistance = AttributeId::minecraft("knockback_resistance");

    /** @brief Movement speed of an entity. */
    static inline const auto MovementSpeed = AttributeId::minecraft("movement");

    /** @brief Movement speed of an entity underwater. */
    static inline const auto UnderwaterMovementSpeed = AttributeId::minecraft("underwater_movement");

    /** @brief Movement speed of an entity in lava. */
    static inline const auto LavaMovementSpeed = AttributeId::minecraft("lava_movement");

    /** @brief Attack damage of an entity. */
    static inline const auto AttackDamage = AttributeId::minecraft("attack_damage");

    /** @brief Absorption of an entity. */
    static inline const auto Absorption = AttributeId::minecraft("absorption");

    /** @brief Luck bonus of an entity. */
    static inline const auto Luck = AttributeId::minecraft("luck");

    /** @brief Strength with which an entity will jump. */
    static inline const auto JumpStrength = AttributeId::minecraft("jump_strength");

    /** @brief Hunger level of a player. */
    static inline const auto PlayerHunger = AttributeId::minecraft("player.hunger");

    /** @brief Saturation level of a player. */
    static inline const auto PlayerSaturation = AttributeId::minecraft("player.saturation");

    /** @brief Exhaustion level of a player. */
    static inline const auto PlayerExhaustion = AttributeId::minecraft("player.exhaustion");

    /** @brief Experience level of a player. */
    static inline const auto PlayerLevel = AttributeId::minecraft("player.level");

    /** @brief Progress toward the next experience level of a player. */
    static inline const auto PlayerExperience = AttributeId::minecraft("player.experience");

    /** @brief Chance of a zombie to spawn reinforcements. */
    static inline const auto ZombieSpawnReinforcements = AttributeId::minecraft("zombie.spawn_reinforcements");
};
}  // namespace endstone
