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
#include "bedrock/world/level/dimension/dimension.h"
#include "endstone/core/level/chunk_build_order_policy.h"
#include "endstone/runtime/hook.h"

void ChunkSource::checkAndLaunchChunkGenerationTasks(bool called_from_task)
{
    auto *scheduler =
        dimension_ != nullptr
            ? static_cast<endstone::core::EndstoneChunkBuildOrderPolicy &>(dimension_->getChunkBuildOrderPolicy())
                  .getScheduler()
            : nullptr;
    if (scheduler == nullptr) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&ChunkSource::checkAndLaunchChunkGenerationTasks, this, called_from_task);
        return;
    }
    while (true) {
        const auto fed = scheduler->feed([this](const auto &task) {
            ENDSTONE_HOOK_CALL_ORIGINAL_NAME(&LevelChunkBuilderData::enqueueChunkForProcessing,
                                             "LevelChunkBuilderData::enqueueChunkForProcessing",
                                             level_chunk_builder_data_, task.first, task.second);
        });
        ENDSTONE_HOOK_CALL_ORIGINAL(&ChunkSource::checkAndLaunchChunkGenerationTasks, this, called_from_task);
        if (fed == 0) {
            return;
        }
    }
}
