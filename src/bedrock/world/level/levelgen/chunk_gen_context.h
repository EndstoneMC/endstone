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
#include "bedrock/core/math/vec3.h"
#include "bedrock/world/level/chunk_pos.h"
#include "bedrock/world/level/dimension/dimension_type.h"
#include "bedrock/world/level/level_seed.h"

struct ChunkGenPlayerSnapshot {
    Vec3 position;
    float velocity_x;
    float velocity_z;
};
BEDROCK_STATIC_ASSERT_SIZE(ChunkGenPlayerSnapshot, 20, 20);

struct ChunkGenContext {
    ChunkPos chunk_position;
    std::optional<ChunkGenPlayerSnapshot> nearest_player;
    DimensionType dimension;
    LevelSeed64 world_seed;
    std::int32_t concurrent_chunks;
    std::int32_t queue_depth;
    bool was_loaded_from_disk;
};
BEDROCK_STATIC_ASSERT_SIZE(ChunkGenContext, 64, 64);
