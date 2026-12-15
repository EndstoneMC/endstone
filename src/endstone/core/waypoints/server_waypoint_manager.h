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

#include <cstdint>
#include <memory>
#include <optional>
#include <unordered_map>

#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_set.hpp>

#include "bedrock/network/packet.h"
#include "bedrock/network/packet_sender.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/level/level.h"
#include "bedrock/world/level/player_location_sender.h"
#include "endstone/core/waypoints/waypoint_transmitter.h"

namespace endstone::core {

class ServerWaypointManager {
public:
    void trackWaypoint(WaypointTransmitter *waypoint);
    void updateWaypoint(WaypointTransmitter *waypoint);
    void untrackWaypoint(WaypointTransmitter *waypoint);
    void addPlayer(WaypointTransmitter *player);
    void updatePlayer(WaypointTransmitter *player, bool skip_moved_waypoints = false);
    void removePlayer(WaypointTransmitter *player);
    void breakAllConnections();
    void remakeConnections(WaypointTransmitter *waypoint);

    void tick(::Player &player, bool is_locator_bar_enabled);
    void startPlayerLocations(const PlayerLocationSender &sender, PacketSender &packet_sender,
                              float simulation_distance);
    void stopPlayerLocations();

    [[nodiscard]] std::uint32_t getChunkTickRange() const;
    [[nodiscard]] float getSimulationDistance() const;
    [[nodiscard]] bool isLocatorBarEnabled() const;
    [[nodiscard]] bool isSendingPlayerLocations() const;
    void sendPlayerLocation(const WaypointTransmitter &viewer, const WaypointTransmitter &observed,
                            const std::optional<Vec3> &position);

private:
    void createConnection(WaypointTransmitter *player, WaypointTransmitter *waypoint);
    void tickPlayers(const ::Level &level);

    boost::unordered_flat_set<WaypointTransmitter *> waypoints_;
    boost::unordered_flat_set<WaypointTransmitter *> players_;
    boost::unordered_flat_map<WaypointTransmitter *,
                              boost::unordered_flat_map<WaypointTransmitter *, WaypointTransmitter::Connection>>
        connections_;
    std::unordered_map<std::int64_t, std::unique_ptr<WaypointTransmitter>> transmitters_;
    std::optional<std::uint64_t> last_tick_;
    std::uint32_t chunk_tick_range_ = 0;
    bool locator_bar_enabled_ = false;
    const PlayerLocationSender *location_sender_ = nullptr;
    PacketSender *packet_sender_ = nullptr;
    float simulation_distance_ = 0.0F;
    bool reconnect_locations_ = false;
    std::shared_ptr<Packet> location_packet_;
};

}  // namespace endstone::core
