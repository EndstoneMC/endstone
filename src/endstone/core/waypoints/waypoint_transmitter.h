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
#include <optional>
#include <vector>

#include "bedrock/core/math/color.h"
#include "bedrock/core/math/vec2.h"
#include "bedrock/core/math/vec3.h"
#include "bedrock/entity/components/user_entity_identifier_component.h"
#include "bedrock/network/packet/locator_bar_packet.h"
#include "bedrock/shared_types/world/level/world_position.h"
#include "bedrock/world/actor/actor_unique_id.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/level/dimension/dimension_type.h"
#include "bedrock/world/level/player_location_sender.h"
#include "bedrock/world/server_waypoint_group.h"
#include "bedrock/world/waypoint_group.h"
#include "endstone/core/waypoints/turn_test.h"

namespace endstone::core {

class ServerWaypointManager;

struct WaypointTransmitter {
    class LocatorBarConnection {
    public:
        LocatorBarConnection(const ServerWaypointManager &manager, WaypointTransmitter *receiver,
                             WaypointTransmitter *source);

        void connect(TurnTest &turn);
        void disconnect();
        void update(TurnTest &turn);
        void consumeChanges();

    private:
        struct Texture {
            int lower_bound;
            std::optional<int> upper_bound;
            const char *texture_path;
            Vec2 icon_size;
        };
        static const Texture TEXTURES[];

        [[nodiscard]] bool calculateIsVisible() const;
        void flush();

        const ServerWaypointManager *manager_;
        WaypointTransmitter *receiver_;
        WaypointTransmitter *source_;
        WaypointGroup::WaypointHandle handle_;
        WorldPosition world_position_{{0.0F, 0.0F, 0.0F}, DimensionType{-1}};
        std::optional<mce::Color> color_;
        const Texture *texture_ = nullptr;
        Vec2 icon_size_{0.0F, 0.0F};
        bool is_visible_ = false;
        bool client_position_authority_ = false;
        std::uint32_t update_flags_;
        std::optional<WorldPosition> client_world_position_;
        ServerWaypointGroup::Action action_ = ServerWaypointGroup::Action::None;
        std::uint32_t record_flags_ = 0;
    };

    class PlayerLocationConnection {
    public:
        PlayerLocationConnection(ServerWaypointManager &manager, WaypointTransmitter *receiver,
                                 WaypointTransmitter *source);

        void update(TurnTest &turn);
        void reset();

    private:
        [[nodiscard]] bool shouldSendPositionPacket(TurnTest &turn) const;
        void hide();

        ServerWaypointManager *manager_;
        WaypointTransmitter *receiver_;
        WaypointTransmitter *source_;
        std::optional<Vec3> sent_position_;
    };

    class Connection {
    public:
        Connection(ServerWaypointManager &manager, WaypointTransmitter *receiver, WaypointTransmitter *source);

        void connect();
        void disconnect();
        void update();
        void connectWaypoint();
        void disconnectWaypoint();
        void connectLocation();
        void resetLocation();
        void consumeChanges();

    private:
        void updateLocation(TurnTest &turn);

        ServerWaypointManager *manager_;
        WaypointTransmitter *receiver_;
        WaypointTransmitter *source_;
        std::optional<LocatorBarConnection> waypoint_;
        PlayerLocationConnection location_;
    };

    bool update(const Player &player);

    ActorUniqueID id;
    const UserEntityIdentifierComponent *user = nullptr;
    std::optional<mce::Color> color;
    Vec3 position{};
    DimensionType dimension{};
    bool is_spectator = false;
    bool is_hidden = false;
    bool is_equipment_hidden = false;
    bool is_location_hidden = false;
    PlayerLocationSender::PlayerLocationData location{std::nullopt, DimensionType{}, false};
    std::vector<LocatorBarWaypointPayload> payloads;
    bool seen = false;
    bool moved = false;
};

}  // namespace endstone::core
