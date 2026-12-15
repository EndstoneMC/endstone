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

#include <variant>

#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/level/player_list_manager.h"
#include "bedrock/world/level/player_location_sender.h"
#include "endstone/core/level/level.h"
#include "endstone/core/server.h"
#include "endstone/runtime/hook.h"

void VanillaWaypointManager::update(Player &self, ServerLocatorBar &server_locator_bar, bool is_locator_bar_enabled)
{
    if (auto *level = endstone::core::EndstoneServer::getInstance().getEndstoneLevel()) {
        level->getWaypointManager().tick(self, is_locator_bar_enabled);
    }
}

void PlayerLocationSender::_forEachClientPlayerPair(
    const std::vector<WeakEntityRef> &gameplay_users,
    std::function<void(const UserEntityIdentifierComponent &, const Player &, const Player &)> action)
{
    auto *level = endstone::core::EndstoneServer::getInstance().getEndstoneLevel();
    const Player *any_player = nullptr;
    for (const auto &user : gameplay_users) {
        if ((any_player = user.tryUnwrap<Player>())) {
            break;
        }
    }
    const auto *rule =
        any_player ? any_player->getLevel().getGameRules().getRule(GameRuleId(GameRules::PLAYER_WAYPOINTS)) : nullptr;
    const auto *value = rule ? std::get_if<int>(&rule->getValue()) : nullptr;
    if (!level || !value || *value != 1) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&PlayerLocationSender::_forEachClientPlayerPair, this, gameplay_users,
                                    std::move(action));
        if (level) {
            level->getWaypointManager().stopPlayerLocations();
        }
        return;
    }
#ifdef _WIN32
    const auto *callable = reinterpret_cast<void *const *>(&action)[7];
#else
    const auto *callable = reinterpret_cast<void *const *>(&action)[4];
#endif
    const auto *action_vtable = *static_cast<void *const *>(callable);
    static const auto *check_pairs_action = action_vtable;
    if (action_vtable != check_pairs_action) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&PlayerLocationSender::_forEachClientPlayerPair, this, gameplay_users,
                                    std::move(action));
        return;
    }
    auto *sender = any_player->getLevel().getPlayerListManager()->player_location_sender_.access();
    level->getWaypointManager().startPlayerLocations(*sender, *sender->packet_sender_.access(),
                                                     sender->simulation_distance_);
}
