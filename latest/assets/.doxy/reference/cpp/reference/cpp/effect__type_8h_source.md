

# File effect\_type.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**potion**](dir_3aeea1eb013bc4968668ceaff3f9e2f0.md) **>** [**effect\_type.h**](effect__type_8h.md)

[Go to the documentation of this file](effect__type_8h.md)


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

#include <string>

#include "endstone/identifier.h"

namespace endstone {
using EffectId = Identifier<class EffectType>;
class EffectType {
public:
    static inline const auto Speed = EffectId::minecraft("speed");

    static inline const auto Slowness = EffectId::minecraft("slowness");

    static inline const auto Haste = EffectId::minecraft("haste");

    static inline const auto MiningFatigue = EffectId::minecraft("mining_fatigue");

    static inline const auto Strength = EffectId::minecraft("strength");

    static inline const auto InstantHealth = EffectId::minecraft("instant_health");

    static inline const auto InstantDamage = EffectId::minecraft("instant_damage");

    static inline const auto JumpBoost = EffectId::minecraft("jump_boost");

    static inline const auto Nausea = EffectId::minecraft("nausea");

    static inline const auto Regeneration = EffectId::minecraft("regeneration");

    static inline const auto Resistance = EffectId::minecraft("resistance");

    static inline const auto FireResistance = EffectId::minecraft("fire_resistance");

    static inline const auto WaterBreathing = EffectId::minecraft("water_breathing");

    static inline const auto Invisibility = EffectId::minecraft("invisibility");

    static inline const auto Blindness = EffectId::minecraft("blindness");

    static inline const auto NightVision = EffectId::minecraft("night_vision");

    static inline const auto Hunger = EffectId::minecraft("hunger");

    static inline const auto Weakness = EffectId::minecraft("weakness");

    static inline const auto Poison = EffectId::minecraft("poison");

    static inline const auto Wither = EffectId::minecraft("wither");

    static inline const auto HealthBoost = EffectId::minecraft("health_boost");

    static inline const auto Absorption = EffectId::minecraft("absorption");

    static inline const auto Saturation = EffectId::minecraft("saturation");

    static inline const auto Levitation = EffectId::minecraft("levitation");

    static inline const auto FatalPoison = EffectId::minecraft("fatal_poison");

    static inline const auto ConduitPower = EffectId::minecraft("conduit_power");

    static inline const auto SlowFalling = EffectId::minecraft("slow_falling");

    static inline const auto BadOmen = EffectId::minecraft("bad_omen");

    static inline const auto HeroOfTheVillage = EffectId::minecraft("village_hero");

    static inline const auto Darkness = EffectId::minecraft("darkness");

    static inline const auto TrialOmen = EffectId::minecraft("trial_omen");

    static inline const auto WindCharged = EffectId::minecraft("wind_charged");

    static inline const auto Weaving = EffectId::minecraft("weaving");

    static inline const auto Oozing = EffectId::minecraft("oozing");

    static inline const auto Infested = EffectId::minecraft("infested");

    static inline const auto RaidOmen = EffectId::minecraft("raid_omen");

    static inline const auto BreathOfTheNautilus = EffectId::minecraft("breath_of_the_nautilus");

    static inline const auto Freezing = EffectId::minecraft("freezing");
};
}  // namespace endstone
```


