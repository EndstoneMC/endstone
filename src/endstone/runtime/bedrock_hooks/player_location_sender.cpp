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

#include "bedrock/world/level/player_location_sender.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

#include "bedrock/network/packet/player_location_packet.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/level/level.h"
#include "endstone/core/waypoints/server_waypoint_manager.h"
#include "endstone/runtime/hook.h"

namespace {
struct LocatedPlayer {
    ActorUniqueID id;
    const UserEntityIdentifierComponent *user = nullptr;
    Vec3 position{};
    DimensionType dimension{};
    bool is_spectator = false;
    bool is_hidden = false;
    PlayerLocationSender::PlayerLocationData data{std::nullopt, DimensionType{}, false};
    bool seen = false;
    bool moved = false;

    bool update(const Player &player)
    {
        const auto old_position = position;
        const auto old_dimension = dimension;
        const auto old_spectator = is_spectator;
        const auto old_hidden = is_hidden;
        user = player.tryGetComponent<UserEntityIdentifierComponent>();
        position = player.getPosition();
        dimension = player.getDimensionId();
        is_spectator = player.isSpectator();
        is_hidden = player.isSneaking() || !player.isAlive() || player.isEquipmentHidden() || player.isInvisible();
        if (is_spectator) {
            data = {position, dimension, true};
        }
        else if (is_hidden) {
            data = {std::nullopt, dimension, false};
        }
        else {
            data = {position, dimension, false};
        }
        return position.x != old_position.x || position.y != old_position.y || position.z != old_position.z ||
               dimension != old_dimension || is_spectator != old_spectator || is_hidden != old_hidden;
    }
};

struct LocationPass {
    const PlayerLocationSender *sender = nullptr;
    PacketSender *packet_sender = nullptr;
    std::shared_ptr<Packet> packet;
    std::function<bool(const LocatedPlayer &, const std::optional<Vec3> &,
                       const PlayerLocationSender::PlayerLocationData &)>
        should_send;

    void send(const LocatedPlayer &viewer, const LocatedPlayer &observed, const std::optional<Vec3> &position)
    {
        if (!packet) {
            packet = MinecraftPackets::createPacket(MinecraftPacketIds::PlayerLocation);
        }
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
        packet_sender->sendToClient(viewer.user, pk);
    }
};

LocationPass pass;

class PlayerLocationConnection {
public:
    PlayerLocationConnection(LocatedPlayer *receiver, LocatedPlayer *source) : receiver_(receiver), source_(source) {}

    void connect() { update(); }

    void disconnect() {}

    void update()
    {
        if (sent_position_) {
            if (!(receiver_->is_spectator && source_->is_spectator) && (source_->is_hidden || source_->is_spectator)) {
                hide();
                return;
            }
            if (receiver_->dimension != source_->dimension) {
                hide();
                return;
            }
        }
        if (pass.should_send(*receiver_, sent_position_, source_->data)) {
            pass.send(*receiver_, *source_, source_->data.position);
            sent_position_ = source_->data.position;
        }
    }

    [[nodiscard]] bool isBroken() const { return false; }

private:
    void hide()
    {
        pass.send(*receiver_, *source_, std::nullopt);
        sent_position_.reset();
    }

    LocatedPlayer *receiver_;
    LocatedPlayer *source_;
    std::optional<Vec3> sent_position_;
};

struct LocationHooks {
    bool isLocatorBarEnabledFor(LocatedPlayer *player) const { return player->user != nullptr; }

    bool isTransmittingWaypoint(LocatedPlayer *) const { return true; }

    std::optional<PlayerLocationConnection> makeWaypointConnectionWith(LocatedPlayer *waypoint,
                                                                       LocatedPlayer *player) const
    {
        return PlayerLocationConnection{player, waypoint};
    }
};

using LocationManager = endstone::core::ServerWaypointManager<LocatedPlayer *, PlayerLocationConnection, LocationHooks>;

LocationManager location_manager{LocationHooks{}};
std::unordered_map<std::int64_t, std::unique_ptr<LocatedPlayer>> located_players;

void reset()
{
    location_manager = LocationManager{LocationHooks{}};
    located_players.clear();
    pass.sender = nullptr;
}

bool isPlayerWaypointsEnabled(const Level &level)
{
    const auto *rule = level.getGameRules().getRule(GameRuleId(GameRules::PLAYER_WAYPOINTS));
    if (!rule) {
        return false;
    }
    const auto *value = std::get_if<int>(&rule->getValue());
    return value && *value == 1;
}
}  // namespace

void PlayerLocationSender::_forEachClientPlayerPair(
    const std::vector<WeakEntityRef> &gameplay_users,
    std::function<void(const UserEntityIdentifierComponent &, const Player &, const Player &)> action)
{
#ifdef _WIN32
    const auto *callable = reinterpret_cast<void *const *>(&action)[7];
#else
    const auto *callable = reinterpret_cast<void *const *>(&action)[4];
#endif
    auto *sender = callable ? static_cast<PlayerLocationSender *const *>(callable)[1] : nullptr;
    const Player *any_player = nullptr;
    for (const auto &user : gameplay_users) {
        if ((any_player = user.tryUnwrap<Player>())) {
            break;
        }
    }
    if (!sender || !any_player || !isPlayerWaypointsEnabled(any_player->getLevel())) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&PlayerLocationSender::_forEachClientPlayerPair, this, gameplay_users,
                                    std::move(action));
        reset();
        return;
    }
    if (pass.sender != sender) {
        reset();
        pass.sender = sender;
    }
    pass.packet_sender = sender->packet_sender_.access();
    pass.should_send = [sender](const LocatedPlayer &viewer, const std::optional<Vec3> &previous,
                                const PlayerLocationData &data) {
        return sender->_shouldSendPositionPacket(viewer.position, viewer.dimension, viewer.is_spectator, previous,
                                                 data);
    };

    std::vector<LocatedPlayer *> added;
    std::vector<LocatedPlayer *> moved;
    for (const auto &user : gameplay_users) {
        const auto *player = user.tryUnwrap<Player>();
        if (!player) {
            continue;
        }
        const auto id = player->getOrCreateUniqueID();
        auto &located = located_players[id.raw_id];
        const auto is_new = !located;
        if (is_new) {
            located = std::make_unique<LocatedPlayer>();
            located->id = id;
        }
        if (located->seen) {
            continue;
        }
        located->seen = true;
        if (located->update(*player) || is_new) {
            (is_new ? added : moved).push_back(located.get());
        }
    }

    for (auto it = located_players.begin(); it != located_players.end();) {
        if (!it->second->seen) {
            location_manager.removePlayer(it->second.get());
            it = located_players.erase(it);
            continue;
        }
        it->second->seen = false;
        ++it;
    }
    for (auto *player : added) {
        location_manager.addPlayer(player);
    }
    for (auto *player : moved) {
        player->moved = true;
    }
    for (auto *player : moved) {
        location_manager.updateWaypoint(player);
        location_manager.updatePlayer(player, [](const LocatedPlayer *waypoint) { return waypoint->moved; });
    }
    for (auto *player : moved) {
        player->moved = false;
    }
}
