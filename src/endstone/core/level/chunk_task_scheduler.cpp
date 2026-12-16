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

#include "endstone/core/level/chunk_task_scheduler.h"

#include <shared_mutex>

#include "bedrock/core/threading/worker_pool.h"
#include "bedrock/world/level/chunk/chunk_source.h"
#include "bedrock/world/level/chunk/level_chunk_builder_data.h"
#include "bedrock/world/level/dimension/dimension.h"

namespace endstone::core {

namespace {
std::shared_mutex schedulers_mutex;
std::unordered_map<const ::LevelChunkBuilderData *, ChunkTaskScheduler *> schedulers;
}  // namespace

std::size_t ChunkTaskScheduler::ChunkTaskHash::operator()(const ChunkTask &task) const noexcept
{
    return std::hash<std::int64_t>{}(task.first.packed) ^ static_cast<std::size_t>(task.second);
}

ChunkTaskScheduler::ChunkTaskScheduler(::Dimension &dimension, ::LevelChunkBuilderData &data,
                                       const ::ChunkBuildOrderPolicyBase &policy, const ::WorkerPool &worker_pool)
    : dimension_(dimension), data_(data), policy_(policy), worker_pool_(worker_pool)
{
    std::unique_lock lock(schedulers_mutex);
    schedulers[&data_] = this;
}

ChunkTaskScheduler::~ChunkTaskScheduler()
{
    std::unique_lock lock(schedulers_mutex);
    schedulers.erase(&data_);
}

std::unique_ptr<ChunkTaskScheduler> ChunkTaskScheduler::create(::Dimension &dimension,
                                                               const ::ChunkBuildOrderPolicyBase &policy)
{
    const auto *worker_pool = streaming_pool_.load();
    auto *data = dimension.getLevelChunkBuilderData();
    if (worker_pool == nullptr || data == nullptr) {
        return nullptr;
    }
    return std::make_unique<ChunkTaskScheduler>(dimension, *data, policy, *worker_pool);
}

ChunkTaskScheduler *ChunkTaskScheduler::find(const ::LevelChunkBuilderData &data)
{
    std::shared_lock lock(schedulers_mutex);
    const auto it = schedulers.find(&data);
    return it == schedulers.end() ? nullptr : it->second;
}

void ChunkTaskScheduler::tick()
{
    {
        std::scoped_lock lock(mutex_);
        if (tasks_.empty()) {
            return;
        }
    }
    dimension_.getChunkSource().checkAndLaunchChunkGenerationTasks(false);
}

void ChunkTaskScheduler::queueTask(const ChunkTask &task)
{
    const auto priority = policy_.getChunkRebuildPriority(task.first);
    std::scoped_lock lock(mutex_);
    if (const auto it = tasks_.find(task); it != tasks_.end()) {
        it->second->raisePriority(priority);
        return;
    }
    tasks_.emplace(task, queue_.queueTask(task, priority));
}

std::size_t ChunkTaskScheduler::feed(brstd::function_ref<void(const ChunkTask &)> submit)
{
    std::scoped_lock lock(feed_mutex_);
    const auto free_slots = getFreeSlots();
    std::size_t fed = 0;
    while (fed < free_slots) {
        const auto task = pollTask();
        if (!task) {
            break;
        }
        submit(*task);
        ++fed;
    }
    return fed;
}

std::optional<ChunkTaskScheduler::ChunkTask> ChunkTaskScheduler::pollTask()
{
    while (true) {
        const auto first = queue_.peekFirst();
        if (first == nullptr) {
            return std::nullopt;
        }
        if (first->lowerPriority(policy_.getChunkRebuildPriority(first->getExecute().first))) {
            continue;
        }
        std::scoped_lock lock(mutex_);
        const auto task = queue_.pollTask();
        if (task) {
            tasks_.erase(*task);
        }
        return task;
    }
}

std::size_t ChunkTaskScheduler::getFreeSlots() const
{
    const auto max_in_flight = 2 * static_cast<int>(worker_pool_.workers_.size());
    const auto in_flight = data_.chunk_generation_tasks_in_flight.load();
    if (in_flight >= max_in_flight) {
        return 0;
    }
    const auto free_slots = static_cast<std::size_t>(3 * max_in_flight - in_flight);
    std::size_t queued = 0;
    {
        std::scoped_lock lock(data_.chunks_to_add_to_processing_spin_lock);
        queued += data_.chunks_to_add_to_processing.size();
    }
    std::unique_lock lock(data_.chunks_ready_for_processing_spin_lock, std::try_to_lock);
    if (!lock.owns_lock()) {
        return 0;
    }
    queued += data_.chunks_ready_for_processing.size();
    return queued < free_slots ? free_slots - queued : 0;
}

}  // namespace endstone::core
