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

#include "endstone/core/level/chunk_task_queue.h"

#include <algorithm>

#include "bedrock/core/threading/worker_pool.h"
#include "bedrock/world/level/chunk/chunk_source.h"
#include "bedrock/world/level/chunk/level_chunk_builder_data.h"

namespace endstone::core {

namespace {
std::mutex queues_mutex;
std::vector<ChunkTaskQueue *> queues;
std::atomic<const WorkerPool *> worker_pool{nullptr};
}  // namespace

std::size_t ChunkTaskQueue::ChunkTaskHash::operator()(const ChunkTask &task) const noexcept
{
    return std::hash<std::int64_t>{}(task.first.packed) ^ static_cast<std::size_t>(task.second);
}

ChunkTaskQueue::ChunkTaskQueue(const ::Dimension &dimension, const ::ChunkBuildOrderPolicyBase &policy)
    : dimension_(dimension), policy_(policy)
{
    std::scoped_lock lock(queues_mutex);
    queues.push_back(this);
}

ChunkTaskQueue::~ChunkTaskQueue()
{
    std::scoped_lock lock(queues_mutex);
    std::erase(queues, this);
}

ChunkTaskQueue *ChunkTaskQueue::get(const ::Dimension &dimension, ::ChunkSource &source, ::LevelChunkBuilderData &data)
{
    if (worker_pool.load() == nullptr) {
        return nullptr;
    }
    std::scoped_lock lock(queues_mutex);
    const auto it = std::ranges::find(queues, &dimension, [](const auto *queue) { return &queue->dimension_; });
    if (it == queues.end()) {
        return nullptr;
    }
    (*it)->source_ = &source;
    (*it)->data_ = &data;
    return *it;
}

ChunkTaskQueue *ChunkTaskQueue::get(const ::LevelChunkBuilderData &data)
{
    std::scoped_lock lock(queues_mutex);
    const auto it = std::ranges::find(queues, &data, [](const auto *queue) { return queue->data_.load(); });
    return it == queues.end() ? nullptr : *it;
}

void ChunkTaskQueue::setWorkerPool(const ::WorkerPool &pool)
{
    worker_pool = &pool;
}

void ChunkTaskQueue::launchQueuedTasks()
{
    std::vector<ChunkSource *> sources;
    {
        std::scoped_lock lock(queues_mutex);
        for (auto *queue : queues) {
            std::scoped_lock queue_lock(queue->mutex_);
            if (auto *source = queue->source_.load(); source != nullptr && !queue->tasks_.empty()) {
                sources.push_back(source);
            }
        }
    }
    for (auto *source : sources) {
        source->checkAndLaunchChunkGenerationTasks(false);
    }
}

void ChunkTaskQueue::queueTask(const ChunkTask &task)
{
    const auto priority = policy_.getChunkRebuildPriority(task.first);
    std::scoped_lock lock(mutex_);
    if (const auto it = tasks_.find(task); it != tasks_.end()) {
        it->second->raisePriority(priority);
        return;
    }
    tasks_.emplace(task, queue_.queueTask(task, priority));
}

std::unique_lock<std::mutex> ChunkTaskQueue::lockFeed()
{
    return std::unique_lock(feed_mutex_);
}

std::vector<ChunkTaskQueue::ChunkTask> ChunkTaskQueue::pollTasks()
{
    std::vector<ChunkTask> tasks;
    const auto budget = getLaunchBudget();
    while (tasks.size() < budget) {
        const auto first = queue_.peekFirst();
        if (first == nullptr) {
            break;
        }
        if (first->lowerPriority(policy_.getChunkRebuildPriority(first->getExecute().first))) {
            continue;
        }
        std::scoped_lock lock(mutex_);
        const auto task = queue_.pollTask();
        if (!task) {
            break;
        }
        tasks_.erase(*task);
        tasks.push_back(*task);
    }
    return tasks;
}

std::size_t ChunkTaskQueue::getLaunchBudget() const
{
    auto &data = *data_.load();
    const auto limit = 6 * worker_pool.load()->workers_.size();
    std::size_t queued = std::max(data.chunk_generation_tasks_in_flight.load(), 0);
    {
        std::scoped_lock lock(data.chunks_to_add_to_processing_spin_lock);
        queued += data.chunks_to_add_to_processing.size();
    }
    std::unique_lock lock(data.chunks_ready_for_processing_spin_lock, std::try_to_lock);
    if (!lock.owns_lock()) {
        return 0;
    }
    queued += data.chunks_ready_for_processing.size();
    return queued < limit ? limit - queued : 0;
}

}  // namespace endstone::core
