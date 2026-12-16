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
#include <unordered_map>
#include <vector>

#include "bedrock/core/math/vec3.h"
#include "bedrock/forward.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/chunk/chunk_state.h"
#include "bedrock/world/level/chunk_pos.h"
#include "bedrock/world/level/dimension/chunk_build_order_policy_base.h"
#include "endstone/core/level/prioritised_task_queue.h"

namespace endstone::core {

class ChunkTaskQueue {
public:
    using ChunkTask = PrioritisedTaskQueue::ChunkTask;

    ChunkTaskQueue(const ::Dimension &dimension, const ::ChunkBuildOrderPolicyBase &policy);
    ChunkTaskQueue(const ChunkTaskQueue &) = delete;
    ChunkTaskQueue &operator=(const ChunkTaskQueue &) = delete;
    ~ChunkTaskQueue();

    [[nodiscard]] static ChunkTaskQueue *get(const ::Dimension &dimension, ::ChunkSource &source,
                                             ::LevelChunkBuilderData &data);
    [[nodiscard]] static ChunkTaskQueue *get(const ::LevelChunkBuilderData &data);
    static void setWorkerPool(const ::WorkerPool &pool);
    static void launchQueuedTasks();

    void queueTask(const ChunkTask &task);
    [[nodiscard]] std::unique_lock<std::mutex> lockFeed();
    [[nodiscard]] std::vector<ChunkTask> pollTasks();

private:
    struct ChunkTaskHash {
        std::size_t operator()(const ChunkTask &task) const noexcept;
    };

    [[nodiscard]] std::size_t getLaunchBudget() const;

    const ::Dimension &dimension_;
    const ::ChunkBuildOrderPolicyBase &policy_;
    std::atomic<::ChunkSource *> source_ = nullptr;
    std::atomic<::LevelChunkBuilderData *> data_ = nullptr;
    std::mutex mutex_;
    std::mutex feed_mutex_;
    PrioritisedTaskQueue queue_;
    std::unordered_map<ChunkTask, std::shared_ptr<PrioritisedTaskQueue::PrioritisedQueuedTask>, ChunkTaskHash> tasks_;
};

}  // namespace endstone::core
