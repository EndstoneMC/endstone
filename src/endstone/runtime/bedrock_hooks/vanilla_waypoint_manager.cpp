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

#include "bedrock/world/actor/player/vanilla_waypoint_manager.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <memory>
#include <numbers>
#include <optional>
#include <random>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_set.hpp>

#include "bedrock/network/packet/locator_bar_packet.h"
#include "bedrock/network/packet/player_location_packet.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/actor/player/player_list_entry.h"
#include "bedrock/world/level/level.h"
#include "bedrock/world/level/player_list_manager.h"
#include "bedrock/world/level/player_location_sender.h"
#include "endstone/runtime/hook.h"

namespace {
using Action = ServerWaypointGroup::Action;
using UpdateFlags = ServerWaypoint::UpdateFlags;

constexpr auto flag(UpdateFlags flag)
{
    return static_cast<std::uint32_t>(flag);
}

struct Texture {
    int lower_bound;
    std::optional<int> upper_bound;
    const char *texture_path;
    Vec2 icon_size;
};

constexpr Texture TEXTURES[] = {
    {0, 128, "textures/ui/locator_bar_dot_0", {1.0F, 1.0F}},
    {128, 230, "textures/ui/locator_bar_dot_1", {1.0F, 1.0F}},
    {230, 332, "textures/ui/locator_bar_dot_2", {0.6F, 0.6F}},
    {332, std::nullopt, "textures/ui/locator_bar_dot_3", {0.2F, 0.2F}},
};

float distance(const Vec3 &a, const Vec3 &b)
{
    return std::sqrt((((a.x - b.x) * (a.x - b.x)) + ((a.y - b.y) * (a.y - b.y))) + ((a.z - b.z) * (a.z - b.z)));
}

Vec3 normalized(const Vec3 &v)
{
    const auto length = std::sqrt(((v.x * v.x) + (v.y * v.y)) + (v.z * v.z));
    if (length < 0.0001F) {
        return {0.0F, 0.0F, 0.0F};
    }
    return {v.x / length, v.y / length, v.z / length};
}

bool hasTurnedByAngle(const Vec3 &viewer, const Vec3 &previous, const Vec3 &current)
{
    const auto a = normalized(previous - viewer);
    const auto b = normalized(current - viewer);
    const auto cx = (a.y * b.z) - (a.z * b.y);
    const auto cy = (a.z * b.x) - (a.x * b.z);
    const auto cz = (a.x * b.y) - (a.y * b.x);
    const auto dot = ((a.x * b.x) + (b.y * a.y)) + (a.z * b.z);
    constexpr auto pi = std::numbers::pi_v<float>;
    auto angle = std::fmod(std::atan2(std::sqrt(((cx * cx) + (cy * cy)) + (cz * cz)), dot) + pi, 2.0F * pi);
    if (angle < 0.0F) {
        angle += 2.0F * pi;
    }
    return angle - pi > 0.06981317F;
}

bool hasTurned(const Vec3 &viewer, const Vec3 &previous, const Vec3 &current)
{
    const auto u = previous - viewer;
    const auto v = current - viewer;
    const auto dot = ((u.x * v.x) + (u.y * v.y)) + (u.z * v.z);
    if (dot > 0.0F && u.lengthSquared() >= 1e-6F && v.lengthSquared() >= 1e-6F) {
        const auto cx = (u.y * v.z) - (u.z * v.y);
        const auto cy = (u.z * v.x) - (u.x * v.z);
        const auto cz = (u.x * v.y) - (u.y * v.x);
        const auto cross = ((cx * cx) + (cy * cy)) + (cz * cz);
        if (cross > 0.0049F * (dot * dot)) {
            return true;
        }
        if (cross < 0.00488F * (dot * dot)) {
            return false;
        }
    }
    return hasTurnedByAngle(viewer, previous, current);
}

class TurnTest {
public:
    bool operator()(const Vec3 &viewer, const Vec3 &previous, const Vec3 &current)
    {
        if (!previous_ || std::bit_cast<std::array<std::uint32_t, 3>>(*previous_) !=
                              std::bit_cast<std::array<std::uint32_t, 3>>(previous)) {
            previous_ = previous;
            turned_ = hasTurned(viewer, previous, current);
        }
        return turned_;
    }

private:
    std::optional<Vec3> previous_;
    bool turned_ = false;
};

struct WaypointPlayer {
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

    bool update(const Player &player)
    {
        const auto old_position = position;
        const auto old_dimension = dimension;
        const auto old_spectator = is_spectator;
        const auto old_hidden = is_hidden;
        const auto old_equipment_hidden = is_equipment_hidden;
        const auto old_location_hidden = is_location_hidden;
        user = player.tryGetComponent<UserEntityIdentifierComponent>();
        position = player.getPosition();
        dimension = player.getDimensionId();
        is_spectator = player.isSpectator();
        is_hidden = player.isDead() || player.isInvisible() || player.isSneaking();
        is_equipment_hidden = player.isEquipmentHidden();
        is_location_hidden = player.isSneaking() || !player.isAlive() || is_equipment_hidden || player.isInvisible();
        if (is_spectator) {
            location = {position, dimension, true};
        }
        else if (is_location_hidden) {
            location = {std::nullopt, dimension, false};
        }
        else {
            location = {position, dimension, false};
        }
        return position.x != old_position.x || position.y != old_position.y || position.z != old_position.z ||
               dimension != old_dimension || is_spectator != old_spectator || is_hidden != old_hidden ||
               is_equipment_hidden != old_equipment_hidden || is_location_hidden != old_location_hidden;
    }
};

const Level *bound_level = nullptr;
std::uint32_t chunk_tick_range = 0;
bool locator_bar_enabled = false;

struct LocationPass {
    const PlayerLocationSender *sender = nullptr;
    PacketSender *packet_sender = nullptr;
    float simulation_distance = 0.0F;
    bool reconnect = false;
    std::shared_ptr<Packet> packet;

    void send(const WaypointPlayer &viewer, const WaypointPlayer &observed, const std::optional<Vec3> &position)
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

LocationPass location_pass;

class PlayerWaypointConnection {
public:
    PlayerWaypointConnection(WaypointPlayer *receiver, WaypointPlayer *source) : receiver_(receiver), source_(source)
    {
        static std::mt19937_64 random{std::random_device{}()};
        handle_.uuid = mce::UUID(random(), random());
        color_ = source->color;
    }

    void connect(TurnTest &turn)
    {
        action_ = Action::Add;
        record_flags_ = flag(UpdateFlags::All);
        update(turn);
    }

    void disconnect()
    {
        if (action_ == Action::Add) {
            action_ = Action::None;
            return;
        }
        auto &payload = receiver_->payloads.emplace_back();
        payload.payload.update_flag = 0;
        payload.handle = handle_;
        payload.action = Action::Remove;
        action_ = Action::None;
    }

    void update(TurnTest &turn)
    {
        const auto &viewer = *receiver_;
        const auto &observed = *source_;
        if (viewer.dimension == observed.dimension) {
            const auto authority = static_cast<float>(static_cast<float>(chunk_tick_range) * 0.95F) * 16.0F >
                                   distance(observed.position, viewer.position);
            if (client_position_authority_ != authority) {
                update_flags_ |= flag(UpdateFlags::ClientPositionAuthority);
                client_position_authority_ = authority;
            }
        }
        else if (client_position_authority_) {
            update_flags_ |= flag(UpdateFlags::ClientPositionAuthority);
            client_position_authority_ = false;
        }

        if (!client_world_position_ || client_world_position_->dimension_type != observed.dimension ||
            (viewer.dimension == observed.dimension && !client_position_authority_ &&
             turn(viewer.position, client_world_position_->pos, observed.position))) {
            update_flags_ |= flag(UpdateFlags::Position);
            client_world_position_ = WorldPosition{observed.position, observed.dimension};
        }
        world_position_ = WorldPosition{observed.position, observed.dimension};

        const auto d = distance(world_position_.pos, viewer.position);
        const Texture *texture = nullptr;
        for (const auto &candidate : TEXTURES) {
            if ((candidate.upper_bound && static_cast<float>(*candidate.upper_bound) <= d) ||
                d < static_cast<float>(candidate.lower_bound)) {
                continue;
            }
            texture = &candidate;
            break;
        }
        if (!texture) {
            if (texture_) {
                update_flags_ |= flag(UpdateFlags::TexturePath);
                texture_ = nullptr;
            }
        }
        else {
            if (texture_ != texture) {
                update_flags_ |= flag(UpdateFlags::TexturePath);
                texture_ = texture;
            }
            if (std::fabs(texture->icon_size.x - icon_size_.x) > FLT_EPSILON ||
                std::fabs(texture->icon_size.y - icon_size_.y) > FLT_EPSILON) {
                update_flags_ |= flag(UpdateFlags::IconSize);
                icon_size_ = texture->icon_size;
            }
        }

        const auto visible = calculateIsVisible();
        if (is_visible_ != visible) {
            update_flags_ |= flag(UpdateFlags::Visibility);
            is_visible_ = visible;
        }
    }

    void consumeChanges()
    {
        const auto flags = update_flags_;
        if (is_visible_) {
            update_flags_ = 0;
            if (flags == 0) {
                return flush();
            }
        }
        else if ((flags & flag(UpdateFlags::Visibility)) != 0) {
            update_flags_ = 0;
        }
        else {
            return flush();
        }
        if (action_ == Action::None) {
            action_ = Action::Update;
            record_flags_ = flags;
        }
        else {
            record_flags_ |= flags;
        }
        flush();
    }

private:
    [[nodiscard]] bool calculateIsVisible() const
    {
        const auto &viewer = *receiver_;
        const auto &observed = *source_;
        if (viewer.dimension != world_position_.dimension_type || !texture_) {
            return false;
        }
        if (observed.is_hidden || observed.is_equipment_hidden) {
            return false;
        }
        if (viewer.is_spectator && observed.is_spectator) {
            return true;
        }
        return !observed.is_spectator;
    }

    void flush()
    {
        if (action_ == Action::None) {
            return;
        }
        auto &payload = receiver_->payloads.emplace_back();
        auto &p = payload.payload;
        p.update_flag = record_flags_;
        if ((record_flags_ & flag(UpdateFlags::Color)) != 0) {
            p.color = color_;
        }
        if ((record_flags_ & flag(UpdateFlags::Position)) != 0) {
            p.world_position = world_position_;
        }
        if ((record_flags_ & flag(UpdateFlags::TexturePath)) != 0) {
            if (texture_) {
                p.texture_path = texture_->texture_path;
            }
        }
        if ((record_flags_ & flag(UpdateFlags::IconSize)) != 0) {
            p.icon_size = icon_size_;
        }
        if ((record_flags_ & flag(UpdateFlags::Visibility)) != 0) {
            p.is_visible = is_visible_;
        }
        if ((record_flags_ & flag(UpdateFlags::ClientPositionAuthority)) != 0) {
            p.client_position_authority = client_position_authority_;
        }
        if (action_ == Action::Add) {
            p.actor_id = source_->id;
        }
        payload.handle = handle_;
        payload.action = action_;
        action_ = Action::None;
        record_flags_ = 0;
    }

    WaypointPlayer *receiver_;
    WaypointPlayer *source_;
    WaypointGroup::WaypointHandle handle_;
    WorldPosition world_position_{{0.0F, 0.0F, 0.0F}, DimensionType{-1}};
    std::optional<mce::Color> color_;
    const Texture *texture_ = nullptr;
    Vec2 icon_size_{0.0F, 0.0F};
    bool is_visible_ = false;
    bool client_position_authority_ = false;
    std::uint32_t update_flags_ = flag(UpdateFlags::All);
    std::optional<WorldPosition> client_world_position_;
    Action action_ = Action::None;
    std::uint32_t record_flags_ = 0;
};

class PlayerLocationConnection {
public:
    PlayerLocationConnection(WaypointPlayer *receiver, WaypointPlayer *source) : receiver_(receiver), source_(source) {}

    void update(TurnTest &turn)
    {
        if (sent_position_) {
            if (!(receiver_->is_spectator && source_->is_spectator) &&
                (source_->is_location_hidden || source_->is_spectator)) {
                hide();
                return;
            }
            if (receiver_->dimension != source_->dimension) {
                hide();
                return;
            }
        }
        if (shouldSendPositionPacket(turn)) {
            location_pass.send(*receiver_, *source_, source_->location.position);
            sent_position_ = source_->location.position;
        }
    }

    void reset() { sent_position_.reset(); }

private:
    [[nodiscard]] bool shouldSendPositionPacket(TurnTest &turn) const
    {
        const auto &viewer = *receiver_;
        const auto &observed = source_->location;
        if (!observed.position.has_value()) {
            return false;
        }
        if (!viewer.is_spectator && observed.is_spectator) {
            return false;
        }
        if (viewer.dimension != observed.dimension) {
            return false;
        }
        const Vec3 &observed_position = *observed.position;
        const float distance = std::sqrt((observed_position - viewer.position).lengthSquared());
        if (distance < location_pass.simulation_distance) {
            return false;
        }
        if (!sent_position_.has_value()) {
            return true;
        }
        const Vec3 &previous_position = *sent_position_;
        if (distance < 432.0F && (observed_position - previous_position).lengthSquared() > 2304.0F) {
            return true;
        }
        return turn(viewer.position, previous_position, observed_position);
    }

    void hide()
    {
        location_pass.send(*receiver_, *source_, std::nullopt);
        sent_position_.reset();
    }

    WaypointPlayer *receiver_;
    WaypointPlayer *source_;
    std::optional<Vec3> sent_position_;
};

class PlayerConnection {
public:
    PlayerConnection(WaypointPlayer *receiver, WaypointPlayer *source)
        : receiver_(receiver), source_(source), location_(receiver, source)
    {
        if (locator_bar_enabled) {
            waypoint_.emplace(receiver, source);
        }
    }

    void connect()
    {
        TurnTest turn;
        if (waypoint_) {
            waypoint_->connect(turn);
        }
        updateLocation(turn);
    }

    void disconnect()
    {
        if (waypoint_) {
            waypoint_->disconnect();
        }
    }

    void update()
    {
        TurnTest turn;
        if (waypoint_) {
            waypoint_->update(turn);
        }
        updateLocation(turn);
    }

    void connectWaypoint()
    {
        TurnTest turn;
        waypoint_.emplace(receiver_, source_).connect(turn);
    }

    void disconnectWaypoint()
    {
        disconnect();
        waypoint_.reset();
    }

    void connectLocation()
    {
        TurnTest turn;
        updateLocation(turn);
    }

    void resetLocation() { location_.reset(); }

    void consumeChanges()
    {
        if (waypoint_) {
            waypoint_->consumeChanges();
        }
    }

private:
    void updateLocation(TurnTest &turn)
    {
        if (location_pass.sender && receiver_->user) {
            location_.update(turn);
        }
    }

    WaypointPlayer *receiver_;
    WaypointPlayer *source_;
    std::optional<PlayerWaypointConnection> waypoint_;
    PlayerLocationConnection location_;
};

class ServerWaypointManager {
public:
    void trackWaypoint(WaypointPlayer *waypoint)
    {
        waypoints_.insert(waypoint);
        for (auto *player : players_) {
            createConnection(player, waypoint);
        }
    }

    void updateWaypoint(WaypointPlayer *waypoint)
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
            if (const auto row = connections_.find(player);
                row == connections_.end() || !row->second.contains(waypoint)) {
                createConnection(player, waypoint);
            }
        }
    }

    void untrackWaypoint(WaypointPlayer *waypoint)
    {
        for (auto &[player, row] : connections_) {
            if (const auto it = row.find(waypoint); it != row.end()) {
                it->second.disconnect();
                row.erase(it);
            }
        }
        waypoints_.erase(waypoint);
    }

    void addPlayer(WaypointPlayer *player)
    {
        players_.insert(player);
        for (auto *waypoint : waypoints_) {
            createConnection(player, waypoint);
        }
        trackWaypoint(player);
    }

    void updatePlayer(WaypointPlayer *player, bool skip_moved_waypoints = false)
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

    void removePlayer(WaypointPlayer *player)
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
        forEachConnection([](PlayerConnection &connection) { connection.disconnect(); });
        connections_.clear();
    }

    void remakeConnections()
    {
        for (auto *waypoint : waypoints_) {
            for (auto *player : players_) {
                createConnection(player, waypoint);
            }
        }
    }

    template <typename Function>
    void forEachConnection(Function &&function)
    {
        for (auto &[player, row] : connections_) {
            for (auto &[waypoint, connection] : row) {
                function(connection);
            }
        }
    }

    template <typename Function>
    void forEachConnection(WaypointPlayer *player, Function &&function)
    {
        if (const auto row = connections_.find(player); row != connections_.end()) {
            for (auto &[waypoint, connection] : row->second) {
                function(connection);
            }
        }
    }

private:
    void createConnection(WaypointPlayer *player, WaypointPlayer *waypoint)
    {
        if (player == waypoint || (!locator_bar_enabled && !location_pass.sender)) {
            return;
        }
        connections_[player].insert_or_assign(waypoint, PlayerConnection{player, waypoint}).first->second.connect();
    }

    boost::unordered_flat_set<WaypointPlayer *> waypoints_;
    boost::unordered_flat_set<WaypointPlayer *> players_;
    boost::unordered_flat_map<WaypointPlayer *, boost::unordered_flat_map<WaypointPlayer *, PlayerConnection>>
        connections_;
};

ServerWaypointManager waypoint_manager;
std::unordered_map<std::int64_t, std::unique_ptr<WaypointPlayer>> waypoint_players;
std::optional<std::uint64_t> last_tick;

void bindLevel(const Level &level)
{
    if (bound_level == &level) {
        return;
    }
    bound_level = &level;
    waypoint_manager = {};
    waypoint_players.clear();
    last_tick.reset();
    locator_bar_enabled = false;
    location_pass = {};
}

void resetLocations()
{
    location_pass.sender = nullptr;
    location_pass.packet_sender = nullptr;
    waypoint_manager.forEachConnection([](PlayerConnection &connection) { connection.resetLocation(); });
    if (!locator_bar_enabled) {
        waypoint_manager.breakAllConnections();
    }
}

void tickPlayers(const Level &level)
{
    std::vector<WaypointPlayer *> added;
    std::vector<WaypointPlayer *> moved;
    for (const auto &user : level.getActiveUsers()) {
        const auto *player = user.tryUnwrap<Player>();
        if (!player) {
            continue;
        }
        const auto id = player->getOrCreateUniqueID();
        auto &waypoint_player = waypoint_players[id.raw_id];
        const auto is_new = !waypoint_player;
        if (is_new) {
            waypoint_player = std::make_unique<WaypointPlayer>();
            waypoint_player->id = id;
            const auto &player_list = level.getPlayerList();
            const auto entry = std::ranges::find(
                player_list, player->getPersistentComponent<UserEntityIdentifierComponent>()->getClientUUID(),
                [](const auto &pair) -> const mce::UUID & { return pair.first; });
            if (entry != player_list.end()) {
                waypoint_player->color = entry->second.color;
            }
        }
        if (waypoint_player->seen) {
            continue;
        }
        waypoint_player->seen = true;
        if (waypoint_player->update(*player) || is_new) {
            (is_new ? added : moved).push_back(waypoint_player.get());
        }
    }
    for (auto it = waypoint_players.begin(); it != waypoint_players.end();) {
        if (!it->second->seen) {
            waypoint_manager.removePlayer(it->second.get());
            it = waypoint_players.erase(it);
            continue;
        }
        it->second->seen = false;
        ++it;
    }
    if (location_pass.reconnect) {
        location_pass.reconnect = false;
        if (locator_bar_enabled) {
            waypoint_manager.forEachConnection([](PlayerConnection &connection) { connection.connectLocation(); });
        }
        else {
            waypoint_manager.remakeConnections();
        }
    }
    for (auto *player : added) {
        waypoint_manager.addPlayer(player);
    }
    for (auto *player : moved) {
        player->moved = true;
    }
    for (auto *player : moved) {
        waypoint_manager.updateWaypoint(player);
        waypoint_manager.updatePlayer(player, true);
    }
    for (auto *player : moved) {
        player->moved = false;
    }
}
}  // namespace

void VanillaWaypointManager::update(Player &self, ServerLocatorBar &server_locator_bar, bool is_locator_bar_enabled)
{
    auto &level = self.getLevel();
    bindLevel(level);
    chunk_tick_range = level.getChunkTickRange();
    if (locator_bar_enabled != is_locator_bar_enabled) {
        locator_bar_enabled = is_locator_bar_enabled;
        if (locator_bar_enabled && location_pass.sender) {
            waypoint_manager.forEachConnection([](PlayerConnection &connection) { connection.connectWaypoint(); });
        }
        else if (locator_bar_enabled) {
            waypoint_manager.remakeConnections();
        }
        else if (location_pass.sender) {
            waypoint_manager.forEachConnection([](PlayerConnection &connection) { connection.disconnectWaypoint(); });
        }
        else {
            waypoint_manager.breakAllConnections();
        }
    }
    if (const auto tick = level.getCurrentServerTick().tick_id; tick != last_tick) {
        last_tick = tick;
        tickPlayers(level);
    }

    const auto it = waypoint_players.find(self.getOrCreateUniqueID().raw_id);
    if (it == waypoint_players.end()) {
        return;
    }
    auto *viewer = it->second.get();
    if (viewer->update(self)) {
        waypoint_manager.updateWaypoint(viewer);
        waypoint_manager.updatePlayer(viewer);
    }
    waypoint_manager.forEachConnection(viewer, [](PlayerConnection &connection) { connection.consumeChanges(); });
    if (viewer->payloads.empty()) {
        return;
    }
    const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::LocatorBarPacket);
    auto &pk = static_cast<LocatorBarPacket &>(*packet);
    pk.payload.waypoints = std::move(viewer->payloads);
    viewer->payloads.clear();
    level.getPacketSender()->sendToClient(self.tryGetComponent<UserEntityIdentifierComponent>(), pk);
}

void PlayerLocationSender::_forEachClientPlayerPair(
    const std::vector<WeakEntityRef> &gameplay_users,
    std::function<void(const UserEntityIdentifierComponent &, const Player &, const Player &)> action)
{
    const Player *any_player = nullptr;
    for (const auto &user : gameplay_users) {
        if ((any_player = user.tryUnwrap<Player>())) {
            break;
        }
    }
    const auto *rule =
        any_player ? any_player->getLevel().getGameRules().getRule(GameRuleId(GameRules::PLAYER_WAYPOINTS)) : nullptr;
    const auto *value = rule ? std::get_if<int>(&rule->getValue()) : nullptr;
    if (!value || *value != 1) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&PlayerLocationSender::_forEachClientPlayerPair, this, gameplay_users,
                                    std::move(action));
        if (location_pass.sender) {
            resetLocations();
        }
        return;
    }
    const auto &level = any_player->getLevel();
    bindLevel(level);
    auto *sender = level.getPlayerListManager()->player_location_sender_.access();
    if (location_pass.sender != sender) {
        if (location_pass.sender) {
            resetLocations();
        }
        location_pass.sender = sender;
        location_pass.reconnect = true;
    }
    location_pass.packet_sender = sender->packet_sender_.access();
    location_pass.simulation_distance = sender->simulation_distance_;
}
