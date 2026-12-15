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

#include "endstone/core/waypoints/waypoint_transmitter.h"

#include <cfloat>
#include <cmath>
#include <numbers>
#include <random>

#include "bedrock/world/server_waypoint.h"
#include "endstone/core/waypoints/server_waypoint_manager.h"

namespace endstone::core {
namespace {
using Action = ServerWaypointGroup::Action;
using UpdateFlags = ServerWaypoint::UpdateFlags;

constexpr auto flag(UpdateFlags flag)
{
    return static_cast<std::uint32_t>(flag);
}

float distance(const Vec3 &a, const Vec3 &b)
{
    return std::sqrt((a - b).lengthSquared());
}

Vec3 normalized(const Vec3 &v)
{
    const auto length = std::sqrt(v.lengthSquared());
    if (length < 0.0001F) {
        return {0.0F, 0.0F, 0.0F};
    }
    return v / length;
}

bool hasTurned(const Vec3 &viewer, const Vec3 &previous, const Vec3 &current)
{
    const auto u = previous - viewer;
    const auto v = current - viewer;
    const auto dot = u * v;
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
    const auto a = normalized(u);
    const auto b = normalized(v);
    const auto cx = (a.y * b.z) - (a.z * b.y);
    const auto cy = (a.z * b.x) - (a.x * b.z);
    const auto cz = (a.x * b.y) - (a.y * b.x);
    constexpr auto pi = std::numbers::pi_v<float>;
    auto angle = std::fmod(std::atan2(std::sqrt(((cx * cx) + (cy * cy)) + (cz * cz)), a * b) + pi, 2.0F * pi);
    if (angle < 0.0F) {
        angle += 2.0F * pi;
    }
    return angle - pi > 0.06981317F;
}
}  // namespace

const WaypointTransmitter::LocatorBarConnection::Texture WaypointTransmitter::LocatorBarConnection::TEXTURES[] = {
    {0, 128, "textures/ui/locator_bar_dot_0", {1.0F, 1.0F}},
    {128, 230, "textures/ui/locator_bar_dot_1", {1.0F, 1.0F}},
    {230, 332, "textures/ui/locator_bar_dot_2", {0.6F, 0.6F}},
    {332, std::nullopt, "textures/ui/locator_bar_dot_3", {0.2F, 0.2F}},
};

WaypointTransmitter::LocatorBarConnection::LocatorBarConnection(const ServerWaypointManager &manager,
                                                                WaypointTransmitter *receiver,
                                                                WaypointTransmitter *source)
    : manager_(&manager), receiver_(receiver), source_(source), update_flags_(flag(UpdateFlags::All))
{
    static std::mt19937_64 random{std::random_device{}()};
    handle_.uuid = mce::UUID(random(), random());
    color_ = source->color;
}

void WaypointTransmitter::LocatorBarConnection::connect()
{
    action_ = Action::Add;
    record_flags_ = flag(UpdateFlags::All);
    update();
}

void WaypointTransmitter::LocatorBarConnection::disconnect()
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

void WaypointTransmitter::LocatorBarConnection::update()
{
    const auto &viewer = *receiver_;
    const auto &observed = *source_;
    if (viewer.dimension == observed.dimension) {
        const auto authority = static_cast<float>(static_cast<float>(manager_->getChunkTickRange()) * 0.95F) * 16.0F >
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

void WaypointTransmitter::LocatorBarConnection::consumeChanges()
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

bool WaypointTransmitter::LocatorBarConnection::calculateIsVisible() const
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

void WaypointTransmitter::LocatorBarConnection::flush()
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

WaypointTransmitter::PlayerLocationConnection::PlayerLocationConnection(ServerWaypointManager &manager,
                                                                        WaypointTransmitter *receiver,
                                                                        WaypointTransmitter *source)
    : manager_(&manager), receiver_(receiver), source_(source)
{
}

void WaypointTransmitter::PlayerLocationConnection::update()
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
    if (shouldSendPositionPacket()) {
        manager_->sendPlayerLocation(*receiver_, *source_, source_->location.position);
        sent_position_ = source_->location.position;
    }
}

void WaypointTransmitter::PlayerLocationConnection::reset()
{
    sent_position_.reset();
}

bool WaypointTransmitter::PlayerLocationConnection::shouldSendPositionPacket() const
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
    if (distance < manager_->getSimulationDistance()) {
        return false;
    }
    if (!sent_position_.has_value()) {
        return true;
    }
    const Vec3 &previous_position = *sent_position_;
    if (distance < 432.0F && (observed_position - previous_position).lengthSquared() > 2304.0F) {
        return true;
    }
    return hasTurned(viewer.position, previous_position, observed_position);
}

void WaypointTransmitter::PlayerLocationConnection::hide()
{
    manager_->sendPlayerLocation(*receiver_, *source_, std::nullopt);
    sent_position_.reset();
}

WaypointTransmitter::Connection::Connection(ServerWaypointManager &manager, WaypointTransmitter *receiver,
                                            WaypointTransmitter *source)
    : manager_(&manager), receiver_(receiver), source_(source), location_(manager, receiver, source)
{
    if (manager.isLocatorBarEnabled()) {
        waypoint_.emplace(manager, receiver, source);
    }
}

void WaypointTransmitter::Connection::connect()
{
    if (waypoint_) {
        waypoint_->connect();
    }
    updateLocation();
}

void WaypointTransmitter::Connection::disconnect()
{
    if (waypoint_) {
        waypoint_->disconnect();
    }
}

void WaypointTransmitter::Connection::update()
{
    if (waypoint_) {
        waypoint_->update();
    }
    updateLocation();
}

void WaypointTransmitter::Connection::connectWaypoint()
{
    waypoint_.emplace(*manager_, receiver_, source_).connect();
}

void WaypointTransmitter::Connection::disconnectWaypoint()
{
    disconnect();
    waypoint_.reset();
}

void WaypointTransmitter::Connection::connectLocation()
{
    updateLocation();
}

void WaypointTransmitter::Connection::resetLocation()
{
    location_.reset();
}

void WaypointTransmitter::Connection::consumeChanges()
{
    if (waypoint_) {
        waypoint_->consumeChanges();
    }
}

void WaypointTransmitter::Connection::updateLocation()
{
    if (manager_->isSendingPlayerLocations() && receiver_->user) {
        location_.update();
    }
}

bool WaypointTransmitter::update(const ::Player &player)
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

}  // namespace endstone::core
