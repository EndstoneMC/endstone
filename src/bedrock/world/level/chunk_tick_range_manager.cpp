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

#include "bedrock/world/level/chunk_tick_range_manager.h"

#include "bedrock/symbol.h"

bool ChunkTickRangeManager::isChunkInTickRange(const ChunkPos &chunk_pos, const Dimension &dimension,
                                               bool should_server_generate, float server_build_ratio,
                                               int chunk_view_radius, int num_active_users) const
{
    return BEDROCK_CALL(&ChunkTickRangeManager::isChunkInTickRange, this, chunk_pos, dimension, should_server_generate,
                        server_build_ratio, chunk_view_radius, num_active_users);
}
