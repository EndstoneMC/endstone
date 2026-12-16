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
#include <cstdint>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <utility>

#include "bedrock/core/math/vec3.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/chunk/chunk_state.h"
#include "bedrock/world/level/chunk_pos.h"

namespace endstone::core {

class PrioritisedTaskQueue {
public:
    using ChunkTask = std::pair<::ChunkPos, ::ChunkState>;
    static constexpr std::int32_t Completing = std::numeric_limits<std::int32_t>::min();

    class PrioritisedQueuedTask : public std::enable_shared_from_this<PrioritisedQueuedTask> {
    public:
        struct Holder {
            std::shared_ptr<PrioritisedQueuedTask> task;
            std::int32_t priority;
            std::uint64_t sub_order;
            bool operator<(const Holder &other) const;
        };

        PrioritisedQueuedTask(PrioritisedTaskQueue &executor, const ChunkTask &execute, std::int32_t priority,
                              std::uint64_t sub_order);

        [[nodiscard]] const ChunkTask &getExecute() const;
        bool queue();
        bool cancel();
        bool raisePriority(std::int32_t priority);
        bool lowerPriority(std::int32_t priority);

    private:
        friend class PrioritisedTaskQueue;

        void updateHolder(std::int32_t priority, std::uint64_t sub_order);

        PrioritisedTaskQueue &executor_;
        const ChunkTask execute_;
        std::int32_t priority_;
        std::uint64_t sub_order_;
        std::optional<std::set<Holder>::iterator> holder_;
    };

    std::uint64_t generateNextSubOrder();
    [[nodiscard]] std::shared_ptr<PrioritisedQueuedTask> peekFirst();
    [[nodiscard]] std::optional<ChunkTask> pollTask();
    [[nodiscard]] std::shared_ptr<PrioritisedQueuedTask> createTask(const ChunkTask &task, std::int32_t priority);
    std::shared_ptr<PrioritisedQueuedTask> queueTask(const ChunkTask &task, std::int32_t priority);

private:
    std::atomic<std::uint64_t> sub_order_generator_ = 0;
    std::mutex mutex_;
    std::set<PrioritisedQueuedTask::Holder> tasks_;
};

}  // namespace endstone::core
