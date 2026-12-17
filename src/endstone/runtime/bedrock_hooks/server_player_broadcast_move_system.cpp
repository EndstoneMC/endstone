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

#include "bedrock/entity/systems/server_player_broadcast_move_system.h"

#include <cmath>
#include <cstdint>
#include <cstdlib>

#include "bedrock/entity/components/actor_head_rotation_component.h"
#include "bedrock/world/level/level.h"
#include "endstone/runtime/hook.h"

namespace {
constexpr std::uint64_t UPDATE_INTERVAL = 2;

struct ServerEntityComponent {
    std::uint64_t last_sent_tick;
    Vec3 position_base;
    std::int8_t last_sent_y_rot;
    std::int8_t last_sent_x_rot;
    std::int8_t last_sent_y_head_rot;
};

std::int8_t packDegrees(const float degrees)
{
    return static_cast<std::int8_t>(static_cast<int>(std::floor(degrees * 256.0F / 360.0F)));
}

bool sendChanges(Actor &actor)
{
    const auto tick_count = actor.getLevel().getCurrentServerTick().tick_id;
    auto &server_entity = actor.getEntity().getOrAddComponent<ServerEntityComponent>();
    if (tick_count - server_entity.last_sent_tick < UPDATE_INTERVAL) {
        return false;
    }

    const auto y_rot = packDegrees(actor.getRotation().y);
    const auto x_rot = packDegrees(actor.getRotation().x);
    const auto should_send_rotation =
        std::abs(y_rot - server_entity.last_sent_y_rot) >= 1 || std::abs(x_rot - server_entity.last_sent_x_rot) >= 1;
    const auto &current_position = actor.getPosition();
    const auto position_changed = (current_position - server_entity.position_base).lengthSquared() >= 7.6293945E-6F;
    const auto pos = position_changed || tick_count - server_entity.last_sent_tick >= 60;
    const auto y_head_rot = packDegrees(actor.getPersistentComponent<ActorHeadRotationComponent>()->y_head_rot);
    const auto should_send_head_rotation = std::abs(y_head_rot - server_entity.last_sent_y_head_rot) >= 1;
    if (!pos && !should_send_rotation && !should_send_head_rotation) {
        return false;
    }

    server_entity = {tick_count, current_position, y_rot, x_rot, y_head_rot};
    return true;
}
}  // namespace

#ifdef _WIN32
void ServerPlayerBroadcastMoveSystem::_broadcastMove(ActorOwnerComponent &owner)
{
    if (sendChanges(owner.getActor())) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&ServerPlayerBroadcastMoveSystem::_broadcastMove, owner);
    }
}
#elif __linux__
void ServerPlayerBroadcastMoveSystem::_broadcastMove(Actor &actor)
{
    if (sendChanges(actor)) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&ServerPlayerBroadcastMoveSystem::_broadcastMove, actor);
    }
}
#endif
