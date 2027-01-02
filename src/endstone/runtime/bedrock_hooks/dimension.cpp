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
#include <vector>

#include "bedrock/entity/components/actor_unique_id_component.h"
#include "bedrock/entity/components/dimension_type_component.h"
#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/level/level.h"
#include "endstone/core/level/chunk_build_order_policy.h"
#include "endstone/runtime/hook.h"

namespace {
struct ActivePlayer {
    WeakEntityRef user;
    std::optional<EntityContext> entity;
    Player *player = nullptr;
    const EntityContext::Storage<DimensionTypeComponent> *dimensions = nullptr;
    const EntityContext::Storage<ActorUniqueIDComponent> *ids = nullptr;
};
using ActivePlayers = std::vector<ActivePlayer>;
auto active_players = std::make_shared<ActivePlayers>();

std::shared_ptr<ActivePlayers> getActivePlayers(const Level &level)
{
    const auto &users = level.getActiveUsers();
    if (std::ranges::equal(users, *active_players, {}, {}, &ActivePlayer::user)) {
        return active_players;
    }
    // A walk whose callback changed the users may still be on the old list, so it keeps that one.
    active_players = std::make_shared<ActivePlayers>();
    for (const auto &user : users) {
        auto &active = active_players->emplace_back();
        active.user = user;
        if (auto entity = user.weak_entity.unwrap()) {
            active.entity.emplace(*entity);
            active.player = Player::tryGetFromEntity(*active.entity, true);
            active.dimensions = active.entity->getStorage<DimensionTypeComponent>();
            active.ids = active.entity->getStorage<ActorUniqueIDComponent>();
        }
    }
    return active_players;
}

bool isInDimension(const ActivePlayer &active, DimensionType id)
{
    const auto *dimension =
        active.entity ? active.entity->tryGetComponent<DimensionTypeComponent>(active.dimensions) : nullptr;
    return dimension != nullptr && dimension->type == id;
}

Player *resolve(ActivePlayer &active, bool include_removed)
{
    if (!active.player) {
        return Player::tryGetFromEntity(*active.entity, include_removed);
    }
    return active.player->isRemoved() && !include_removed ? nullptr : active.player;
}
}  // namespace

void Dimension::forEachPlayer(brstd::function_ref<bool(Player &)> callback) const
{
    // #blameMojang - each call locks every active user's weak ref and looks up three components, thousands of
    // times per tick. Fix: walk a snapshot of the level's active users, rebuilt when the list changes.
    const auto id = getDimensionId();
    const auto players = getActivePlayers(getLevel());
    for (auto &active : *players) {
        if (!isInDimension(active, id)) {
            continue;
        }
        if (auto *player = resolve(active, false); player != nullptr && !callback(*player)) {
            break;
        }
    }
}

#ifdef __linux__
Actor *Dimension::fetchEntity(ActorUniqueID actor_id, bool get_removed) const
{
    // #blameMojang - an id missing from the dimension's entity table, such as a pet's owner, locks every active
    // user's weak ref and looks up three components. Fix: look for the id in the same snapshot.
    if (actor_id_entity_id_map_.contains(actor_id)) {
        return ENDSTONE_HOOK_CALL_ORIGINAL(&Dimension::fetchEntity, this, actor_id, get_removed);
    }
    const auto players = getActivePlayers(getLevel());
    for (auto &active : *players) {
        const auto *id = active.entity ? active.entity->tryGetComponent<ActorUniqueIDComponent>(active.ids) : nullptr;
        if (id == nullptr || id->actor_unique_id != actor_id || actor_id == ActorUniqueID::INVALID_ID) {
            continue;
        }
        if (auto *player = resolve(active, get_removed); player != nullptr && isInDimension(active, getDimensionId())) {
            return player;
        }
    }
    return nullptr;
}
#endif

std::unique_ptr<ChunkBuildOrderPolicyBase> Dimension::_createChunkBuildOrderPolicy()
{
    return std::make_unique<endstone::core::EndstoneChunkBuildOrderPolicy>(*this);
}
