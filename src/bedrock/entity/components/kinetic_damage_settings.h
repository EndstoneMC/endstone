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

#include <cstdint>
#include <optional>

#include "bedrock/bedrock.h"
#include "bedrock/shared_types/versionless/float_range.h"

struct KineticEffectConditions {
    float min_speed;
    float min_relative_speed;
    std::int16_t max_duration;
};
BEDROCK_STATIC_ASSERT_SIZE(KineticEffectConditions, 12, 12);

struct KineticDamageSettings {
    std::optional<KineticEffectConditions> damage_conditions;
    std::optional<KineticEffectConditions> knockback_conditions;
    std::optional<KineticEffectConditions> dismount_conditions;
    SharedTypes::FloatRange reach;
    std::optional<SharedTypes::FloatRange> creative_reach;
    float hitbox_margin;
    float damage_modifier;
    float damage_multiplier;
    std::uint16_t delay;
};
BEDROCK_STATIC_ASSERT_SIZE(KineticDamageSettings, 84, 84);
