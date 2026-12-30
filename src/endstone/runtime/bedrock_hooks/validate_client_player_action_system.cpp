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

#include <bitset>
#include <cstdint>
#include <type_traits>
#include <utility>

#include "bedrock/entity/components/actor_unique_id_component.h"
#include "bedrock/entity/components/passenger_component.h"
#include "bedrock/entity/components/permission_fly_flag_component.h"
#include "bedrock/entity/components/player_action_component.h"
#include "bedrock/entity/components/player_input_request_component.h"
#include "bedrock/entity/components/server_player_current_movement_component.h"
#include "bedrock/entity/components/vanilla_client_gameplay_component.h"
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
#include "endstone/event/cancellable.h"
#include "endstone/event/player/player_toggle_crawl_event.h"
#include "endstone/event/player/player_toggle_flight_event.h"
#include "endstone/event/player/player_toggle_sneak_event.h"
#include "endstone/event/player/player_toggle_sprint_event.h"
#include "endstone/runtime/hook.h"

using endstone::ActorToggleGlideEvent;
using endstone::ActorToggleSwimEvent;
using endstone::ICancellable;
using endstone::PlayerToggleCrawlEvent;
using endstone::PlayerToggleFlightEvent;
using endstone::PlayerToggleSneakEvent;
using endstone::PlayerToggleSprintEvent;
using endstone::core::EndstoneEventFactory;
using endstone::core::EndstonePlayer;
using endstone::core::EndstoneServer;
using endstone::core::EndstoneServerPlayerComponent;

namespace {
using PlayerActions = std::bitset<std::to_underlying(PlayerActionType::Count)>;

template <typename EventType>
void callToggleEvent(PlayerActions &actions, PlayerActions &cancelled, PlayerActionType start, PlayerActionType stop,
                     bool active, const endstone::NotNull<EndstonePlayer> &player)
{
    if (actions[std::to_underlying(start)] && !active) {
        const auto event = EndstoneEventFactory::call<EventType>(player, true);
        if constexpr (std::is_base_of_v<ICancellable, EventType>) {
            if (event->isCancelled()) {
                actions.reset(std::to_underlying(start));
                cancelled.set(std::to_underlying(start));
                return;
            }
        }
        active = true;
    }
    if (actions[std::to_underlying(stop)] && active) {
        const auto event = EndstoneEventFactory::call<EventType>(player, false);
        if constexpr (std::is_base_of_v<ICancellable, EventType>) {
            if (event->isCancelled()) {
                actions.reset(std::to_underlying(stop));
                cancelled.set(std::to_underlying(stop));
            }
        }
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

    auto &actions = const_cast<PlayerActionComponent &>(server_player_action).player_actions;
    if (actions.any() && actor_unique_id &&
        (sprint_registered || sneak_registered || swim_registered || glide_registered || crawl_registered ||
         flight_registered)) {
        const auto &level = server.getEndstoneLevel()->getHandle();
        if (auto *player = level.getPlayer((*actor_unique_id).actor_unique_id); player != nullptr) {
            const auto endstone_player = player->getEndstoneActor<EndstonePlayer>();
            auto &input_request = player->getEntity().getComponent<PlayerInputRequestComponent>();
            auto &state = player->getEntity().getComponent<EndstoneServerPlayerComponent>();
            if (!player->isSneaking()) {
                state.forced_sneak = false;
            }
            const bool force_no_sneak_and_crawl =
                player->isSpectator() || player->getStatusFlag(ActorFlags::DAMAGENEARBYMOBS) ||
                player->getEntity().hasComponent<PassengerComponent>() || input_request.has_glide_intent;
            if (actions[std::to_underlying(PlayerActionType::StartSneaking)] && !force_no_sneak_and_crawl &&
                !input_request.unblocked_to_stand && input_request.unblocked_to_sneak) {
                state.forced_sneak = true;
            }
            auto &held = state.cancelled_held_toggles;
            const std::uint64_t tick = server_player_current_movement.current_update.payload.client_tick;
            if (tick != state.cancelled_held_toggles_tick + 1) {
                held.reset();
            }
            state.cancelled_held_toggles_tick = tick;
            held &= actions;
            if (state.forced_sneak) {
                held.reset(std::to_underlying(PlayerActionType::StartSneaking));
                held.reset(std::to_underlying(PlayerActionType::StopSneaking));
            }
            actions &= ~held;

            PlayerActions cancelled;
            if (sprint_registered) {
                callToggleEvent<PlayerToggleSprintEvent>(actions, held, PlayerActionType::StartSprinting,
                                                         PlayerActionType::StopSprinting, player->isSprinting(),
                                                         endstone_player);
            }
            if (held[std::to_underlying(PlayerActionType::StartSprinting)] &&
                (force_no_sneak_and_crawl || input_request.unblocked_to_stand || input_request.unblocked_to_sneak)) {
                actions.reset(std::to_underlying(PlayerActionType::StartSwimming));
            }
            if (sneak_registered && !state.forced_sneak) {
                callToggleEvent<PlayerToggleSneakEvent>(actions, held, PlayerActionType::StartSneaking,
                                                        PlayerActionType::StopSneaking, player->isSneaking(),
                                                        endstone_player);
            }
            if (swim_registered) {
                callToggleEvent<ActorToggleSwimEvent>(actions, cancelled, PlayerActionType::StartSwimming,
                                                      PlayerActionType::StopSwimming, player->isSwimming(),
                                                      endstone_player);
            }
            if (glide_registered) {
                callToggleEvent<ActorToggleGlideEvent>(actions, cancelled, PlayerActionType::StartGliding,
                                                       PlayerActionType::StopGliding, player->isGliding(),
                                                       endstone_player);
            }
            if (crawl_registered) {
                callToggleEvent<PlayerToggleCrawlEvent>(actions, cancelled, PlayerActionType::StartCrawling,
                                                        PlayerActionType::StopCrawling, player->isCrawling(),
                                                        endstone_player);
            }
            if (flight_registered &&
                (player->isFlying() || player->getEntity().hasComponent<PermissionFlyFlagComponent>())) {
                callToggleEvent<PlayerToggleFlightEvent>(actions, cancelled, PlayerActionType::StartFlying,
                                                         PlayerActionType::StopFlying, player->isFlying(),
                                                         endstone_player);
            }
            if (cancelled[std::to_underlying(PlayerActionType::StartFlying)] ||
                cancelled[std::to_underlying(PlayerActionType::StopFlying)]) {
                input_request.has_fly_intent = !input_request.has_fly_intent;
                player->getEntity().getComponent<VanillaClientGameplayComponent>().jump_trigger_time = 0;
            }
        }
    }

    ENDSTONE_HOOK_CALL_ORIGINAL(&ValidateClientPlayerActionSystem::comparePlayerActionComponent, entity,
                                server_player_action, server_player_current_movement, actor_data_dirty_flags,
                                attributes, actor_unique_id, abilities, send_packets);
}
