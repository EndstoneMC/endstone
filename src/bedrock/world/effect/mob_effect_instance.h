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

#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/world/effect/effect_duration.h"
#include "bedrock/world/effect/mob_effect.h"

class MobEffectInstance {
public:
    static constexpr unsigned int NO_EFFECT = 0xFFFFFFFF;  // Endstone: constexpr, BDS has a data symbol

    MobEffectInstance();
    [[nodiscard]] unsigned int getId() const { return id_; }

private:
    unsigned int id_;
    EffectDuration duration_;
    std::optional<EffectDuration> duration_easy_;
    std::optional<EffectDuration> duration_normal_;
    std::optional<EffectDuration> duration_hard_;
    int amplifier_;
    std::vector<MobEffectInstance> effects_;
    bool display_on_screen_texture_animation_;
    bool is_counter_paused_this_tick_;
    bool ambient_;
    bool effect_visible_;
    bool is_leveled_;
    MobEffect::FactorCalculationData factor_calculation_data_;
};
BEDROCK_STATIC_ASSERT_SIZE(MobEffectInstance, 168, 160);
