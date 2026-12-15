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

#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/forward.h"

namespace endstone::core {

struct ActivationRangeConfig {
    int animal_activation_range = 0;
    int monster_activation_range = 0;
    int raider_activation_range = 0;
    int flying_monster_activation_range = 0;
    int water_activation_range = 0;
    int villager_activation_range = 0;
    int wake_up_inactive_animals = 4;
    int wake_up_inactive_animals_every = 60 * 20;
    int wake_up_inactive_animals_for = 5 * 20;
    int wake_up_inactive_monsters = 8;
    int wake_up_inactive_monsters_every = 20 * 20;
    int wake_up_inactive_monsters_for = 5 * 20;
    int wake_up_inactive_villagers = 4;
    int wake_up_inactive_villagers_every = 30 * 20;
    int wake_up_inactive_villagers_for = 5 * 20;
    int wake_up_inactive_flying = 8;
    int wake_up_inactive_flying_every = 10 * 20;
    int wake_up_inactive_flying_for = 5 * 20;
    bool tick_inactive_villagers = true;
    bool ignore_spectator_activation = false;
};

class ActivationRange {
public:
    static void activateEntities(::Level &level);
    static void tickChunkEntities(const LevelChunk &chunk, const std::vector<WeakEntityRef> &entities);
};

}  // namespace endstone::core
