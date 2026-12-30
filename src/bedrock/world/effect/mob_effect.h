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

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

#include "bedrock/core/math/color.h"
#include "bedrock/core/string/string_hash.h"
#include "bedrock/world/effect/effect_duration.h"

class Actor;
class BaseAttributeMap;

class MobEffect {
public:
    static constexpr std::size_t NUM_EFFECTS = 39;
    static constexpr int UNKNOWN_EFFECT = 0;
    static constexpr int DARKNESS_EFFECT_FACTOR_PADDING_DURATION = 22;
    struct FactorCalculationData {
        int padding_duration;
        float factor_start;
        float factor_target;
        float factor_current;
        std::function<void(FactorCalculationData &, EffectDuration)> update_fn;
        int ticks_active;
        float factor_previous_frame;
        bool had_effect_last_tick;
        bool had_applied;
    };

    virtual ~MobEffect() = default;
    virtual void applyEffects(Actor &, EffectDuration, int) const = 0;
    virtual void removeEffects(BaseAttributeMap &) const = 0;

    static MobEffect *getById(std::uint32_t id);
    static const MobEffect *getByName(const std::string &name);

    [[nodiscard]] std::uint32_t getId() const { return id_; }
    [[nodiscard]] const std::string &getResourceName() const { return resource_name_; }
    [[nodiscard]] bool isVisible() const { return effect_visible_; }

private:
    std::uint32_t id_;
    bool is_harmful_;
    Color color_;
    HashedString particle_effect_id_;
    HashedString particle_effect_ambient_id_;
    std::string description_id_;
    int icon_;
    float duration_modifier_;
    bool is_disabled_;
    std::string resource_name_;
    std::string icon_name_;
    bool effect_visible_;
    // ...
};
