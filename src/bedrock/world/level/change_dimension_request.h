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

#include "bedrock/core/math/vec3.h"
#include "bedrock/nbt/compound_tag.h"
#include "bedrock/util/rotation_command_utils.h"
#include "bedrock/world/level/dimension/vanilla_dimensions.h"
#include "bedrock/world/level/dimension_change_source.h"

class ChangeDimensionRequest {
public:
    enum class State : int {
        PrepareRegion,
        WaitingForChunks,
        WaitingForRespawn,
    };
    ChangeDimensionRequest() = default;
    ChangeDimensionRequest(DimensionType from_id, DimensionType to_id, Vec3 from_location, Vec3 to_location,
                           bool calculate_portal_position, bool respawn, DimensionChangeSource change_source)
        : from_dimension_id(from_id), to_dimension_id(to_id), from_location(from_location), to_location(to_location),
          calculate_portal_position(calculate_portal_position), respawn(respawn), change_source(change_source)
    {
    }

    State state = State::PrepareRegion;
    DimensionType from_dimension_id = VanillaDimensions::Undefined;
    DimensionType to_dimension_id = VanillaDimensions::Undefined;
    Vec3 from_location{0.0F, 0.0F, 0.0F};
    Vec3 to_location{0.0F, 0.0F, 0.0F};
    bool calculate_portal_position = false;
    bool respawn = false;
    DimensionChangeSource change_source = DimensionChangeSource::Unknown;
    std::unique_ptr<CompoundTag> agent_tag = nullptr;
};
