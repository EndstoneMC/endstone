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
#include <cstdint>
#include <mutex>
#include <set>
#include <unordered_map>
#include <utility>
#include <vector>

#include "bedrock/core/math/vec3.h"
#include "bedrock/forward.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/chunk/chunk_state.h"
#include "bedrock/world/level/chunk_pos.h"
#include "bedrock/world/level/dimension/chunk_build_order_policy_base.h"

namespace endstone::core {

class ChunkTaskQueue {
public:
    using Task = std::pair<ChunkPos, ChunkState>;

    ChunkTaskQueue(const ::Dimension &dimension, const ::ChunkBuildOrderPolicyBase &policy);
    ChunkTaskQueue(const ChunkTaskQueue &) = delete;
    ChunkTaskQueue &operator=(const ChunkTaskQueue &) = delete;
    ~ChunkTaskQueue();

    [[nodiscard]] static ChunkTaskQueue *get(const ::Dimension &dimension, ::ChunkSource &source,
                                             ::LevelChunkBuilderData &data);
    [[nodiscard]] static ChunkTaskQueue *get(const ::LevelChunkBuilderData &data);
    static void setWorkerPool(const ::WorkerPool &pool);
    static void launchQueuedTasks();

    void queueTask(const Task &task);
    [[nodiscard]] std::vector<Task> pollTasks();

private:
    struct Holder {
        std::int32_t priority;
        std::uint64_t sub_order;
        Task task;
        bool operator<(const Holder &other) const;
    };

    struct TaskHash {
        std::size_t operator()(const Task &task) const noexcept;
    };

    [[nodiscard]] std::size_t getLaunchBudget() const;
    void queueTask(const Task &task, std::int32_t priority);

    const ::Dimension &dimension_;
    const ::ChunkBuildOrderPolicyBase &policy_;
    std::atomic<::ChunkSource *> source_ = nullptr;
    std::atomic<::LevelChunkBuilderData *> data_ = nullptr;
    std::mutex mutex_;
    std::set<Holder> tasks_;
    std::unordered_map<Task, std::set<Holder>::iterator, TaskHash> holders_;
    std::uint64_t next_sub_order_ = 0;
};

}  // namespace endstone::core
