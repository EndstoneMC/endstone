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

#include <array>
#include <cstdint>
#include <memory>
#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/common_types.h"
#include "bedrock/platform/threading/mutex_details.h"
#include "bedrock/world/level/chunk/sub_chunk_storage.h"

class LevelChunkBiomes {
public:
    std::array<BiomeIdType, 256> two_d_biomes;
    std::vector<std::unique_ptr<SubChunkStorage<Biome>>> biome_subchunks;
    Bedrock::Threading::SharedMutex biomes_mutex;
    std::uint16_t three_d_biome_stack_size;
};
BEDROCK_STATIC_ASSERT_SIZE(LevelChunkBiomes, 552, 688);
