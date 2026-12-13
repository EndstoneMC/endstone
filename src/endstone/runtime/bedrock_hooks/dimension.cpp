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

#include "bedrock/world/level/dimension/dimension.h"

#include <algorithm>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

#include "bedrock/entity/components/actor_unique_id_component.h"
#include "bedrock/entity/components/user_entity_identifier_component.h"
#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/network/packet_sender.h"
#include "bedrock/server/server_player.h"
#include "bedrock/world/level/level.h"
#include "endstone/runtime/hook.h"

namespace {
struct ActivePlayer {
    WeakEntityRef user;
    std::optional<EntityContext> entity;
    Player *player = nullptr;
};
using ActivePlayers = std::vector<ActivePlayer>;
std::unordered_map<const Level *, std::shared_ptr<ActivePlayers>> active_players;

std::shared_ptr<ActivePlayers> getActivePlayers(const Level &level)
{
    const auto &users = level.getActiveUsers();
    auto &cached = active_players[&level];
    if (cached && std::ranges::equal(users, *cached, [](const WeakEntityRef &user, const ActivePlayer &active) {
            return user.weak_entity == active.user.weak_entity;
        })) {
        return cached;
    }
    auto players = std::make_shared<ActivePlayers>();
    players->reserve(users.size());
    for (const auto &user : users) {
        auto &active = players->emplace_back();
        active.user = user;
        if (auto entity = user.weak_entity.unwrap()) {
            active.entity.emplace(*entity);
            active.player = Player::tryGetFromEntity(*active.entity, true);
        }
    }
    cached = std::move(players);
    return cached;
}

Player *resolve(ActivePlayer &active, bool include_removed)
{
    if (!active.entity || !active.entity->isValid()) {
        return nullptr;
    }
    if (!active.player) {
        return Player::tryGetFromEntity(*active.entity, include_removed);
    }
    return include_removed || !active.player->isRemoved() ? active.player : nullptr;
}
}  // namespace

void Dimension::sendPacketForEntity(const Actor &actor, const Packet &packet, const Player *except)
{
    // #blameMojang - every player in the level is asked whether the actor is relevant, three unique id lookups
    // and a hash each. Fix: read the actor's id once and look it up in each player's nearby actors.
    const auto *actor_id = actor.tryGetComponent<const ActorUniqueIDComponent>();
    if (!actor_id || !actor_id->actor_unique_id.isValid()) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&Dimension::sendPacketForEntity, this, actor, packet, except);
        return;
    }
    const auto id = actor_id->actor_unique_id;
    std::vector<NetworkIdentifierWithSubId> recipients;
    auto fallback = false;
    forEachPlayer([&](Player &player) {
        if (&player == except) {
            return true;
        }
        const auto *player_id = player.tryGetComponent<ActorUniqueIDComponent>();
        if (!player_id || !player_id->actor_unique_id.isValid()) {
            fallback = true;
            return false;
        }
        if (player_id->actor_unique_id != id && !static_cast<ServerPlayer &>(player).getNearbyActors().contains(id)) {
            return true;
        }
        if (const auto *user = player.tryGetComponent<UserEntityIdentifierComponent>()) {
            recipients.push_back({user->getNetworkId(), user->getSubClientId()});
        }
        return true;
    });
    if (fallback) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&Dimension::sendPacketForEntity, this, actor, packet, except);
        return;
    }
    getLevel().getPacketSender()->sendToClients(recipients, packet);
}

void Dimension::forEachPlayer(brstd::function_ref<bool(Player &)> callback) const
{
    // #blameMojang - each call locks every active user's weak ref and looks up three components, thousands of
    // times per tick. Fix: walk a snapshot of the level's active users, rebuilt when the list changes.
    const auto players = getActivePlayers(getLevel());
    const auto id = getDimensionId();
    for (auto &active : *players) {
        if (auto *player = resolve(active, false);
            player != nullptr && player->getDimensionId() == id && !callback(*player)) {
            break;
        }
    }
}

int Level::getActivePlayerCount() const
{
    const auto players = getActivePlayers(*this);
    return static_cast<int>(
        std::ranges::count_if(*players, [](auto &active) { return resolve(active, true) != nullptr; }));
}
