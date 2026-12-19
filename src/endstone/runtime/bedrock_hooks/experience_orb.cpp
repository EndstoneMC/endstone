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

#include "bedrock/world/actor/item/experience_orb.h"

#include "bedrock/world/actor/player/player.h"
#include "endstone/core/actor/actor.h"
#include "endstone/core/player.h"
#include "endstone/runtime/hook.h"

void ExperienceOrb::playerTouch(Player &player)
{
    auto &state = player.getEntity().getComponent<endstone::core::EndstoneServerPlayerComponent>();
    state.touching_experience_orb = this;
    ENDSTONE_HOOK_CALL_ORIGINAL(&ExperienceOrb::playerTouch, this, player);
    state.touching_experience_orb = nullptr;
    if (auto *component = getEntity().tryGetComponent<endstone::core::EndstoneActorComponent>(); component) {
        component->pickup_event = nullptr;
    }
}
