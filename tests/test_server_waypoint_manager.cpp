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

#include <algorithm>
#include <optional>
#include <string>
#include <tuple>
#include <vector>

#include <gtest/gtest.h>

#include "endstone/core/waypoints/server_waypoint_manager.h"

namespace {
using Event = std::tuple<std::string, int, int>;

struct Log {
    std::vector<Event> events;
    bool enabled = true;

    std::vector<Event> take()
    {
        auto out = std::move(events);
        events.clear();
        std::ranges::sort(out);
        return out;
    }
};

struct FakeConnection {
    Log *log;
    int receiver;
    int source;

    void connect() const { log->events.emplace_back("connect", receiver, source); }
    void disconnect() const { log->events.emplace_back("disconnect", receiver, source); }
    void update() const { log->events.emplace_back("update", receiver, source); }
    [[nodiscard]] static bool isBroken() { return false; }
};

struct FakeHooks {
    Log *log;

    [[nodiscard]] bool isLocatorBarEnabledFor(int) const { return log->enabled; }
    [[nodiscard]] static bool isTransmittingWaypoint(int) { return true; }
    [[nodiscard]] std::optional<FakeConnection> makeWaypointConnectionWith(int waypoint, int player) const
    {
        return FakeConnection{log, player, waypoint};
    }
};

using Manager = endstone::core::ServerWaypointManager<int, FakeConnection, FakeHooks>;

class ServerWaypointManagerTest : public ::testing::Test {
protected:
    Log log;
    Manager manager{FakeHooks{&log}};
};
}  // namespace

TEST_F(ServerWaypointManagerTest, AddPlayerConnectsBothWays)
{
    manager.addPlayer(1);
    EXPECT_TRUE(log.take().empty());

    manager.addPlayer(2);
    EXPECT_EQ(log.take(), (std::vector<Event>{{"connect", 1, 2}, {"connect", 2, 1}}));
    EXPECT_NE(manager.find(1, 2), nullptr);
    EXPECT_NE(manager.find(2, 1), nullptr);
    EXPECT_EQ(manager.find(1, 1), nullptr);
}

TEST_F(ServerWaypointManagerTest, MoveUpdatesRowAndColumn)
{
    manager.addPlayer(1);
    manager.addPlayer(2);
    manager.addPlayer(3);
    log.take();

    manager.updateWaypoint(2);
    manager.updatePlayer(2);
    EXPECT_EQ(log.take(), (std::vector<Event>{{"update", 1, 2}, {"update", 2, 1}, {"update", 2, 3}, {"update", 3, 2}}));
}

TEST_F(ServerWaypointManagerTest, RemovePlayerDisconnectsRowAndColumn)
{
    manager.addPlayer(1);
    manager.addPlayer(2);
    manager.addPlayer(3);
    log.take();

    manager.removePlayer(2);
    EXPECT_EQ(log.take(), (std::vector<Event>{
                              {"disconnect", 1, 2}, {"disconnect", 2, 1}, {"disconnect", 2, 3}, {"disconnect", 3, 2}}));
    EXPECT_EQ(manager.find(1, 2), nullptr);
    EXPECT_EQ(manager.find(3, 2), nullptr);
    EXPECT_FALSE(manager.players().contains(2));
    EXPECT_FALSE(manager.transmitters().contains(2));

    manager.updateWaypoint(2);
    manager.updatePlayer(1);
    EXPECT_EQ(log.take(), (std::vector<Event>{{"update", 1, 3}}));
}

TEST_F(ServerWaypointManagerTest, DisabledRuleMakesNoConnections)
{
    log.enabled = false;
    manager.addPlayer(1);
    manager.addPlayer(2);
    manager.updatePlayer(1);
    manager.updateWaypoint(1);
    EXPECT_TRUE(log.take().empty());
    EXPECT_EQ(manager.find(1, 2), nullptr);
}

TEST_F(ServerWaypointManagerTest, BreakAllThenUpdateRemakesConnections)
{
    manager.addPlayer(1);
    manager.addPlayer(2);
    log.take();

    manager.breakAllConnections();
    EXPECT_EQ(log.take(), (std::vector<Event>{{"disconnect", 1, 2}, {"disconnect", 2, 1}}));
    EXPECT_EQ(manager.find(1, 2), nullptr);

    manager.updatePlayer(1);
    EXPECT_EQ(log.take(), (std::vector<Event>{{"connect", 1, 2}}));
    manager.updateWaypoint(1);
    EXPECT_EQ(log.take(), (std::vector<Event>{{"connect", 2, 1}}));
}
