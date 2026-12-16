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

#include "bedrock/core/threading/minecraft_worker_pool.h"

#include "endstone/core/level/chunk_task_scheduler.h"
#include "endstone/core/logger_factory.h"
#include "endstone/runtime/hook.h"

Bedrock::NonOwnerPointer<WorkerPool> createWorkerPool(std::string_view name, Core::Profile::ThreadFrameType frame_type,
                                                      const WorkerConfiguration &config,
                                                      std::shared_ptr<Bedrock::WorkerPoolHandleInterface> &dest_handle)
{
    auto pool = ENDSTONE_HOOK_CALL_ORIGINAL(&createWorkerPool, name, frame_type, config, dest_handle);
    if (name != "Streaming Pool" || !pool) {
        return pool;
    }
    endstone::core::ChunkTaskScheduler::streaming_pool_ = pool.access();
    // Let any queued task wake an idle chunk generation worker, not only 50 ms of backlog per busy worker.
    if (pool->min_backlog_duration_seconds_ != 0.05F) {
        endstone::core::LoggerFactory::getLogger("Endstone")
            .warning("Unexpected async worker pool, leaving its wake threshold unchanged.");
        return pool;
    }
    pool->min_backlog_duration_seconds_ = 0.0F;
    return pool;
}
