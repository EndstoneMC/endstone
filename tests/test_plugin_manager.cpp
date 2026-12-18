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

#include <map>
#include <memory>
#include <string>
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
    std::shared_ptr<MockPlugin> plugin_owner_ = std::make_shared<MockPlugin>();
    MockPlugin &plugin_ = *plugin_owner_;
    EndstonePluginManager manager_{server_};
};

TEST_F(PluginManagerTest, IsEventRegistered)
{
    EXPECT_FALSE(manager_.isEventRegistered<PacketSendEvent>());

    manager_.registerEvent(PacketSendEvent::NAME, [](const NotNull<Event> &) {}, EventPriority::Normal, plugin_, false);
    EXPECT_TRUE(manager_.isEventRegistered<PacketSendEvent>());
    EXPECT_FALSE(manager_.isEventRegistered<PacketReceiveEvent>());
}

TEST_F(PluginManagerTest, IsEventRegisteredAfterCallWithoutHandlers)
{
    const auto e = std::make_shared<PacketReceiveEvent>(nullptr, 0, std::string_view{}, SocketAddress{}, 0);
    manager_.callEvent(e);
    EXPECT_FALSE(manager_.isEventRegistered<PacketReceiveEvent>());
}

class MockScheduler : public Scheduler {
public:
    MOCK_METHOD(NotNull<Task>, runTask, (const NotNull<Plugin> &, std::function<void()>), (override));
    MOCK_METHOD(NotNull<Task>, runTaskLater, (const NotNull<Plugin> &, std::function<void()>, std::uint64_t),
                (override));
    MOCK_METHOD(NotNull<Task>, runTaskTimer,
                (const NotNull<Plugin> &, std::function<void()>, std::uint64_t, std::uint64_t), (override));
    MOCK_METHOD(NotNull<Task>, runTaskAsync, (const NotNull<Plugin> &, std::function<void()>), (override));
    MOCK_METHOD(NotNull<Task>, runTaskLaterAsync, (const NotNull<Plugin> &, std::function<void()>, std::uint64_t),
                (override));
    MOCK_METHOD(NotNull<Task>, runTaskTimerAsync,
                (const NotNull<Plugin> &, std::function<void()>, std::uint64_t, std::uint64_t), (override));
    MOCK_METHOD(void, cancelTask, (TaskId), (override));
    MOCK_METHOD(void, cancelTasks, (const NotNull<Plugin> &), (override));
    MOCK_METHOD(bool, isRunning, (TaskId), (override));
    MOCK_METHOD(bool, isQueued, (TaskId), (override));
    MOCK_METHOD(std::vector<NotNull<Task>>, getPendingTasks, (), (override));
};

class MockServiceManager : public ServiceManager {
public:
    MOCK_METHOD(void, registerService,
                (std::string, const NotNull<Service> &, const NotNull<Plugin> &, ServicePriority), (override));
    MOCK_METHOD(void, unregisterAll, (const NotNull<Plugin> &), (override));
    MOCK_METHOD(void, unregister, (std::string, const NotNull<Service> &), (override));
    MOCK_METHOD(void, unregister, (const NotNull<Service> &), (override));
    MOCK_METHOD(Nullable<Service>, get, (std::string), (const, override));
};

class TestPluginLoader : public PluginLoader {
public:
    TestPluginLoader(Server &server, std::map<std::string, std::shared_ptr<MockPlugin>> plugins)
        : PluginLoader(server), plugins_(std::move(plugins))
    {
    }

    Nullable<Plugin> loadPlugin(std::string file) override { return plugins_.at(file); }
    [[nodiscard]] std::vector<std::string> getPluginFileFilters() const override { return {"\\.test$"}; }
    void disablePlugin(NotNull<Plugin> plugin) const override { plugin.cast<MockPlugin>()->setEnabled(false); }

private:
    std::map<std::string, std::shared_ptr<MockPlugin>> plugins_;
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
            server_, std::map<std::string, std::shared_ptr<MockPlugin>>{{"first.test", first_owner_},
                                                                        {"second.test", second_owner_}}));
        ASSERT_TRUE(manager_.loadPlugin("first.test"));
        ASSERT_TRUE(manager_.loadPlugin("second.test"));
        first_.setEnabled(true);
        second_.setEnabled(true);
    }

    void listen(const std::string &label, EventPriority priority, Plugin &plugin)
    {
        manager_.registerEvent(
            PacketSendEvent::NAME, [this, label](const NotNull<Event> &) { calls_.push_back(label); }, priority, plugin,
            false);
    }

    std::vector<std::string> dispatch()
    {
        calls_.clear();
        const auto e = std::make_shared<PacketSendEvent>(nullptr, 0, std::string_view{}, SocketAddress{}, 0);
        manager_.callEvent(e);
        return calls_;
    }

    testing::NiceMock<MockServer> server_;
    testing::NiceMock<MockScheduler> scheduler_;
    testing::NiceMock<MockServiceManager> services_;
    PluginDescription first_description_{"first", "1.0.0"};
    PluginDescription second_description_{"second", "1.0.0"};
    std::shared_ptr<MockPlugin> first_owner_ = std::make_shared<testing::NiceMock<MockPlugin>>();
    std::shared_ptr<MockPlugin> second_owner_ = std::make_shared<testing::NiceMock<MockPlugin>>();
    MockPlugin &first_ = *first_owner_;
    MockPlugin &second_ = *second_owner_;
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
        [this](const NotNull<Event> &) {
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
        PacketSendEvent::NAME, [&counts, count = 0](const NotNull<Event> &) mutable { counts.push_back(++count); },
        EventPriority::Normal, first_, false);
    dispatch();
    dispatch();
    listen("second-normal", EventPriority::Normal, second_);
    dispatch();
    dispatch();

    EXPECT_THAT(counts, testing::ElementsAre(1, 2, 3, 4));
}

TEST(HandlerListTest, UnregisterByHandleRemovesOnlyThatHandler)
{
    const std::shared_ptr<MockPlugin> owner = std::make_shared<MockPlugin>();
    const NotNull<Plugin> plugin = owner;
    const auto first =
        std::make_shared<EventHandler>("e", [](const NotNull<Event> &) {}, EventPriority::Normal, plugin, false);
    const auto second =
        std::make_shared<EventHandler>("e", [](const NotNull<Event> &) {}, EventPriority::Normal, plugin, false);
    HandlerList list{"e"};
    list.registerHandler(first);
    list.registerHandler(second);

    const auto removed = list.unregister(first);

    ASSERT_EQ(removed.size(), 1);
    EXPECT_EQ(removed[0], first);
    const auto remaining = list.getRegisteredListeners();
    ASSERT_EQ(remaining->size(), 1);
    EXPECT_EQ(remaining->front(), second);
}
