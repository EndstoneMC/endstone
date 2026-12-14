// Copyright (c) 2023, The Endstone Project. (https://endstone.dev) All Rights Reserved.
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

#include <chrono>
#include <future>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "endstone/core/scheduler/scheduler.h"
#include "mocks.h"

class SchedulerTest : public ::testing::Test {
protected:
    // Set Up
    void SetUp() override
    {
        plugin_.setEnabled(true);
        scheduler_ = std::make_unique<endstone::core::EndstoneScheduler>(server_);
        tick_count_ = 0;
    }

    // Tear Down
    void TearDown() override
    {
        tick_count_ = 0;
        scheduler_.reset();
        plugin_.setEnabled(false);
    }

    MockServer server_;
    std::shared_ptr<MockPlugin> plugin_owner_ = std::make_shared<MockPlugin>();
    MockPlugin &plugin_ = *plugin_owner_;
    std::unique_ptr<endstone::core::EndstoneScheduler> scheduler_;
    std::uint64_t tick_count_;
};

// Test running a task immediately
TEST_F(SchedulerTest, RunTask)
{
    bool executed = false;
    auto task = scheduler_->runTask(plugin_, [&]() { executed = true; });
    EXPECT_FALSE(executed);
    scheduler_->mainThreadHeartbeat(++tick_count_);
    EXPECT_TRUE(executed);
}

TEST_F(SchedulerTest, RunTaskAsync)
{
    std::promise<void> executed;
    auto future = executed.get_future();
    scheduler_->runTaskAsync(plugin_, [&]() { executed.set_value(); });

    scheduler_->mainThreadHeartbeat(++tick_count_);

    if (future.wait_for(std::chrono::seconds(5)) != std::future_status::ready) {
        // Quiesce before the stack captures die, or the executor drain runs a dangling lambda.
        scheduler_.reset();
        FAIL() << "Async task did not run";
    }
}

// Test running a task later
TEST_F(SchedulerTest, RunTaskLater)
{
    bool executed = false;
    auto task = scheduler_->runTaskLater(plugin_, [&]() { executed = true; }, 5);
    for (int i = 0; i < 4; ++i) {
        scheduler_->mainThreadHeartbeat(++tick_count_);
        EXPECT_FALSE(executed);
    }
    scheduler_->mainThreadHeartbeat(++tick_count_);
    EXPECT_TRUE(executed);
}

// Regression test for #436: a delay scheduled from inside a task callback ran one tick early
// because current_tick_ was published at the end of the heartbeat instead of the start.
TEST_F(SchedulerTest, RunTaskLaterFromCallback)
{
    bool executed = false;
    scheduler_->runTask(plugin_, [&]() { scheduler_->runTaskLater(plugin_, [&]() { executed = true; }, 2); });

    scheduler_->mainThreadHeartbeat(++tick_count_);
    EXPECT_FALSE(executed);
    scheduler_->mainThreadHeartbeat(++tick_count_);
    EXPECT_FALSE(executed);
    scheduler_->mainThreadHeartbeat(++tick_count_);
    EXPECT_TRUE(executed);
}

// Regression test for #317: a delayed task registered before the first heartbeat (e.g. in
// Plugin::onEnable / ServerLoadEvent) must honour its delay even when the world's persisted server
// tick is already large. The scheduler normalises ticks to a zero-based, session-relative clock.
TEST_F(SchedulerTest, RunTaskLaterWhenFirstTickIsLarge)
{
    bool executed = false;
    auto task = scheduler_->runTaskLater(plugin_, [&]() { executed = true; }, 5);

    // Simulate a played-in world: the level's first server tick is already far past the delay.
    constexpr std::uint64_t big = 5'000'000;
    scheduler_->mainThreadHeartbeat(big);  // first heartbeat anchors the base
    EXPECT_FALSE(executed);                // must NOT run immediately (the #317 bug)
    for (std::uint64_t i = 1; i < 5; ++i) {
        scheduler_->mainThreadHeartbeat(big + i);
        EXPECT_EQ(executed, i == 4);  // fires on the 5th heartbeat (delay of 5 elapsed), not before
    }
}

// Test for a repeating task
TEST_F(SchedulerTest, RunTaskTimer)
{
    int execution_count = 0;
    auto task = scheduler_->runTaskTimer(plugin_, [&]() { ++execution_count; }, 10, 5);
    for (int i = 0; i < 25; ++i) {
        scheduler_->mainThreadHeartbeat(++tick_count_);
        if (i == 10 || i == 15 || i == 20) {
            EXPECT_EQ(execution_count, (i / 5) - 1);
        }
    }
    scheduler_->cancelTask(task->getTaskId());
}

// Test cancellation of a task
TEST_F(SchedulerTest, CancelTask)
{
    bool executed = false;
    auto task = scheduler_->runTaskLater(plugin_, [&]() { executed = true; }, 5);
    scheduler_->cancelTask(task->getTaskId());
    scheduler_->mainThreadHeartbeat(++tick_count_);
    EXPECT_FALSE(executed);
}

// Test the cancellation of all tasks associated with a specific plugin
TEST_F(SchedulerTest, CancelTasks)
{
    auto task1 = scheduler_->runTask(plugin_, []() {});
    auto task2 = scheduler_->runTaskLater(plugin_, []() {}, 5);
    auto task3 = scheduler_->runTaskTimer(plugin_, []() {}, 10, 5);
    scheduler_->cancelTasks(plugin_);
    EXPECT_FALSE(scheduler_->isQueued(task1->getTaskId()));
    EXPECT_FALSE(scheduler_->isQueued(task2->getTaskId()));
    EXPECT_FALSE(scheduler_->isQueued(task3->getTaskId()));
}

TEST_F(SchedulerTest, CancelTasksKeepsInternalTasks)
{
    bool internal_executed = false;
    bool plugin_executed = false;
    auto internal_task = scheduler_->runTask([&]() { internal_executed = true; });
    auto plugin_task = scheduler_->runTask(plugin_, [&]() { plugin_executed = true; });
    ASSERT_TRUE(internal_task != nullptr);

    scheduler_->cancelTasks(plugin_);

    EXPECT_TRUE(scheduler_->isQueued(internal_task->getTaskId()));
    EXPECT_FALSE(scheduler_->isQueued(plugin_task->getTaskId()));
    scheduler_->mainThreadHeartbeat(++tick_count_);
    EXPECT_TRUE(internal_executed);
    EXPECT_FALSE(plugin_executed);
}

// Regression test for #436: a cancelled task's callback is released by the next heartbeat's
// main-thread cleanup (the CraftBukkit pending/temp removal), not kept until its scheduled tick.
TEST_F(SchedulerTest, CancelTaskReleasesQueuedCallback)
{
    auto sentinel = std::make_shared<bool>(false);
    std::weak_ptr<bool> sentinel_ref = sentinel;
    bool other_executed = false;
    const auto cancelled_id = scheduler_->runTaskLater(plugin_, [sentinel]() { *sentinel = true; }, 3)->getTaskId();
    const auto kept_id = scheduler_->runTaskLater(plugin_, [&]() { other_executed = true; }, 3)->getTaskId();
    sentinel.reset();

    scheduler_->mainThreadHeartbeat(++tick_count_);  // move both into the scheduled queue
    scheduler_->cancelTask(cancelled_id);
    EXPECT_FALSE(sentinel_ref.expired());

    scheduler_->mainThreadHeartbeat(++tick_count_);  // removes the cancelled task
    EXPECT_TRUE(sentinel_ref.expired());
    EXPECT_TRUE(scheduler_->isQueued(kept_id));

    scheduler_->mainThreadHeartbeat(++tick_count_);
    EXPECT_TRUE(other_executed);
    EXPECT_FALSE(scheduler_->isQueued(kept_id));
}

// Regression test for #351: cancelling an idle async task via cancelTasks() used to re-lock
// tasks_mtx_ recursively (doCancel() -> removeTask()), throwing "resource deadlock would occur".
TEST_F(SchedulerTest, CancelAsyncTasksDoesNotDeadlock)
{
    auto task1 = scheduler_->runTaskLaterAsync(plugin_, []() {}, 100000000);
    auto task2 = scheduler_->runTaskTimerAsync(plugin_, []() {}, 1, 1);
    scheduler_->cancelTasks(plugin_);
    EXPECT_FALSE(scheduler_->isQueued(task1->getTaskId()));
    EXPECT_FALSE(scheduler_->isQueued(task2->getTaskId()));
}

// Regression test for #436: cancelling a mid-flight async task lets it finish and reports it
// running until its worker exits.
TEST_F(SchedulerTest, CancelRunningAsyncTask)
{
    std::promise<void> started;
    std::promise<void> release;
    std::promise<void> finished;
    auto started_future = started.get_future();
    auto release_future = release.get_future().share();
    auto finished_future = finished.get_future();
    auto task = scheduler_->runTaskAsync(plugin_, [&]() {
        started.set_value();
        release_future.wait();
        finished.set_value();
    });

    scheduler_->mainThreadHeartbeat(++tick_count_);
    if (started_future.wait_for(std::chrono::seconds(5)) != std::future_status::ready) {
        release.set_value();
        scheduler_.reset();
        FAIL() << "Async task did not start";
    }

    scheduler_->cancelTasks(plugin_);

    EXPECT_TRUE(scheduler_->isRunning(task->getTaskId()));
    release.set_value();
    if (finished_future.wait_for(std::chrono::seconds(5)) != std::future_status::ready) {
        scheduler_.reset();
        FAIL() << "Async task did not finish";
    }

    auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (scheduler_->isRunning(task->getTaskId()) && std::chrono::steady_clock::now() < deadline) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT_FALSE(scheduler_->isRunning(task->getTaskId()));
}

// Test to check if a task is running
TEST_F(SchedulerTest, TaskIsRunning)
{
    bool executed = false;
    endstone::Nullable<endstone::Task> task;
    task = scheduler_->runTask(plugin_, [&]() {
        executed = true;
        EXPECT_TRUE(scheduler_->isRunning(task->getTaskId()));
    });
    scheduler_->mainThreadHeartbeat(++tick_count_);
    EXPECT_TRUE(executed);
    EXPECT_FALSE(scheduler_->isRunning(task->getTaskId()));
}

// Regression test for #436: isRunning() was inverted for async tasks (true while idle).
TEST_F(SchedulerTest, AsyncTaskIsRunning)
{
    std::promise<void> started;
    std::promise<void> release;
    std::promise<void> finished;
    auto started_future = started.get_future();
    auto release_future = release.get_future().share();
    auto finished_future = finished.get_future();
    auto task = scheduler_->runTaskAsync(plugin_, [&]() {
        started.set_value();
        release_future.wait();
        finished.set_value();
    });

    scheduler_->mainThreadHeartbeat(++tick_count_);

    if (started_future.wait_for(std::chrono::seconds(5)) != std::future_status::ready) {
        release.set_value();
        scheduler_.reset();
        FAIL() << "Async task did not start";
    }
    EXPECT_TRUE(scheduler_->isRunning(task->getTaskId()));
    release.set_value();
    if (finished_future.wait_for(std::chrono::seconds(5)) != std::future_status::ready) {
        scheduler_.reset();
        FAIL() << "Async task did not finish";
    }

    auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (scheduler_->isRunning(task->getTaskId()) && std::chrono::steady_clock::now() < deadline) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT_FALSE(scheduler_->isRunning(task->getTaskId()));
}

// Test to check if a task is queued
TEST_F(SchedulerTest, TaskIsQueued)
{
    auto task = scheduler_->runTaskLater(plugin_, []() {}, 5);
    EXPECT_TRUE(scheduler_->isQueued(task->getTaskId()));

    for (int i = 0; i < 4; ++i) {
        scheduler_->mainThreadHeartbeat(++tick_count_);  // 1 tick, task still in queue
        EXPECT_TRUE(scheduler_->isQueued(task->getTaskId()));
    }
    scheduler_->mainThreadHeartbeat(++tick_count_);
    EXPECT_FALSE(scheduler_->isQueued(task->getTaskId()));
}

// Test to verify that getPendingTasks returns all currently queued tasks
TEST_F(SchedulerTest, GetPendingTasks)
{
    auto task1 = scheduler_->runTaskLater(plugin_, []() {}, 2);
    auto task2 = scheduler_->runTaskLater(plugin_, []() {}, 3);
    auto task3 = scheduler_->runTaskLater(plugin_, []() {}, 5);

    auto tasks = scheduler_->getPendingTasks();
    std::vector<endstone::TaskId> task_ids;
    task_ids.reserve(tasks.size());
    for (const auto &task : tasks) {
        task_ids.push_back(task->getTaskId());
    }

    EXPECT_EQ(tasks.size(), 3);
    EXPECT_NE(std::find(task_ids.begin(), task_ids.end(), task1->getTaskId()), task_ids.end());
    EXPECT_NE(std::find(task_ids.begin(), task_ids.end(), task2->getTaskId()), task_ids.end());
    EXPECT_NE(std::find(task_ids.begin(), task_ids.end(), task3->getTaskId()), task_ids.end());
}

TEST_F(SchedulerTest, PendingTaskOutlivesItsRun)
{
    bool executed = false;
    {
        auto task = scheduler_->runTask(plugin_, [&]() { executed = true; });
    }
    auto pending = scheduler_->getPendingTasks();
    ASSERT_EQ(pending.size(), 1);
    auto kept = pending.front();
    pending.clear();
    const auto id = kept->getTaskId();

    scheduler_->mainThreadHeartbeat(++tick_count_);
    scheduler_->mainThreadHeartbeat(++tick_count_);

    EXPECT_TRUE(executed);
    EXPECT_FALSE(scheduler_->isQueued(id));
    EXPECT_EQ(kept.get().use_count(), 1);
    EXPECT_EQ(kept->getTaskId(), id);
    EXPECT_TRUE(kept->isSync());
}

TEST_F(SchedulerTest, DisabledPluginThrowsWhenSchedulingATask)
{
    plugin_.setEnabled(false);
    EXPECT_THROW(scheduler_->runTask(plugin_, []() {}), std::runtime_error);
    EXPECT_THROW(scheduler_->runTaskAsync(plugin_, []() {}), std::runtime_error);
    try {
        scheduler_->runTaskTimer(plugin_, []() {}, 1, 1);
        FAIL() << "Expected the scheduling to throw";
    }
    catch (const std::runtime_error &e) {
        EXPECT_STREQ(e.what(), "Plugin attempted to register task while disabled");
    }
    EXPECT_TRUE(scheduler_->getPendingTasks().empty());
}

TEST_F(SchedulerTest, EmptyTaskThrowsWhenScheduling)
{
    try {
        scheduler_->runTask(plugin_, nullptr);
        FAIL() << "Expected the scheduling to throw";
    }
    catch (const std::invalid_argument &e) {
        EXPECT_STREQ(e.what(), "Task cannot be empty");
    }
    EXPECT_THROW(scheduler_->runTaskLaterAsync(plugin_, nullptr, 1), std::invalid_argument);
    EXPECT_TRUE(scheduler_->getPendingTasks().empty());
}

TEST_F(SchedulerTest, TaskReportsItsOwner)
{
    auto task = scheduler_->runTask(plugin_, []() {});
    EXPECT_TRUE(task->getOwner() == plugin_owner_);
}

TEST_F(SchedulerTest, GetOwnerThrowsOncePluginIsGone)
{
    auto other = std::make_shared<MockPlugin>();
    other->setEnabled(true);
    auto task = scheduler_->runTask(*other, []() {});
    other->setEnabled(false);
    other.reset();
    EXPECT_THROW(task->getOwner(), std::runtime_error);
}

TEST_F(SchedulerTest, InternalTasksAreNotPending)
{
    scheduler_->runTask([]() {});
    EXPECT_TRUE(scheduler_->getPendingTasks().empty());
}
