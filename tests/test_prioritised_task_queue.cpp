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

#include <cstdint>
#include <limits>

#include <gtest/gtest.h>

#include "endstone/core/level/prioritised_task_queue.h"

using endstone::core::PrioritisedTaskQueue;

// NOLINTNEXTLINE
TEST(PrioritisedTaskQueueTest, PollsTaskQueuedAtLowestPriorityValue)
{
    PrioritisedTaskQueue queue;
    const PrioritisedTaskQueue::ChunkTask task{ChunkPos(1, 2), ChunkState::Generating};
    queue.queueTask(task, std::numeric_limits<std::int32_t>::min());
    EXPECT_EQ(queue.pollTask(), task);
}

// NOLINTNEXTLINE
TEST(PrioritisedTaskQueueTest, PollsTaskRaisedToLowestPriorityValue)
{
    PrioritisedTaskQueue queue;
    const PrioritisedTaskQueue::ChunkTask task{ChunkPos(1, 2), ChunkState::Generating};
    const auto queued = queue.queueTask(task, 0);
    EXPECT_TRUE(queued->raisePriority(std::numeric_limits<std::int32_t>::min()));
    EXPECT_EQ(queue.pollTask(), task);
}
