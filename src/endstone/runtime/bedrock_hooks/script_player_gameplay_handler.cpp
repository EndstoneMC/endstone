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

#include "bedrock/scripting/event_handlers/script_player_gameplay_handler.h"

#include <string_view>

#include "bedrock/entity/components/replay_state_component.h"
#include "bedrock/locale/i18n.h"
#include "bedrock/network/packet/death_info_packet.h"
#include "bedrock/network/packet/update_player_game_type_packet.h"
#include "bedrock/server/server_instance.h"
#include "bedrock/world/actor/actor.h"
#include "bedrock/world/actor/item/experience_orb.h"
#include "bedrock/world/actor/item/item_actor.h"
#include "endstone/color_format.h"
#include "endstone/core/actor/actor.h"
#include "endstone/core/block/block.h"
#include "endstone/core/block/block_face.h"
#include "endstone/core/damage/damage_source.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/game_mode.h"
#include "endstone/core/inventory/item_stack.h"
#include "endstone/core/json.h"
#include "endstone/core/message.h"
#include "endstone/core/player.h"
#include "endstone/core/server.h"
#include "endstone/event/actor/player_death_event.h"
#include "endstone/event/player/player_dimension_change_event.h"
#include "endstone/event/player/player_drop_item_event.h"
#include "endstone/event/player/player_emote_event.h"
#include "endstone/event/player/player_game_mode_change_event.h"
#include "endstone/event/player/player_interact_actor_event.h"
#include "endstone/event/player/player_interact_event.h"
#include "endstone/event/player/player_pickup_experience_event.h"
#include "endstone/event/player/player_quit_event.h"
#include "endstone/event/player/player_respawn_event.h"
#include "endstone/runtime/vtable_hook.h"

using endstone::core::EndstoneEventFactory;

namespace {
bool handleEvent(const PlayerDamageEvent &event)
{
    if (auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>(); player) {
        auto &server = endstone::core::EndstoneServer::getInstance();
        const auto endstone_player = player->getEndstoneActor<endstone::core::EndstonePlayer>();

        if (!player->isAlive()) {
            // Close any open form on player death
            endstone_player->closeForm();

            // Fire player death event
            auto death_cause_message = event.damage_source->getDeathMessage(player->getName(), player);
            endstone::Message death_message =
                endstone::Translatable(death_cause_message.first, death_cause_message.second);
            auto e = EndstoneEventFactory::call<endstone::PlayerDeathEvent>(
                endstone_player, std::make_shared<endstone::core::EndstoneDamageSource>(*event.damage_source),
                death_message);
            death_message = e->getDeathMessage().value_or("");

            // Send death info
            // TODO(refactor): use ActorDamageSource::setDeathMessageOverride
            const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::DeathInfo);
            auto &pk = static_cast<DeathInfoPacket &>(*packet);
            auto death_message_tr = endstone::core::EndstoneMessage::toTranslatable(death_message);
            pk.payload.death_cause_message = {{death_message_tr.getText(), death_message_tr.getParameters()}};
            player->sendNetworkPacket(pk);

            // Broadcast death messages
            if (player->getLevel().getGameRules().getBool(GameRuleId(GameRules::SHOW_DEATH_MESSAGES), false) &&
                (!std::holds_alternative<std::string>(death_message) ||
                 !std::get<std::string>(death_message).empty())) {
                server.broadcastMessage(death_message);
            }
        }
    }
    return true;
}

bool handleEvent(const PlayerDisconnectEvent &event)
{
    if (auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>(); player) {
        const auto &server = endstone::core::EndstoneServer::getInstance();
        const auto endstone_player = player->getEndstoneActor<endstone::core::EndstonePlayer>();
        if (endstone_player->isOnline()) {
            endstone_player->closeForm();
            endstone::Message quit_message = endstone::Translatable{
                endstone::ColorFormat::Yellow + "%multiplayer.player.left", {endstone_player->getName()}};
            auto e = EndstoneEventFactory::call<endstone::PlayerQuitEvent>(endstone_player, quit_message);

            quit_message = e->getQuitMessage().value_or("");
            if (server.isServerTextEnabled(ServerTextEvent::PlayerConnection) &&
                (!std::holds_alternative<std::string>(quit_message) || !std::get<std::string>(quit_message).empty())) {
                server.broadcastMessage(quit_message);
            }
        }
        endstone_player->disconnect();
    }
    return true;
}

bool handleEvent(const PlayerOpenedContainerEvent &event)
{
    if (const auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>()) {
        player->getEndstoneActor<endstone::core::EndstonePlayer>()->onContainerOpened(event);
    }
    return true;
}

bool handleEvent(const PlayerClosedContainerEvent &event)
{
    if (const auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>()) {
        player->getEndstoneActor<endstone::core::EndstonePlayer>()->onContainerClosed();
    }
    return true;
}

bool handleEvent(const PlayerFormResponseEvent &event)
{
    if (auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>(); player) {
        player->getEndstoneActor<endstone::core::EndstonePlayer>()->onFormResponse(event.form_id, event.form_response);
    }
    return true;
}

bool handleEvent(const PlayerFormCloseEvent &event)
{
    if (auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>(); player) {
        player->getEndstoneActor<endstone::core::EndstonePlayer>()->onFormClose(event.form_id, event.form_close_reason);
    }
    return true;
}

bool handleEvent(const ::PlayerRespawnEvent &event)
{
    if (const auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>(); player) {
        EndstoneEventFactory::call<endstone::PlayerRespawnEvent>(
            player->getEndstoneActor<endstone::core::EndstonePlayer>(),
            endstone::PlayerRespawnEvent::RespawnReason::Death);
    }
    return true;
}

bool handleEvent(const PlayerDimensionChangeAfterEvent &event)
{
    if (const auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>(); player) {
        const auto &server = endstone::core::EndstoneServer::getInstance();
        EndstoneEventFactory::call<endstone::PlayerDimensionChangeEvent>(
            player->getEndstoneActor<endstone::core::EndstonePlayer>(),
            server.getEndstoneLevel()->getDimension(event.from_dimension.value).value(),
            server.getEndstoneLevel()->getDimension(event.to_dimension.value).value());
    }
    return true;
}

bool handleEvent(const PlayerGetExperienceOrbEvent &event)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    if (!server.getEndstonePluginManager().isEventRegistered<endstone::PlayerPickupExperienceEvent>()) {
        return true;
    }

    if (auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>(); player) {
        auto &state = player->getEntity().getComponent<endstone::core::EndstoneServerPlayerComponent>();
        auto *orb = state.touching_experience_orb;
        if (orb == nullptr) {
            return true;
        }
        auto e = EndstoneEventFactory::call<endstone::PlayerPickupExperienceEvent>(
            player->getEndstoneActor<endstone::core::EndstonePlayer>(), orb->getEndstoneActor());
        orb->getEntity().getComponent<endstone::core::EndstoneActorComponent>().pickup_event = e;
        if (e->isCancelled()) {
            return false;
        }
    }
    return true;
}

bool handleEvent(const PlayerInteractWithBlockBeforeEvent &event)
{
    if (const auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>(); player) {
        auto &block_source = player->getDimension().getBlockSourceFromMainChunkSource();
        const auto block = endstone::core::EndstoneBlock::at(block_source, BlockPos(event.block_location));
        std::optional<endstone::ItemStack> item_stack;
        if (!event.item.isNull()) {
            item_stack = endstone::core::EndstoneItemStack::fromMinecraft(event.item);
        }
        const auto endstone_player = player->getEndstoneActor<endstone::core::EndstonePlayer>();
        auto e = EndstoneEventFactory::call<endstone::PlayerInteractEvent>(
            endstone_player, endstone::PlayerInteractEvent::Action::RightClickBlock, std::move(item_stack), block,
            endstone::core::EndstoneBlockFace::fromMinecraft(event.block_face),
            endstone::Vector{
                event.face_location.x - event.block_location.x,
                event.face_location.y - event.block_location.y,
                event.face_location.z - event.block_location.z,
            });
        if (e->isCancelled()) {
            return false;
        }
        // Sneaking with an item targets the block face for item use instead.
        if (event.item.isNull() || !player->isSneaking()) {
            return endstone_player->canOpenContainer(block);
        }
    }
    return true;
}

bool handleEvent(const PlayerInteractWithEntityBeforeEvent &event)
{
    const auto *player = WeakEntityRef(event.player).tryUnwrap<::Player>();
    const auto *target = WeakEntityRef(event.target_entity).tryUnwrap<::Actor>();

    if (player && target) {
        auto e = EndstoneEventFactory::call<endstone::PlayerInteractActorEvent>(
            player->getEndstoneActor<endstone::core::EndstonePlayer>(), target->getEndstoneActor());
        if (e->isCancelled()) {
            return false;
        }
    }
    return true;
}

bool handleEvent(::PlayerGameModeChangeEvent &event)
{
    if (auto *player = event.player.tryUnwrap<::Player>(); player) {
        const auto &server = endstone::core::EndstoneServer::getInstance();
        auto e = EndstoneEventFactory::call<endstone::PlayerGameModeChangeEvent>(
            player->getEndstoneActor<endstone::core::EndstonePlayer>(),
            endstone::core::EndstoneGameMode::fromMinecraft(event.to_game_mode));
        if (e->isCancelled()) {
            const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::UpdatePlayerGameType);
            const auto pk = std::static_pointer_cast<UpdatePlayerGameTypePacket>(packet);
            pk->payload.player_game_type = event.from_game_mode;
            pk->payload.target_player = player->getOrCreateUniqueID();
            pk->payload.tick = 0;
            if (const auto *component = player->tryGetComponent<ReplayStateComponent>(); component) {
                pk->payload.tick = component->getCurrentTick();
            }
            server.getServer().getPacketSender().sendBroadcast(*pk);
            return false;
        }
    }
    return true;
}
}  // namespace

HandlerResult ScriptPlayerGameplayHandler::handleEvent1(const PlayerGameplayEvent<void> &event)
{
    auto visitor = [&](auto &&arg) -> HandlerResult {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Details::ValueOrRef<const PlayerDamageEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const PlayerDisconnectEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const PlayerOpenedContainerEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const PlayerClosedContainerEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const PlayerFormResponseEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const PlayerFormCloseEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const ::PlayerRespawnEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const PlayerDimensionChangeAfterEvent>>) {
            if (!handleEvent(arg.value())) {
                return HandlerResult::BypassListeners;
            }
        }
        return ENDSTONE_VHOOK_CALL_ORIGINAL(&ScriptPlayerGameplayHandler::handleEvent1, this, event);
    };
    return event.visit(visitor);
}

GameplayHandlerResult<CoordinatorResult> ScriptPlayerGameplayHandler::handleEvent2(
    const PlayerGameplayEvent<CoordinatorResult> &event)
{
    auto visitor = [&](auto &&arg) -> GameplayHandlerResult<CoordinatorResult> {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Details::ValueOrRef<const PlayerInteractWithBlockBeforeEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const PlayerInteractWithEntityBeforeEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const PlayerGetExperienceOrbEvent>>) {
            if (!handleEvent(arg.value())) {
                return {HandlerResult::BypassListeners, CoordinatorResult::Cancel};
            }
        }
        return ENDSTONE_VHOOK_CALL_ORIGINAL(&ScriptPlayerGameplayHandler::handleEvent2, this, event);
    };
    return event.visit(visitor);
}

GameplayHandlerResult<CoordinatorResult> ScriptPlayerGameplayHandler::handleEvent3(
    MutablePlayerGameplayEvent<CoordinatorResult> &event)
{
    auto visitor = [&](auto &&arg) -> GameplayHandlerResult<CoordinatorResult> {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Details::ValueOrRef<::PlayerGameModeChangeEvent>>) {
            if (!handleEvent(arg.value())) {
                return {HandlerResult::BypassListeners, CoordinatorResult::Cancel};
            }
        }
        return ENDSTONE_VHOOK_CALL_ORIGINAL(&ScriptPlayerGameplayHandler::handleEvent3, this, event);
    };
    return event.visit(visitor);
}
