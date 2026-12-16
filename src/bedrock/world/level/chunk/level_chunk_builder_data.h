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

#include <atomic>
#include <cstddef>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/core/math/vec3.h"
#include "bedrock/forward.h"
#include "bedrock/platform/threading/mutex_details.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/chunk/chunk_state.h"
#include "bedrock/world/level/chunk_pos.h"

namespace std {
template <>
struct hash<std::pair<ChunkPos, ChunkState>> {  // NOLINT
    std::size_t operator()(const std::pair<ChunkPos, ChunkState> &key) const;
};
}  // namespace std

class LevelChunkBuilderData {
public:
    struct ChunkReadyForProcessingElement {
        std::pair<ChunkPos, ChunkState> chunk;
        int priority;
    };

    LevelChunkBuilderData();
    ~LevelChunkBuilderData();

    SpinLock chunk_generation_grid_map_spin_lock;
    std::unordered_map<ChunkPos, std::shared_ptr<LevelChunkGridAreaElement<std::weak_ptr<LevelChunk>>>>
        chunk_generation_grid_map;
    SpinLock chunks_to_add_to_processing_spin_lock;
    std::vector<std::pair<ChunkPos, ChunkState>> chunks_to_add_to_processing;
    SpinLock chunks_ready_for_processing_spin_lock;
    std::unordered_set<std::pair<ChunkPos, ChunkState>> chunks_ready_for_processing;
    std::vector<ChunkReadyForProcessingElement> chunk_sort_vector;
    std::atomic<int> chunk_generation_tasks_in_flight;
    std::atomic<int> chunk_queue_depth;
    SpinLock spawn_tasks_lock;

    ENDSTONE_HOOK void enqueueChunkForProcessing(const ChunkPos &pos, ChunkState state);
};
