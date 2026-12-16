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

#include "bedrock/world/level/chunk/chunk_source.h"

#include "bedrock/world/level/chunk/level_chunk_builder_data.h"
#include "endstone/core/level/chunk_task_queue.h"
#include "endstone/runtime/hook.h"

namespace {
#ifdef _WIN32
constexpr auto enqueue_symbol = "?enqueueChunkForProcessing@LevelChunkBuilderData@@QEAAXAEBVChunkPos@@W4ChunkState@@@Z";
#else
constexpr auto enqueue_symbol = "_ZN21LevelChunkBuilderData25enqueueChunkForProcessingERK8ChunkPos10ChunkState";
#endif
}  // namespace

void ChunkSource::checkAndLaunchChunkGenerationTasks(bool called_from_task)
{
    auto *queue = dimension_ != nullptr
                    ? endstone::core::ChunkTaskQueue::get(*dimension_, *this, *level_chunk_builder_data_)
                    : nullptr;
    if (queue == nullptr) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&ChunkSource::checkAndLaunchChunkGenerationTasks, this, called_from_task);
        return;
    }
    while (true) {
        const auto tasks = queue->pollTasks();
        for (const auto &[pos, state] : tasks) {
            ENDSTONE_HOOK_CALL_ORIGINAL_NAME(&LevelChunkBuilderData::enqueueChunkForProcessing, enqueue_symbol,
                                             level_chunk_builder_data_, pos, state);
        }
        ENDSTONE_HOOK_CALL_ORIGINAL(&ChunkSource::checkAndLaunchChunkGenerationTasks, this, called_from_task);
        if (tasks.empty()) {
            return;
        }
    }
}
