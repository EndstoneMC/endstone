// Copyright (c) 2026, The Endstone Project. (https://endstone.dev) All Rights Reserved.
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

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <future>
#include <map>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "endstone/core/plugin/plugin_manager.h"
#include "endstone/event/handler_list.h"
#include "endstone/event/server/packet_receive_event.h"
#include "endstone/event/server/packet_send_event.h"
#include "endstone/plugin/plugin_loader.h"
#include "endstone/plugin/service_manager.h"
#include "endstone/scheduler/scheduler.h"
#include "mocks.h"

using namespace endstone;
using namespace endstone::core;

class PluginManagerTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        ON_CALL(server_, isPrimaryThread()).WillByDefault(testing::Return(true));
        plugin_.setEnabled(true);
    }

    testing::NiceMock<MockServer> server_;
    MockPlugin plugin_;
    EndstonePluginManager manager_{server_};
};

TEST_F(PluginManagerTest, IsEventRegistered)
{
    EXPECT_FALSE(manager_.isEventRegistered<PacketSendEvent>());

    manager_.registerEvent(PacketSendEvent::NAME, [](Event &) {}, EventPriority::Normal, plugin_, false);
    EXPECT_TRUE(manager_.isEventRegistered<PacketSendEvent>());
    EXPECT_FALSE(manager_.isEventRegistered<PacketReceiveEvent>());
}

TEST_F(PluginManagerTest, IsEventRegisteredAfterCallWithoutHandlers)
{
    PacketReceiveEvent e{nullptr, 0, {}, SocketAddress{}, 0};
    manager_.callEvent(e);
    EXPECT_FALSE(manager_.isEventRegistered<PacketReceiveEvent>());
}

class MockScheduler : public Scheduler {
public:
    MOCK_METHOD(std::shared_ptr<Task>, runTask, (Plugin &, std::function<void()>), (override));
    MOCK_METHOD(std::shared_ptr<Task>, runTaskLater, (Plugin &, std::function<void()>, std::uint64_t), (override));
    MOCK_METHOD(std::shared_ptr<Task>, runTaskTimer, (Plugin &, std::function<void()>, std::uint64_t, std::uint64_t),
                (override));
    MOCK_METHOD(std::shared_ptr<Task>, runTaskAsync, (Plugin &, std::function<void()>), (override));
    MOCK_METHOD(std::shared_ptr<Task>, runTaskLaterAsync, (Plugin &, std::function<void()>, std::uint64_t), (override));
    MOCK_METHOD(std::shared_ptr<Task>, runTaskTimerAsync,
                (Plugin &, std::function<void()>, std::uint64_t, std::uint64_t), (override));
    MOCK_METHOD(void, cancelTask, (TaskId), (override));
    MOCK_METHOD(void, cancelTasks, (Plugin &), (override));
    MOCK_METHOD(bool, isRunning, (TaskId), (override));
    MOCK_METHOD(bool, isQueued, (TaskId), (override));
    MOCK_METHOD(std::vector<Task *>, getPendingTasks, (), (override));
};

class MockServiceManager : public ServiceManager {
public:
    MOCK_METHOD(void, registerService, (std::string, std::shared_ptr<Service>, const Plugin &, ServicePriority),
                (override));
    MOCK_METHOD(void, unregisterAll, (const Plugin &), (override));
    MOCK_METHOD(void, unregister, (std::string, const Service &), (override));
    MOCK_METHOD(void, unregister, (const Service &), (override));
    MOCK_METHOD(std::shared_ptr<Service>, get, (std::string), (const, override));
};

class TestPluginLoader : public PluginLoader {
public:
    TestPluginLoader(Server &server, std::map<std::string, MockPlugin *> plugins)
        : PluginLoader(server), plugins_(std::move(plugins))
    {
    }

    Plugin *loadPlugin(std::string file) override { return plugins_.at(file); }
    [[nodiscard]] std::vector<std::string> getPluginFileFilters() const override { return {"\\.test$"}; }
    void disablePlugin(Plugin &plugin) const override { static_cast<MockPlugin &>(plugin).setEnabled(false); }

private:
    std::map<std::string, MockPlugin *> plugins_;
};

class HandlerOrderTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        ON_CALL(server_, isPrimaryThread()).WillByDefault(testing::Return(true));
        ON_CALL(server_, getScheduler()).WillByDefault(testing::ReturnRef(scheduler_));
        ON_CALL(server_, getServiceManager()).WillByDefault(testing::ReturnRef(services_));
        ON_CALL(first_, getDescription()).WillByDefault(testing::ReturnRef(first_description_));
        ON_CALL(second_, getDescription()).WillByDefault(testing::ReturnRef(second_description_));
        manager_.registerLoader(std::make_unique<TestPluginLoader>(
            server_, std::map<std::string, MockPlugin *>{{"first.test", &first_}, {"second.test", &second_}}));
        ASSERT_EQ(manager_.loadPlugin("first.test"), &first_);
        ASSERT_EQ(manager_.loadPlugin("second.test"), &second_);
        first_.setEnabled(true);
        second_.setEnabled(true);
    }

    void listen(const std::string &label, EventPriority priority, Plugin &plugin)
    {
        manager_.registerEvent(
            PacketSendEvent::NAME, [this, label](Event &) { calls_.push_back(label); }, priority, plugin, false);
    }

    std::vector<std::string> dispatch()
    {
        calls_.clear();
        PacketSendEvent e{nullptr, 0, {}, SocketAddress{}, 0};
        manager_.callEvent(e);
        return calls_;
    }

    testing::NiceMock<MockServer> server_;
    testing::NiceMock<MockScheduler> scheduler_;
    testing::NiceMock<MockServiceManager> services_;
    PluginDescription first_description_{"first", "1.0.0"};
    PluginDescription second_description_{"second", "1.0.0"};
    testing::NiceMock<MockPlugin> first_;
    testing::NiceMock<MockPlugin> second_;
    EndstonePluginManager manager_{server_};
    std::vector<std::string> calls_;
};

TEST_F(HandlerOrderTest, CallsHandlersByPriorityThenRegistrationOrder)
{
    listen("first-normal", EventPriority::Normal, first_);
    listen("second-monitor", EventPriority::Monitor, second_);
    listen("first-lowest", EventPriority::Lowest, first_);
    listen("second-normal", EventPriority::Normal, second_);
    listen("second-highest", EventPriority::Highest, second_);
    listen("first-lowest-2", EventPriority::Lowest, first_);

    EXPECT_THAT(dispatch(), testing::ElementsAre("first-lowest", "first-lowest-2", "first-normal", "second-normal",
                                                 "second-highest", "second-monitor"));
}

TEST_F(HandlerOrderTest, KeepsOrderAcrossUnregisterAndRegister)
{
    listen("first-normal", EventPriority::Normal, first_);
    listen("second-low", EventPriority::Low, second_);
    listen("second-normal", EventPriority::Normal, second_);
    listen("first-high", EventPriority::High, first_);
    EXPECT_THAT(dispatch(), testing::ElementsAre("second-low", "first-normal", "second-normal", "first-high"));

    manager_.disablePlugin(first_);
    EXPECT_THAT(dispatch(), testing::ElementsAre("second-low", "second-normal"));
    EXPECT_TRUE(manager_.isEventRegistered<PacketSendEvent>());

    listen("second-lowest", EventPriority::Lowest, second_);
    listen("second-normal-2", EventPriority::Normal, second_);
    EXPECT_THAT(dispatch(), testing::ElementsAre("second-lowest", "second-low", "second-normal", "second-normal-2"));

    manager_.disablePlugin(second_);
    EXPECT_THAT(dispatch(), testing::IsEmpty());
    EXPECT_FALSE(manager_.isEventRegistered<PacketSendEvent>());
}

TEST_F(HandlerOrderTest, DispatchKeepsTheListItStartedWith)
{
    listen("first-normal", EventPriority::Normal, first_);
    manager_.registerEvent(
        PacketSendEvent::NAME,
        [this](Event &) {
            calls_.push_back("first-lowest");
            listen("second-highest", EventPriority::Highest, second_);
        },
        EventPriority::Lowest, first_, false);

    EXPECT_THAT(dispatch(), testing::ElementsAre("first-lowest", "first-normal"));
    EXPECT_THAT(dispatch(), testing::ElementsAre("first-lowest", "first-normal", "second-highest"));
}

TEST_F(HandlerOrderTest, StatefulCallbackSurvivesRebake)
{
    std::vector<int> counts;
    manager_.registerEvent(
        PacketSendEvent::NAME, [&counts, count = 0](Event &) mutable { counts.push_back(++count); },
        EventPriority::Normal, first_, false);
    dispatch();
    dispatch();
    listen("second-normal", EventPriority::Normal, second_);
    dispatch();
    dispatch();

    EXPECT_THAT(counts, testing::ElementsAre(1, 2, 3, 4));
}

TEST_F(HandlerOrderTest, UnregisterByHandlerIdentity)
{
    HandlerList list{PacketSendEvent::NAME};
    const auto handler =
        std::make_shared<EventHandler>(PacketSendEvent::NAME, [](Event &) {}, EventPriority::Normal, first_, false);
    ASSERT_TRUE(list.registerHandler(handler));
    ASSERT_TRUE(list.hasListeners());

    const auto removed = list.unregister(*handler);

    EXPECT_THAT(removed, testing::ElementsAre(handler));
    EXPECT_FALSE(list.hasListeners());
    EXPECT_TRUE(list.getRegisteredListeners()->empty());
}

namespace {
struct CopyCounter {
    explicit CopyCounter(std::shared_ptr<int> copies) : copies(std::move(copies)) {}
    CopyCounter(const CopyCounter &other) : copies(other.copies) { ++*copies; }
    CopyCounter(CopyCounter &&) noexcept = default;
    void operator()(Event &) const {}
    std::shared_ptr<int> copies;
};

struct ReentrantDestructor {
    ReentrantDestructor(EndstonePluginManager &manager, std::shared_ptr<bool> armed)
        : manager(&manager), armed(std::move(armed))
    {
    }
    ReentrantDestructor(const ReentrantDestructor &) = default;
    ReentrantDestructor(ReentrantDestructor &&) noexcept = default;
    ~ReentrantDestructor()
    {
        if (armed && *armed) {
            *armed = false;
            manager->isEventRegistered<PacketSendEvent>();
        }
    }
    void operator()(Event &) const {}
    EndstonePluginManager *manager;
    std::shared_ptr<bool> armed;
};
}  // namespace

TEST_F(HandlerOrderTest, NoCallableCopyDuringBake)
{
    const auto copies = std::make_shared<int>(0);
    manager_.registerEvent(PacketSendEvent::NAME, CopyCounter{copies}, EventPriority::Normal, first_, false);
    const auto registered = *copies;

    dispatch();
    listen("second-normal", EventPriority::Normal, second_);
    dispatch();
    manager_.disablePlugin(second_);
    dispatch();

    EXPECT_EQ(*copies, registered);
}

TEST_F(HandlerOrderTest, CallbackDestroyedOutsideLock)
{
    const auto armed = std::make_shared<bool>(false);
    manager_.registerEvent(PacketSendEvent::NAME, ReentrantDestructor{manager_, armed}, EventPriority::Normal, first_,
                           false);
    dispatch();
    *armed = true;

    std::thread disabler{[this] {
        manager_.disablePlugin(first_);
    }};
    auto done = std::async(std::launch::async, [&disabler] { disabler.join(); });
    if (done.wait_for(std::chrono::seconds(5)) != std::future_status::ready) {
        ADD_FAILURE() << "disablePlugin deadlocked";
        std::_Exit(1);
    }

    EXPECT_FALSE(*armed);
    EXPECT_FALSE(manager_.isEventRegistered<PacketSendEvent>());
}

TEST_F(HandlerOrderTest, ConcurrentDispatchAndRegistration)
{
    std::atomic<bool> stop{false};
    std::atomic<int> calls{0};
    manager_.registerEvent(
        PacketSendEvent::NAME, [&calls](Event &) { calls.fetch_add(1, std::memory_order_relaxed); },
        EventPriority::Normal, first_, false);

    auto dispatcher = [this, &stop] {
        while (!stop.load()) {
            PacketSendEvent e{nullptr, 0, {}, SocketAddress{}, 0};
            manager_.callEvent(e);
        }
    };
    auto registrar = [this, &stop, &calls] {
        while (!stop.load()) {
            for (int i = 0; i < 4; ++i) {
                manager_.registerEvent(
                    PacketSendEvent::NAME, [&calls](Event &) { calls.fetch_add(1, std::memory_order_relaxed); },
                    static_cast<EventPriority>(i), second_, false);
            }
            manager_.disablePlugin(second_);
            second_.setEnabled(true);
        }
    };

    std::vector<std::thread> threads;
    threads.emplace_back(dispatcher);
    threads.emplace_back(dispatcher);
    threads.emplace_back(registrar);
    auto finished = std::async(std::launch::async, [&] {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        stop = true;
        for (auto &thread : threads) {
            thread.join();
        }
    });
    if (finished.wait_for(std::chrono::seconds(10)) != std::future_status::ready) {
        ADD_FAILURE() << "dispatch and registration deadlocked";
        std::_Exit(1);
    }

    EXPECT_GT(calls.load(), 0);
    EXPECT_TRUE(manager_.isEventRegistered<PacketSendEvent>());
}
