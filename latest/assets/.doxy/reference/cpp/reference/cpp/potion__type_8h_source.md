

# File potion\_type.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**potion**](dir_3aeea1eb013bc4968668ceaff3f9e2f0.md) **>** [**potion\_type.h**](potion__type_8h.md)

[Go to the documentation of this file](potion__type_8h.md)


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
using PotionId = Identifier<class PotionType>;
class PotionType {
    static constexpr std::string_view Minecraft = "minecraft:potion_type";

public:
    static inline const auto Water = PotionId(Minecraft, "water");
    static inline const auto Mundane = PotionId(Minecraft, "mundane");
    static inline const auto LongMundane = PotionId(Minecraft, "long_mundane");
    static inline const auto Thick = PotionId(Minecraft, "thick");
    static inline const auto Awkward = PotionId(Minecraft, "awkward");
    static inline const auto Nightvision = PotionId(Minecraft, "nightvision");
    static inline const auto LongNightvision = PotionId(Minecraft, "long_nightvision");
    static inline const auto Invisibility = PotionId(Minecraft, "invisibility");
    static inline const auto LongInvisibility = PotionId(Minecraft, "long_invisibility");
    static inline const auto Leaping = PotionId(Minecraft, "leaping");
    static inline const auto LongLeaping = PotionId(Minecraft, "long_leaping");
    static inline const auto StrongLeaping = PotionId(Minecraft, "strong_leaping");
    static inline const auto FireResistance = PotionId(Minecraft, "fire_resistance");
    static inline const auto LongFireResistance = PotionId(Minecraft, "long_fire_resistance");
    static inline const auto Swiftness = PotionId(Minecraft, "swiftness");
    static inline const auto LongSwiftness = PotionId(Minecraft, "long_swiftness");
    static inline const auto StrongSwiftness = PotionId(Minecraft, "strong_swiftness");
    static inline const auto Slowness = PotionId(Minecraft, "slowness");
    static inline const auto LongSlowness = PotionId(Minecraft, "long_slowness");
    static inline const auto StrongSlowness = PotionId(Minecraft, "strong_slowness");
    static inline const auto WaterBreathing = PotionId(Minecraft, "water_breathing");
    static inline const auto LongWaterBreathing = PotionId(Minecraft, "long_water_breathing");
    static inline const auto Healing = PotionId(Minecraft, "healing");
    static inline const auto StrongHealing = PotionId(Minecraft, "strong_healing");
    static inline const auto Harming = PotionId(Minecraft, "harming");
    static inline const auto StrongHarming = PotionId(Minecraft, "strong_harming");
    static inline const auto Poison = PotionId(Minecraft, "poison");
    static inline const auto LongPoison = PotionId(Minecraft, "long_poison");
    static inline const auto StrongPoison = PotionId(Minecraft, "strong_poison");
    static inline const auto Regeneration = PotionId(Minecraft, "regeneration");
    static inline const auto LongRegeneration = PotionId(Minecraft, "long_regeneration");
    static inline const auto StrongRegeneration = PotionId(Minecraft, "strong_regeneration");
    static inline const auto Strength = PotionId(Minecraft, "strength");
    static inline const auto LongStrength = PotionId(Minecraft, "long_strength");
    static inline const auto StrongStrength = PotionId(Minecraft, "strong_strength");
    static inline const auto Weakness = PotionId(Minecraft, "weakness");
    static inline const auto LongWeakness = PotionId(Minecraft, "long_weakness");
    static inline const auto Wither = PotionId(Minecraft, "wither");
    static inline const auto TurtleMaster = PotionId(Minecraft, "turtle_master");
    static inline const auto LongTurtleMaster = PotionId(Minecraft, "long_turtle_master");
    static inline const auto StrongTurtleMaster = PotionId(Minecraft, "strong_turtle_master");
    static inline const auto SlowFalling = PotionId(Minecraft, "slow_falling");
    static inline const auto LongSlowFalling = PotionId(Minecraft, "long_slow_falling");
    static inline const auto WindCharged = PotionId(Minecraft, "wind_charged");
    static inline const auto Weaving = PotionId(Minecraft, "weaving");
    static inline const auto Oozing = PotionId(Minecraft, "oozing");
    static inline const auto Infested = PotionId(Minecraft, "infested");
    static inline const auto Freezing = PotionId(Minecraft, "freezing");
    static inline const auto LongFreezing = PotionId(Minecraft, "long_freezing");
};
}  // namespace endstone
```


