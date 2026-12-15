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

#include "endstone/core/waypoints/server_waypoint_manager.h"

#include <algorithm>
#include <utility>
#include <vector>

#include "bedrock/network/packet/locator_bar_packet.h"
#include "bedrock/network/packet/player_location_packet.h"
#include "bedrock/world/actor/player/player_list_entry.h"

namespace endstone::core {

ServerWaypointManager::ServerWaypointManager(::Level &level) : level_(level) {}

void ServerWaypointManager::trackWaypoint(WaypointTransmitter *waypoint)
{
    waypoints_.insert(waypoint);
    for (auto *player : players_) {
        createConnection(player, waypoint);
    }
}

void ServerWaypointManager::updateWaypoint(WaypointTransmitter *waypoint)
{
    if (!waypoints_.contains(waypoint)) {
        return;
    }
    for (auto &[player, row] : connections_) {
        if (const auto it = row.find(waypoint); it != row.end()) {
            it->second.update();
        }
    }
    for (auto *player : players_) {
        if (const auto row = connections_.find(player); row == connections_.end() || !row->second.contains(waypoint)) {
            createConnection(player, waypoint);
        }
    }
}

void ServerWaypointManager::untrackWaypoint(WaypointTransmitter *waypoint)
{
    for (auto &[player, row] : connections_) {
        if (const auto it = row.find(waypoint); it != row.end()) {
            it->second.disconnect();
            row.erase(it);
        }
    }
    waypoints_.erase(waypoint);
}

void ServerWaypointManager::addPlayer(WaypointTransmitter *player)
{
    players_.insert(player);
    for (auto *waypoint : waypoints_) {
        createConnection(player, waypoint);
    }
    trackWaypoint(player);
}

void ServerWaypointManager::updatePlayer(WaypointTransmitter *player, bool skip_moved_waypoints)
{
    const auto row = connections_.find(player);
    auto *connections = row != connections_.end() ? &row->second : nullptr;
    if (connections) {
        for (auto &[waypoint, connection] : *connections) {
            if (!skip_moved_waypoints || !waypoint->moved) {
                connection.update();
            }
        }
    }
    for (auto *waypoint : waypoints_) {
        if (!connections || !connections->contains(waypoint)) {
            createConnection(player, waypoint);
        }
    }
}

void ServerWaypointManager::removePlayer(WaypointTransmitter *player)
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

void ServerWaypointManager::breakAllConnections()
{
    for (auto &[player, row] : connections_) {
        for (auto &[waypoint, connection] : row) {
            connection.disconnect();
        }
    }
    connections_.clear();
}

void ServerWaypointManager::remakeConnections(WaypointTransmitter *waypoint)
{
    for (auto *player : players_) {
        createConnection(player, waypoint);
    }
}

void ServerWaypointManager::tick(::Player &player, bool is_locator_bar_enabled)
{
    if (locator_bar_enabled_ != is_locator_bar_enabled) {
        locator_bar_enabled_ = is_locator_bar_enabled;
        if (locator_bar_enabled_ && location_sender_) {
            for (auto &[receiver, row] : connections_) {
                for (auto &[waypoint, connection] : row) {
                    connection.connectWaypoint();
                }
            }
        }
        else if (locator_bar_enabled_) {
            for (auto *waypoint : waypoints_) {
                remakeConnections(waypoint);
            }
        }
        else if (location_sender_) {
            for (auto &[receiver, row] : connections_) {
                for (auto &[waypoint, connection] : row) {
                    connection.disconnectWaypoint();
                }
            }
        }
        else {
            breakAllConnections();
        }
    }
    if (const auto tick = level_.getCurrentServerTick(); tick != last_tick_) {
        last_tick_ = tick;
        tickPlayers();
    }

    const auto it = transmitters_.find(player.getOrCreateUniqueID());
    if (it == transmitters_.end()) {
        return;
    }
    auto *viewer = it->second.get();
    if (viewer->update(player)) {
        updateWaypoint(viewer);
        updatePlayer(viewer);
    }
    if (const auto row = connections_.find(viewer); row != connections_.end()) {
        for (auto &[waypoint, connection] : row->second) {
            connection.consumeChanges();
        }
    }
    if (viewer->payloads.empty()) {
        return;
    }
    const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::LocatorBarPacket);
    auto &pk = static_cast<LocatorBarPacket &>(*packet);
    pk.payload.waypoints = std::move(viewer->payloads);
    viewer->payloads.clear();
    player.sendNetworkPacket(pk);
}

void ServerWaypointManager::startPlayerLocations(const PlayerLocationSender &sender)
{
    if (location_sender_ != &sender) {
        stopPlayerLocations();
        location_sender_ = &sender;
        reconnect_locations_ = true;
    }
}

void ServerWaypointManager::stopPlayerLocations()
{
    if (!location_sender_) {
        return;
    }
    location_sender_ = nullptr;
    for (auto &[receiver, row] : connections_) {
        for (auto &[waypoint, connection] : row) {
            connection.resetLocation();
        }
    }
    if (!locator_bar_enabled_) {
        breakAllConnections();
    }
}

std::uint32_t ServerWaypointManager::getChunkTickRange() const
{
    return level_.getChunkTickRange();
}

float ServerWaypointManager::getSimulationDistance() const
{
    return location_sender_->simulation_distance_;
}

bool ServerWaypointManager::isLocatorBarEnabled() const
{
    return locator_bar_enabled_;
}

bool ServerWaypointManager::isSendingPlayerLocations() const
{
    return location_sender_ != nullptr;
}

void ServerWaypointManager::sendPlayerLocation(const WaypointTransmitter &viewer, const WaypointTransmitter &observed,
                                               const std::optional<Vec3> &position)
{
    const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::PlayerLocation);
    auto &pk = static_cast<PlayerLocationPacket &>(*packet);
    pk.payload.id = observed.id;
    if (position) {
        pk.payload.location = PlayerLocationPacketPayload::CoordinatesLocation{
            PlayerLocationPacketPayload::Type::PLAYER_LOCATION_COORDINATES, *position};
    }
    else {
        pk.payload.location =
            PlayerLocationPacketPayload::HiddenLocation{PlayerLocationPacketPayload::Type::PLAYER_LOCATION_HIDE};
    }
    location_sender_->packet_sender_.access()->sendToClient(viewer.user, pk);
}

void ServerWaypointManager::createConnection(WaypointTransmitter *player, WaypointTransmitter *waypoint)
{
    if (player == waypoint || (!locator_bar_enabled_ && !location_sender_)) {
        return;
    }
    connections_[player]
        .insert_or_assign(waypoint, WaypointTransmitter::Connection{*this, player, waypoint})
        .first->second.connect();
}

void ServerWaypointManager::tickPlayers()
{
    boost::unordered_flat_set<WaypointTransmitter *> active;
    std::vector<WaypointTransmitter *> added;
    std::vector<WaypointTransmitter *> moved;
    for (const auto &user : level_.getActiveUsers()) {
        const auto *player = user.tryUnwrap<::Player>();
        if (!player) {
            continue;
        }
        const auto id = player->getOrCreateUniqueID();
        auto &transmitter = transmitters_[id];
        const auto is_new = !transmitter;
        if (is_new) {
            transmitter = std::make_unique<WaypointTransmitter>();
            transmitter->id = id;
        }
        if (!active.insert(transmitter.get()).second) {
            continue;
        }
        const auto changed = transmitter->update(*player);
        if (is_new) {
            const auto &player_list = level_.getPlayerList();
            const auto entry = std::ranges::find(player_list, transmitter->user->getClientUUID(),
                                                 [](const auto &pair) -> const mce::UUID & { return pair.first; });
            if (entry != player_list.end()) {
                transmitter->color = entry->second.color;
            }
            added.push_back(transmitter.get());
        }
        else if (changed) {
            moved.push_back(transmitter.get());
        }
    }
    for (auto it = transmitters_.begin(); it != transmitters_.end();) {
        if (!active.contains(it->second.get())) {
            removePlayer(it->second.get());
            it = transmitters_.erase(it);
            continue;
        }
        ++it;
    }
    if (reconnect_locations_) {
        reconnect_locations_ = false;
        if (locator_bar_enabled_) {
            for (auto &[receiver, row] : connections_) {
                for (auto &[waypoint, connection] : row) {
                    connection.updateLocation();
                }
            }
        }
        else {
            for (auto *waypoint : waypoints_) {
                remakeConnections(waypoint);
            }
        }
    }
    for (auto *player : added) {
        addPlayer(player);
    }
    for (auto *player : moved) {
        player->moved = true;
    }
    for (auto *player : moved) {
        updateWaypoint(player);
        updatePlayer(player, true);
    }
    for (auto *player : moved) {
        player->moved = false;
    }
}

}  // namespace endstone::core
