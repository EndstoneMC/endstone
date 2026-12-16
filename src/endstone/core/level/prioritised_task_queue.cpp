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

#include "endstone/core/level/prioritised_task_queue.h"

#include <tuple>

namespace endstone::core {

std::uint64_t PrioritisedTaskQueue::generateNextSubOrder()
{
    return sub_order_generator_++;
}

std::shared_ptr<PrioritisedTaskQueue::PrioritisedQueuedTask> PrioritisedTaskQueue::peekFirst()
{
    std::scoped_lock lock(mutex_);
    return tasks_.empty() ? nullptr : tasks_.begin()->task;
}

std::optional<PrioritisedTaskQueue::ChunkTask> PrioritisedTaskQueue::pollTask()
{
    for (;;) {
        std::shared_ptr<PrioritisedQueuedTask> task;
        {
            std::scoped_lock lock(mutex_);
            if (tasks_.empty()) {
                return std::nullopt;
            }
            task = tasks_.extract(tasks_.begin()).value().task;
            task->holder_.reset();
        }
        if (!task->cancel()) {
            continue;
        }
        return task->execute_;
    }
}

std::shared_ptr<PrioritisedTaskQueue::PrioritisedQueuedTask> PrioritisedTaskQueue::createTask(const ChunkTask &task,
                                                                                              std::int32_t priority)
{
    return std::make_shared<PrioritisedQueuedTask>(*this, task, priority, generateNextSubOrder());
}

std::shared_ptr<PrioritisedTaskQueue::PrioritisedQueuedTask> PrioritisedTaskQueue::queueTask(const ChunkTask &task,
                                                                                             std::int32_t priority)
{
    auto ret = createTask(task, priority);
    ret->queue();
    return ret;
}

bool PrioritisedTaskQueue::PrioritisedQueuedTask::Holder::operator<(const Holder &other) const
{
    return std::tie(priority, sub_order) < std::tie(other.priority, other.sub_order);
}

PrioritisedTaskQueue::PrioritisedQueuedTask::PrioritisedQueuedTask(PrioritisedTaskQueue &executor,
                                                                   const ChunkTask &execute, std::int32_t priority,
                                                                   std::uint64_t sub_order)
    : executor_(executor), execute_(execute), priority_(priority), sub_order_(sub_order)
{
}

const PrioritisedTaskQueue::ChunkTask &PrioritisedTaskQueue::PrioritisedQueuedTask::getExecute() const
{
    return execute_;
}

bool PrioritisedTaskQueue::PrioritisedQueuedTask::queue()
{
    std::scoped_lock lock(executor_.mutex_);
    if (holder_ || priority_ == Completing) {
        return false;
    }
    holder_ = executor_.tasks_.insert({shared_from_this(), priority_, sub_order_}).first;
    return true;
}

bool PrioritisedTaskQueue::PrioritisedQueuedTask::cancel()
{
    std::scoped_lock lock(executor_.mutex_);
    if (priority_ == Completing) {
        return false;
    }
    priority_ = Completing;
    if (holder_) {
        executor_.tasks_.erase(*std::exchange(holder_, std::nullopt));
    }
    return true;
}

void PrioritisedTaskQueue::PrioritisedQueuedTask::updateHolder(std::int32_t priority, std::uint64_t sub_order)
{
    if (!holder_) {
        return;
    }
    const auto old_holder = *holder_;
    holder_ = executor_.tasks_.insert({shared_from_this(), priority, sub_order}).first;
    executor_.tasks_.erase(old_holder);
}

bool PrioritisedTaskQueue::PrioritisedQueuedTask::raisePriority(std::int32_t priority)
{
    std::scoped_lock lock(executor_.mutex_);
    if (priority_ == Completing || priority_ <= priority) {
        return false;
    }
    priority_ = priority;
    updateHolder(priority, sub_order_);
    return true;
}

bool PrioritisedTaskQueue::PrioritisedQueuedTask::lowerPriority(std::int32_t priority)
{
    std::scoped_lock lock(executor_.mutex_);
    if (priority_ == Completing || priority_ >= priority) {
        return false;
    }
    priority_ = priority;
    updateHolder(priority, sub_order_);
    return true;
}

}  // namespace endstone::core
