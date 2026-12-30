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

#include "bedrock/world/effect/mob_effect.h"

#include <memory>

#include "bedrock/symbol.h"

MobEffect *MobEffect::getById(std::uint32_t id)
{
    if (id >= NUM_EFFECTS) {
        return nullptr;
    }
    static auto *effects = BEDROCK_VAR(std::unique_ptr<MobEffect> *, "MobEffect::mMobEffects");
    return effects[id].get();
}

const MobEffect *MobEffect::getByName(const std::string &name)
{
    for (std::uint32_t id = 0; id < NUM_EFFECTS; ++id) {
        if (const auto *effect = getById(id); effect && effect->getResourceName() == name) {
            return effect;
        }
    }
    return nullptr;
}
