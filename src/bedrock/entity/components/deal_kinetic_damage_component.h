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
#include <functional>
#include <vector>

#include <entt/core/type_info.hpp>

#include "bedrock/bedrock.h"
#include "bedrock/entity/components/kinetic_damage_settings.h"
#include "bedrock/platform/brstd/flat_map.h"
#include "bedrock/world/actor/actor_unique_id.h"
#include "bedrock/world/item/equipment_slot.h"

struct DealKineticDamageComponent {
    KineticDamageSettings settings;
    HandSlot hand_slot;
    std::uint32_t ticks;
    brstd::flat_map<ActorUniqueID, unsigned int, std::less<ActorUniqueID>, std::vector<ActorUniqueID>,
                    std::vector<unsigned int>>
        hit_entities;
};
BEDROCK_STATIC_ASSERT_SIZE(DealKineticDamageComponent, 144, 144);
static_assert(entt::type_hash<DealKineticDamageComponent>::value() == 0x6B006DFE);
