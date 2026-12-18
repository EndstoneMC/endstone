

# File attribute.h

[**File List**](files.md) **>** [**attribute**](dir_5bd322557a2ad4dbfaf5ca599d780f7c.md) **>** [**attribute.h**](attribute_8h.md)

[Go to the documentation of this file](attribute_8h.md)


```C++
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
class Attribute {
public:
    static inline const auto Health = AttributeId::minecraft("health");

    static inline const auto FollowRange = AttributeId::minecraft("follow_range");

    static inline const auto KnockbackResistance = AttributeId::minecraft("knockback_resistance");

    static inline const auto MovementSpeed = AttributeId::minecraft("movement");

    static inline const auto UnderwaterMovementSpeed = AttributeId::minecraft("underwater_movement");

    static inline const auto LavaMovementSpeed = AttributeId::minecraft("lava_movement");

    static inline const auto AttackDamage = AttributeId::minecraft("attack_damage");

    static inline const auto Absorption = AttributeId::minecraft("absorption");

    static inline const auto Luck = AttributeId::minecraft("luck");

    static inline const auto JumpStrength = AttributeId::minecraft("jump_strength");

    static inline const auto PlayerHunger = AttributeId::minecraft("player.hunger");

    static inline const auto PlayerSaturation = AttributeId::minecraft("player.saturation");

    static inline const auto PlayerExhaustion = AttributeId::minecraft("player.exhaustion");

    static inline const auto PlayerLevel = AttributeId::minecraft("player.level");

    static inline const auto PlayerExperience = AttributeId::minecraft("player.experience");

    static inline const auto ZombieSpawnReinforcements = AttributeId::minecraft("zombie.spawn_reinforcements");
};
}  // namespace endstone
```


