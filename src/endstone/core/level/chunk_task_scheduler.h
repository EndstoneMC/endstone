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
#include <mutex>
#include <optional>
#include <string_view>
#include <unordered_map>

#include "bedrock/core/math/vec3.h"
#include "bedrock/core/threading/minecraft_worker_pool.h"
#include "bedrock/forward.h"
#include "bedrock/platform/brstd/function_ref.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/chunk/chunk_state.h"
#include "bedrock/world/level/chunk_pos.h"
#include "bedrock/world/level/dimension/chunk_build_order_policy_base.h"
#include "endstone/core/level/prioritised_task_queue.h"

namespace endstone::core {

class ChunkTaskScheduler {
public:
    using ChunkTask = PrioritisedTaskQueue::ChunkTask;

    ChunkTaskScheduler(::Dimension &dimension, ::LevelChunkBuilderData &data, const ::ChunkBuildOrderPolicyBase &policy,
                       const ::WorkerPool &worker_pool);
    ChunkTaskScheduler(const ChunkTaskScheduler &) = delete;
    ChunkTaskScheduler &operator=(const ChunkTaskScheduler &) = delete;
    ~ChunkTaskScheduler();

    [[nodiscard]] static std::unique_ptr<ChunkTaskScheduler> create(::Dimension &dimension,
                                                                    const ::ChunkBuildOrderPolicyBase &policy);
    [[nodiscard]] static ChunkTaskScheduler *find(const ::LevelChunkBuilderData &data);

    void tick();
    void queueTask(const ChunkTask &task);
    std::size_t feed(brstd::function_ref<void(const ChunkTask &)> submit);

private:
    friend Bedrock::NonOwnerPointer<WorkerPool>(::createWorkerPool)(
        std::string_view name, Core::Profile::ThreadFrameType frame_type, const WorkerConfiguration &config,
        std::shared_ptr<Bedrock::WorkerPoolHandleInterface> &dest_handle);

    struct ChunkTaskHash {
        std::size_t operator()(const ChunkTask &task) const noexcept;
    };

    [[nodiscard]] std::size_t getFreeSlots() const;
    [[nodiscard]] std::optional<ChunkTask> pollTask();

    static inline std::atomic<const ::WorkerPool *> streaming_pool_ = nullptr;

    ::Dimension &dimension_;
    ::LevelChunkBuilderData &data_;
    const ::ChunkBuildOrderPolicyBase &policy_;
    const ::WorkerPool &worker_pool_;
    std::mutex feed_mutex_;
    std::mutex mutex_;
    PrioritisedTaskQueue queue_;
    std::unordered_map<ChunkTask, std::shared_ptr<PrioritisedTaskQueue::PrioritisedQueuedTask>, ChunkTaskHash> tasks_;
};

}  // namespace endstone::core
