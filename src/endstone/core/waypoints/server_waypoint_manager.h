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

#include <optional>
#include <utility>
#include <vector>

#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_set.hpp>

namespace endstone::core {

template <typename Player, typename Connection, typename Hooks>
class ServerWaypointManager {
public:
    explicit ServerWaypointManager(Hooks hooks) : hooks_(std::move(hooks)) {}

    void trackWaypoint(Player waypoint)
    {
        waypoints_.insert(waypoint);
        for (const auto &player : players_) {
            createConnection(player, waypoint);
        }
    }

    void updateWaypoint(Player waypoint)
    {
        if (!waypoints_.contains(waypoint)) {
            return;
        }
        std::vector<std::pair<Player, Connection *>> player_connections;
        for (auto &[player, row] : connections_) {
            if (const auto it = row.find(waypoint); it != row.end()) {
                player_connections.emplace_back(player, &it->second);
            }
        }
        for (const auto &[player, connection] : player_connections) {
            updateConnection(player, waypoint, *connection);
        }
        for (const auto &player : players_) {
            if (!find(player, waypoint)) {
                createConnection(player, waypoint);
            }
        }
    }

    void untrackWaypoint(Player waypoint)
    {
        for (auto &[player, row] : connections_) {
            if (const auto it = row.find(waypoint); it != row.end()) {
                it->second.disconnect();
                row.erase(it);
            }
        }
        waypoints_.erase(waypoint);
    }

    void addPlayer(Player player)
    {
        players_.insert(player);
        for (const auto &waypoint : waypoints_) {
            createConnection(player, waypoint);
        }
        if (hooks_.isTransmittingWaypoint(player)) {
            trackWaypoint(player);
        }
    }

    void updatePlayer(Player player)
    {
        updatePlayer(player, [](const Player &) { return false; });
    }

    template <typename Skip>
    void updatePlayer(Player player, Skip skip)
    {
        const auto row = connections_.find(player);
        auto *waypoint_connections = row != connections_.end() ? &row->second : nullptr;
        std::vector<std::pair<Player, Connection *>> entries;
        if (waypoint_connections) {
            entries.reserve(waypoint_connections->size());
            for (auto &[waypoint, connection] : *waypoint_connections) {
                if (!skip(waypoint)) {
                    entries.emplace_back(waypoint, &connection);
                }
            }
        }
        for (const auto &[waypoint, connection] : entries) {
            updateConnection(player, waypoint, *connection);
        }
        for (const auto &waypoint : waypoints_) {
            if (!waypoint_connections || !waypoint_connections->contains(waypoint)) {
                createConnection(player, waypoint);
            }
        }
    }

    void removePlayer(Player player)
    {
        if (const auto row = connections_.find(player); row != connections_.end()) {
            for (auto &[waypoint, connection] : row->second) {
                connection.disconnect();
            }
            connections_.erase(row);
        }
        untrackWaypoint(player);
        players_.erase(player);
    }

    void breakAllConnections()
    {
        for (auto &[player, row] : connections_) {
            for (auto &[waypoint, connection] : row) {
                connection.disconnect();
            }
        }
        connections_.clear();
    }

    void remakeConnections(Player waypoint)
    {
        for (const auto &player : players_) {
            createConnection(player, waypoint);
        }
    }

    [[nodiscard]] const boost::unordered_flat_set<Player> &transmitters() const { return waypoints_; }

    [[nodiscard]] const boost::unordered_flat_set<Player> &players() const { return players_; }

    template <typename Function>
    void forEachConnection(Player player, Function &&function)
    {
        if (const auto row = connections_.find(player); row != connections_.end()) {
            for (auto &[waypoint, connection] : row->second) {
                function(connection);
            }
        }
    }

    [[nodiscard]] Connection *find(Player player, Player waypoint)
    {
        const auto row = connections_.find(player);
        if (row == connections_.end()) {
            return nullptr;
        }
        const auto it = row->second.find(waypoint);
        return it == row->second.end() ? nullptr : &it->second;
    }

private:
    void createConnection(Player player, Player waypoint)
    {
        if (player == waypoint || !hooks_.isLocatorBarEnabledFor(player)) {
            return;
        }
        if (auto connection = hooks_.makeWaypointConnectionWith(waypoint, player)) {
            auto &stored = connections_[player].insert_or_assign(waypoint, std::move(*connection)).first->second;
            stored.connect();
            return;
        }
        if (const auto row = connections_.find(player); row != connections_.end()) {
            if (const auto it = row->second.find(waypoint); it != row->second.end()) {
                auto removed = std::move(it->second);
                row->second.erase(it);
                removed.disconnect();
            }
        }
    }

    void updateConnection(Player player, Player waypoint, Connection &connection)
    {
        if (player == waypoint || !hooks_.isLocatorBarEnabledFor(player)) {
            return;
        }
        if (!connection.isBroken()) {
            connection.update();
            return;
        }
        if (auto new_connection = hooks_.makeWaypointConnectionWith(waypoint, player)) {
            new_connection->connect();
            connections_[player].insert_or_assign(waypoint, std::move(*new_connection));
            return;
        }
        connection.disconnect();
        if (const auto row = connections_.find(player); row != connections_.end()) {
            row->second.erase(waypoint);
        }
    }

    Hooks hooks_;
    boost::unordered_flat_set<Player> waypoints_;
    boost::unordered_flat_set<Player> players_;
    boost::unordered_flat_map<Player, boost::unordered_flat_map<Player, Connection>> connections_;
};

}  // namespace endstone::core
