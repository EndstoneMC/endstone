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
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <memory>
#include <numbers>
#include <optional>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

#include "bedrock/network/packet/locator_bar_packet.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/actor/player/player_list_entry.h"
#include "bedrock/world/level/level.h"
#include "endstone/core/waypoints/server_waypoint_manager.h"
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

bool hasTurned(const Vec3 &viewer, const Vec3 &previous, const Vec3 &current)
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

struct WaypointPlayer {
    ActorUniqueID id;
    std::optional<mce::Color> color;
    Vec3 position{};
    DimensionType dimension{};
    bool is_spectator = false;
    bool is_hidden = false;
    bool is_equipment_hidden = false;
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
        position = player.getPosition();
        dimension = player.getDimensionId();
        is_spectator = player.isSpectator();
        is_hidden = player.isDead() || player.isInvisible() || player.isSneaking();
        is_equipment_hidden = player.isEquipmentHidden();
        return position.x != old_position.x || position.y != old_position.y || position.z != old_position.z ||
               dimension != old_dimension || is_spectator != old_spectator || is_hidden != old_hidden ||
               is_equipment_hidden != old_equipment_hidden;
    }
};

std::uint32_t chunk_tick_range = 0;

class PlayerWaypointConnection {
public:
    PlayerWaypointConnection(WaypointPlayer *receiver, WaypointPlayer *source) : receiver_(receiver), source_(source)
    {
        static std::mt19937_64 random{std::random_device{}()};
        handle_.uuid = mce::UUID(random(), random());
        color_ = source->color;
    }

    void connect()
    {
        action_ = Action::Add;
        record_flags_ = flag(UpdateFlags::All);
        update();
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

    void update()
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
             hasTurned(viewer.position, client_world_position_->pos, observed.position))) {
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

    [[nodiscard]] bool isBroken() const { return false; }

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

bool locator_bar_enabled = false;

struct WaypointHooks {
    bool isLocatorBarEnabledFor(WaypointPlayer *) const { return locator_bar_enabled; }

    bool isTransmittingWaypoint(WaypointPlayer *) const { return true; }

    std::optional<PlayerWaypointConnection> makeWaypointConnectionWith(WaypointPlayer *waypoint,
                                                                       WaypointPlayer *player) const
    {
        return PlayerWaypointConnection{player, waypoint};
    }
};

using WaypointManager =
    endstone::core::ServerWaypointManager<WaypointPlayer *, PlayerWaypointConnection, WaypointHooks>;

WaypointManager waypoint_manager{WaypointHooks{}};
std::unordered_map<std::int64_t, std::unique_ptr<WaypointPlayer>> waypoint_players;
std::optional<std::uint64_t> last_tick;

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
    for (auto *player : added) {
        waypoint_manager.addPlayer(player);
    }
    for (auto *player : moved) {
        player->moved = true;
    }
    for (auto *player : moved) {
        waypoint_manager.updateWaypoint(player);
        waypoint_manager.updatePlayer(player, [](const WaypointPlayer *waypoint) { return waypoint->moved; });
    }
    for (auto *player : moved) {
        player->moved = false;
    }
}
}  // namespace

void VanillaWaypointManager::update(Player &self, ServerLocatorBar &server_locator_bar, bool is_locator_bar_enabled)
{
    auto &level = self.getLevel();
    chunk_tick_range = level.getChunkTickRange();
    if (locator_bar_enabled != is_locator_bar_enabled) {
        locator_bar_enabled = is_locator_bar_enabled;
        if (locator_bar_enabled) {
            for (auto *waypoint :
                 std::vector(waypoint_manager.transmitters().begin(), waypoint_manager.transmitters().end())) {
                waypoint_manager.remakeConnections(waypoint);
            }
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
    waypoint_manager.forEachConnection(viewer,
                                       [](PlayerWaypointConnection &connection) { connection.consumeChanges(); });
    if (viewer->payloads.empty()) {
        return;
    }
    const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::LocatorBarPacket);
    auto &pk = static_cast<LocatorBarPacket &>(*packet);
    pk.payload.waypoints = std::move(viewer->payloads);
    viewer->payloads.clear();
    level.getPacketSender()->sendToClient(self.tryGetComponent<UserEntityIdentifierComponent>(), pk);
}
