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

#include "endstone/core/boss/boss_bar.h"

#include <algorithm>
#include <memory>
#include <mutex>
#include <optional>
#include <utility>
#include <vector>

#include "bedrock/network/packet.h"
#include "bedrock/network/packet/add_actor_packet.h"
#include "bedrock/network/packet/boss_event_packet.h"
#include "bedrock/network/packet/remove_actor_packet.h"
#include "bedrock/world/actor/actor_data_ids.h"
#include "bedrock/world/actor/actor_flags.h"
#include "bedrock/world/actor/synched_actor_data.h"
#include "bedrock/world/level/block_source.h"
#include "bedrock/world/level/level.h"
#include "endstone/check.h"
#include "endstone/core/player.h"
#include "endstone/core/server.h"

namespace endstone::core {

namespace {
struct BossBarRegistry {
    std::mutex mutex;
    std::vector<WeakReference<EndstoneBossBar>> bars;
};

BossBarRegistry &getBossBarRegistry()
{
    static auto *registry = new BossBarRegistry();
    return *registry;
}

struct BossBarState {
    ActorUniqueID actor_id;
    ActorRuntimeID actor_runtime_id;
    std::string title;
    float progress;
    BarColor color;
    BarStyle style;
};

// The client ignores boss events for an actor it does not know.
void sendAddActor(const ::Player &handle, const BossBarState &state)
{
    const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::AddActor);
    auto &payload = std::static_pointer_cast<AddActorPacket>(packet)->payload;
    payload.entity_id = state.actor_id;
    payload.runtime_id = state.actor_runtime_id;
    payload.actor_type = "minecraft:creeper";
    const auto &region = handle.getDimensionBlockSource();
    const auto &pos = handle.getPosition();
    payload.pos = {pos.x,
                   std::clamp(pos.y - 10.0F, static_cast<float>(region.getMinHeight()),
                              static_cast<float>(region.getMaxHeight() - 1)),
                   pos.z};
    payload.data.data.emplace_back(std::make_unique<DataItem2<SynchedActorData::TypeInt64>>(
        DataItemType::Int64, static_cast<DataItem::ID>(ActorDataIDs::RESERVED_0),
        SynchedActorData::TypeInt64{1} << std::to_underlying(ActorFlags::INVISIBLE)));
    payload.data.data.emplace_back(std::make_unique<DataItem2<SynchedActorData::TypeFloat>>(
        DataItemType::Float, static_cast<DataItem::ID>(ActorDataIDs::RESERVED_038), 0.0F));
    handle.sendNetworkPacket(*packet);
}

void sendRemoveActor(const ::Player &handle, const BossBarState &state)
{
    const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::RemoveActor);
    std::static_pointer_cast<RemoveActorPacket>(packet)->payload.entity_id = state.actor_id;
    handle.sendNetworkPacket(*packet);
}

void sendBossEvent(const ::Player &handle, BossEventUpdateType event_type, const BossBarState &state)
{
    if (event_type == BossEventUpdateType::Add) {
        sendAddActor(handle, state);
    }

    const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::BossEvent);
    const auto pk = std::static_pointer_cast<BossEventPacket>(packet);
    pk->payload.boss_id = state.actor_id;
    pk->payload.event_type = event_type;
    pk->payload.name = state.title;
    pk->payload.health_percent = state.progress;
    pk->payload.color = static_cast<BossBarColor>(state.color);
    pk->payload.overlay = static_cast<BossBarOverlay>(state.style);
    // BarFlag::DarkenSky / CreateFog dropped from BossEventPacket in BDS 1.26.32 (cereal-only migration)
    handle.sendNetworkPacket(*packet);

    if (event_type == BossEventUpdateType::Remove) {
        sendRemoveActor(handle, state);
    }
}
}  // namespace

EndstoneBossBar::EndstoneBossBar(std::string title, BarColor color, BarStyle style, const std::vector<BarFlag> &flags)
    : title_(std::move(title)), color_(color), style_(style)
{
    for (auto const &flag : flags) {
        flags_.set(std::to_underlying(flag));
    }
}

NotNull<EndstoneBossBar> EndstoneBossBar::create(std::string title, BarColor color, BarStyle style,
                                                 const std::vector<BarFlag> &flags)
{
    const NotNull<EndstoneBossBar> bar = std::make_shared<EndstoneBossBar>(std::move(title), color, style, flags);
    auto &registry = getBossBarRegistry();
    std::lock_guard lock(registry.mutex);
    std::erase_if(registry.bars, [](const auto &entry) { return entry.expired(); });
    registry.bars.emplace_back(bar);
    return bar;
}

std::string EndstoneBossBar::getTitle() const
{
    return title_;
}

void EndstoneBossBar::setTitle(std::string title)
{
    if (title_ != title) {
        title_ = std::move(title);
        broadcast(BossEventUpdateType::Update_Name);
    }
}

BarColor EndstoneBossBar::getColor() const
{
    return color_;
}

void EndstoneBossBar::setColor(BarColor color)
{
    if (color_ != color) {
        color_ = color;
        broadcast(BossEventUpdateType::Update_Style);
    }
}

BarStyle EndstoneBossBar::getStyle() const
{
    return style_;
}

void EndstoneBossBar::setStyle(BarStyle style)
{
    if (style_ != style) {
        style_ = style;
        broadcast(BossEventUpdateType::Update_Style);
    }
}

bool EndstoneBossBar::hasFlag(BarFlag flag) const
{
    return flags_.test(std::to_underlying(flag));
}

void EndstoneBossBar::addFlag(BarFlag flag)
{
    if (!hasFlag(flag)) {
        flags_.set(std::to_underlying(flag));
        broadcast(BossEventUpdateType::Update_Properties);
    }
}

void EndstoneBossBar::removeFlag(BarFlag flag)
{
    if (hasFlag(flag)) {
        flags_.reset(std::to_underlying(flag));
        broadcast(BossEventUpdateType::Update_Properties);
    }
}

float EndstoneBossBar::getProgress() const
{
    return progress_;
}

void EndstoneBossBar::setProgress(float progress)
{
    Preconditions::checkArgument(progress >= 0.0 && progress <= 1.0, "Progress must be between 0.0 and 1.0");
    if (progress_ != progress) {
        progress_ = progress;
        broadcast(BossEventUpdateType::Update_Percent);
    }
}

bool EndstoneBossBar::isVisible() const
{
    return visible_;
}

void EndstoneBossBar::setVisible(bool visible)
{
    if (visible_ != visible) {
        visible_ = visible;
        for (const auto &player : getPlayers()) {
            send(visible ? BossEventUpdateType::Add : BossEventUpdateType::Remove, *player);
        }
    }
}

void EndstoneBossBar::addPlayer(const NotNull<Player> &player)
{
    players_.emplace(player->getUniqueId());
    if (visible_) {
        send(BossEventUpdateType::Add, *player);
    }
}

void EndstoneBossBar::removePlayer(const NotNull<Player> &player)
{
    if (players_.erase(player->getUniqueId()) > 0 && visible_) {
        send(BossEventUpdateType::Remove, *player);
    }
}

void EndstoneBossBar::removeAll()
{
    for (const auto &player : getPlayers()) {
        removePlayer(player);
    }
}

std::vector<NotNull<Player>> EndstoneBossBar::getPlayers() const
{
    std::vector<NotNull<Player>> players;
    const auto &server = EndstoneServer::getInstance();
    for (auto it = players_.begin(); it != players_.end();) {
        if (const auto player = server.getPlayer(*it)) {
            players.emplace_back(player.value());
            ++it;
        }
        else {
            it = players_.erase(it);
        }
    }
    return players;
}

void EndstoneBossBar::resend(Player &player, ActorUniqueID boss_id)
{
    const auto uuid = player.getUniqueId();
    std::optional<BossBarState> state;
    {
        auto &registry = getBossBarRegistry();
        std::lock_guard lock(registry.mutex);
        for (const auto &entry : registry.bars) {
            const auto bar = entry.get();
            if (bar && bar->actor_id_ == boss_id && bar->visible_ && bar->players_.contains(uuid)) {
                state = {bar->actor_id_, bar->actor_runtime_id_, bar->title_, bar->progress_, bar->color_, bar->style_};
                break;
            }
        }
    }
    if (state) {
        sendBossEvent(static_cast<EndstonePlayer &>(player).getHandle(), BossEventUpdateType::Add, *state);
    }
}

void EndstoneBossBar::send(BossEventUpdateType event_type, Player &player)
{
    auto *handle = static_cast<EndstonePlayer &>(player).tryGetHandle();
    if (!handle) {
        return;
    }
    if (!actor_id_.isValid()) {
        actor_id_ = handle->getLevel().getNewUniqueID();
        actor_runtime_id_ = handle->getLevel().getNextRuntimeID();
    }
    sendBossEvent(*handle, event_type, {actor_id_, actor_runtime_id_, title_, progress_, color_, style_});
}

void EndstoneBossBar::broadcast(BossEventUpdateType event_type)
{
    if (!visible_) {
        return;
    }
    for (const auto &player : getPlayers()) {
        send(event_type, *player);
    }
}

}  // namespace endstone::core
