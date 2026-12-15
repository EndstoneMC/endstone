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
#include "bedrock/world/level/level.h"
#include "bedrock/world/level/player_list_manager.h"
#include "bedrock/world/level/player_location_sender.h"
#include "endstone/core/level/level.h"
#include "endstone/core/server.h"
#include "endstone/runtime/hook.h"

namespace {
endstone::core::ServerWaypointManager *getWaypointManager()
{
    auto *level =
        static_cast<endstone::core::EndstoneLevel *>(endstone::core::EndstoneServer::getInstance().getLevel());
    return level ? &level->getWaypointManager() : nullptr;
}
}  // namespace

void VanillaWaypointManager::update(Player &self, ServerLocatorBar &server_locator_bar, bool is_locator_bar_enabled)
{
    if (auto *manager = getWaypointManager()) {
        manager->tick(self, is_locator_bar_enabled);
    }
}

void PlayerLocationSender::_forEachClientPlayerPair(
    const std::vector<WeakEntityRef> &gameplay_users,
    std::function<void(const UserEntityIdentifierComponent &, const Player &, const Player &)> action)
{
    auto *manager = getWaypointManager();
    const Player *any_player = nullptr;
    for (const auto &user : gameplay_users) {
        if ((any_player = user.tryUnwrap<Player>())) {
            break;
        }
    }
    const auto *rule =
        any_player ? any_player->getLevel().getGameRules().getRule(GameRuleId(GameRules::PLAYER_WAYPOINTS)) : nullptr;
    const auto *value = rule ? std::get_if<int>(&rule->getValue()) : nullptr;
    if (!manager || !value || *value != 1) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&PlayerLocationSender::_forEachClientPlayerPair, this, gameplay_users,
                                    std::move(action));
        if (manager) {
            manager->stopPlayerLocations();
        }
        return;
    }
    manager->startPlayerLocations(*any_player->getLevel().getPlayerListManager()->player_location_sender_.access());
}
