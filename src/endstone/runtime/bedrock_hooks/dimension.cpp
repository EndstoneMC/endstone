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

#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/level/level.h"
#include "endstone/core/level/chunk_build_order_policy.h"
#include "endstone/core/level/poi_update_queue.h"
#include "endstone/core/server.h"
#include "endstone/runtime/hook.h"

namespace {
struct ActivePlayer {
    WeakEntityRef user;
    std::optional<EntityContext> entity;
    Player *player = nullptr;
};
std::vector<ActivePlayer> active_players;

std::vector<ActivePlayer> &getActivePlayers(const Level &level)
{
    const auto &users = level.getActiveUsers();
    if (std::ranges::equal(users, active_players, {}, {}, &ActivePlayer::user)) {
        return active_players;
    }
    active_players.clear();
    for (const auto &user : users) {
        auto &active = active_players.emplace_back();
        active.user = user;
        if (auto entity = user.weak_entity.unwrap()) {
            active.entity.emplace(*entity);
            active.player = Player::tryGetFromEntity(*active.entity, true);
        }
    }
    return active_players;
}

Player *resolve(ActivePlayer &active)
{
    if (!active.entity || !active.entity->isValid()) {
        return nullptr;
    }
    if (!active.player) {
        return Player::tryGetFromEntity(*active.entity, false);
    }
    return active.player->isRemoved() ? nullptr : active.player;
}
}  // namespace

void Dimension::forEachPlayer(brstd::function_ref<bool(Player &)> callback) const
{
    // #blameMojang - each call locks every active user's weak ref and looks up three components, thousands of
    // times per tick. Fix: walk a snapshot of the level's active users, rebuilt when the list changes.
    const auto id = getDimensionId();
    for (auto &active : getActivePlayers(getLevel())) {
        if (auto *player = resolve(active); player != nullptr && player->getDimensionId() == id && !callback(*player)) {
            break;
        }
    }
}

#ifdef __linux__
void Dimension::updatePoiBlockStateChange(BlockPos pos, const Block &old_block, const Block &new_block) const
{
    // #blameMojang - chunk generation threads change the points of interest while the server thread reads, saves and
    // clears them, without a lock. Fix: leave their changes to the server thread.
    if (endstone::core::EndstoneServer::getInstance().isPrimaryThread()) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&Dimension::updatePoiBlockStateChange, this, pos, old_block, new_block);
        return;
    }
    if (!poi_manager_) {
        return;
    }
    const auto &registry = poi_manager_->getBlockRegistry();
    if (registry.contains(old_block) || registry.contains(new_block)) {
        endstone::core::PoiUpdateQueue::add(*this, pos, old_block, new_block);
    }
}
#endif

std::unique_ptr<ChunkBuildOrderPolicyBase> Dimension::_createChunkBuildOrderPolicy()
{
    return std::make_unique<endstone::core::EndstoneChunkBuildOrderPolicy>(*this);
}
