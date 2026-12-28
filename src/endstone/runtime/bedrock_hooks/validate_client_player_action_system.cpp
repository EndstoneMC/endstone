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

#include "bedrock/entity/systems/validate_client_player_action_system.h"

#include <utility>

#include "bedrock/entity/components/actor_unique_id_component.h"
#include "bedrock/entity/components/permission_fly_flag_component.h"
#include "bedrock/entity/components/player_action_component.h"
#include "bedrock/entity/view.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/level/level.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/level/level.h"
#include "endstone/core/player.h"
#include "endstone/core/plugin/plugin_manager.h"
#include "endstone/core/server.h"
#include "endstone/event/actor/actor_toggle_glide_event.h"
#include "endstone/event/actor/actor_toggle_swim_event.h"
#include "endstone/event/player/player_toggle_crawl_event.h"
#include "endstone/event/player/player_toggle_flight_event.h"
#include "endstone/event/player/player_toggle_sneak_event.h"
#include "endstone/event/player/player_toggle_sprint_event.h"
#include "endstone/runtime/hook.h"

using endstone::ActorToggleGlideEvent;
using endstone::ActorToggleSwimEvent;
using endstone::PlayerToggleCrawlEvent;
using endstone::PlayerToggleFlightEvent;
using endstone::PlayerToggleSneakEvent;
using endstone::PlayerToggleSprintEvent;
using endstone::core::EndstoneEventFactory;
using endstone::core::EndstonePlayer;
using endstone::core::EndstoneServer;

namespace {
template <typename EventType>
void callToggleEvent(bool start, bool stop, bool active, const endstone::NotNull<EndstonePlayer> &player)
{
    if (start && !active) {
        EndstoneEventFactory::call<EventType>(player, true);
        active = true;
    }
    if (stop && active) {
        EndstoneEventFactory::call<EventType>(player, false);
    }
}
}  // namespace

void ValidateClientPlayerActionSystem::comparePlayerActionComponent(
    const StrictEntityContext &entity, const PlayerActionComponent &server_player_action,
    const ServerPlayerCurrentMovementComponent &server_player_current_movement,
    ActorDataDirtyFlagsComponent &actor_data_dirty_flags, AttributesComponent &attributes,
    const Optional<const ActorUniqueIDComponent> &actor_unique_id, const Optional<const AbilitiesComponent> &abilities,
    const EntityModifier<SendPacketsComponent> &send_packets)
{
    const auto &server = EndstoneServer::getInstance();
    const auto &plugin_manager = server.getEndstonePluginManager();
    const bool sprint_registered = plugin_manager.isEventRegistered<PlayerToggleSprintEvent>();
    const bool sneak_registered = plugin_manager.isEventRegistered<PlayerToggleSneakEvent>();
    const bool swim_registered = plugin_manager.isEventRegistered<ActorToggleSwimEvent>();
    const bool glide_registered = plugin_manager.isEventRegistered<ActorToggleGlideEvent>();
    const bool crawl_registered = plugin_manager.isEventRegistered<PlayerToggleCrawlEvent>();
    const bool flight_registered = plugin_manager.isEventRegistered<PlayerToggleFlightEvent>();

    const auto &actions = server_player_action.player_actions;
    if (actions.any() && actor_unique_id &&
        (sprint_registered || sneak_registered || swim_registered || glide_registered || crawl_registered ||
         flight_registered)) {
        const auto &level = server.getEndstoneLevel()->getHandle();
        if (const auto *player = level.getPlayer((*actor_unique_id).actor_unique_id); player != nullptr) {
            const auto endstone_player = player->getEndstoneActor<EndstonePlayer>();
            if (sprint_registered) {
                callToggleEvent<PlayerToggleSprintEvent>(actions[std::to_underlying(PlayerActionType::StartSprinting)],
                                                         actions[std::to_underlying(PlayerActionType::StopSprinting)],
                                                         player->isSprinting(), endstone_player);
            }
            if (sneak_registered) {
                callToggleEvent<PlayerToggleSneakEvent>(actions[std::to_underlying(PlayerActionType::StartSneaking)],
                                                        actions[std::to_underlying(PlayerActionType::StopSneaking)],
                                                        player->isSneaking(), endstone_player);
            }
            if (swim_registered) {
                callToggleEvent<ActorToggleSwimEvent>(actions[std::to_underlying(PlayerActionType::StartSwimming)],
                                                      actions[std::to_underlying(PlayerActionType::StopSwimming)],
                                                      player->isSwimming(), endstone_player);
            }
            if (glide_registered) {
                callToggleEvent<ActorToggleGlideEvent>(actions[std::to_underlying(PlayerActionType::StartGliding)],
                                                       actions[std::to_underlying(PlayerActionType::StopGliding)],
                                                       player->isGliding(), endstone_player);
            }
            if (crawl_registered) {
                callToggleEvent<PlayerToggleCrawlEvent>(actions[std::to_underlying(PlayerActionType::StartCrawling)],
                                                        actions[std::to_underlying(PlayerActionType::StopCrawling)],
                                                        player->isCrawling(), endstone_player);
            }
            if (flight_registered) {
                callToggleEvent<PlayerToggleFlightEvent>(
                    actions[std::to_underlying(PlayerActionType::StartFlying)] &&
                        player->getEntity().hasComponent<PermissionFlyFlagComponent>(),
                    actions[std::to_underlying(PlayerActionType::StopFlying)], player->isFlying(), endstone_player);
            }
        }
    }

    ENDSTONE_HOOK_CALL_ORIGINAL(&ValidateClientPlayerActionSystem::comparePlayerActionComponent, entity,
                                server_player_action, server_player_current_movement, actor_data_dirty_flags,
                                attributes, actor_unique_id, abilities, send_packets);
}
