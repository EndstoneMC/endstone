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

#include "bedrock/scripting/event_handlers/script_actor_gameplay_handler.h"

#include <algorithm>

#include "bedrock/entity/components/shareable_component.h"
#include "bedrock/world/actor/actor.h"
#include "bedrock/world/actor/mob.h"
#include "endstone/actor/mob.h"
#include "endstone/core/actor/actor.h"
#include "endstone/core/actor/item.h"
#include "endstone/core/block/block.h"
#include "endstone/core/damage/damage_source.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/inventory/player_inventory.h"
#include "endstone/core/server.h"
#include "endstone/event/actor/actor_change_block_event.h"
#include "endstone/event/actor/actor_damage_event.h"
#include "endstone/event/actor/actor_death_event.h"
#include "endstone/event/actor/actor_dismount_event.h"
#include "endstone/event/actor/actor_pickup_item_event.h"
#include "endstone/event/actor/actor_remove_event.h"
#include "endstone/event/actor/actor_spawn_event.h"
#include "endstone/runtime/vtable_hook.h"

using endstone::core::EndstoneEventFactory;

namespace {
bool handleEvent(const ActorDiedEvent &event)
{
    if (const auto *mob = event.entity.tryUnwrap<::Mob>(); mob) {
        EndstoneEventFactory::call<endstone::ActorDeathEvent>(
            mob->getEndstoneActor<endstone::Mob>(),
            std::make_shared<endstone::core::EndstoneDamageSource>(*event.source));
    }
    return true;
}

bool handleEvent(const ActorRemovedEvent &event)
{
    if (auto *actor = WeakEntityRef(event.entity).tryUnwrap<::Actor>(); actor) {
        if (actor->isPlayer()) {
            // Don't call for player
            return true;
        }

        const auto endstone_actor = actor->getEndstoneActor();
        if (const auto &state = actor->getEntity().getComponent<endstone::core::EndstoneActorComponent>();
            state.spawn_event && state.spawn_event->isCancelled()) {
            // Don't call if the entity is removed before it is even spawned (when the spawn event is cancelled)
            return true;
        }

        EndstoneEventFactory::call<endstone::ActorRemoveEvent>(endstone_actor);
    }
    return true;
}

bool handleEvent(::ActorBeforeHurtEvent &event)
{
    const auto &source = event.source;
    auto e = EndstoneEventFactory::call<endstone::ActorDamageEvent>(
        event.entity.getEndstoneActor<endstone::Mob>(), std::make_shared<endstone::core::EndstoneDamageSource>(source),
        event.damage);
    if (e->isCancelled()) {
        return false;
    }
    if (e->getDamage() != event.damage) {
        event.damage = e->getDamage();
        event.was_modified = true;
    }
    return true;
}

bool handleEvent(const ActorStopRidingEvent &event)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    if (!server.getEndstonePluginManager().isEventRegistered<endstone::ActorDismountEvent>()) {
        return true;
    }

    auto *passenger = WeakEntityRef(event.passenger).tryUnwrap<::Actor>();
    auto *vehicle = WeakEntityRef(event.vehicle).tryUnwrap<::Actor>();
    if (!passenger || !vehicle) {
        return true;
    }

    const bool cancellable = !event.actor_is_being_destroyed && !event.switching_vehicles;
    auto e = EndstoneEventFactory::call<endstone::ActorDismountEvent>(passenger->getEndstoneActor(),
                                                                      vehicle->getEndstoneActor(), cancellable);
    return !e->isCancelled();
}

bool handleEvent(const ActorGriefingBlockEvent &event)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    if (!server.getEndstonePluginManager().isEventRegistered<endstone::ActorChangeBlockEvent>()) {
        return true;
    }

    auto *actor = WeakEntityRef(event.actor_context).tryUnwrap<::Actor>();
    if (!actor || !event.block_source_handle || !*event.block_source_handle) {
        return true;
    }

    auto e = EndstoneEventFactory::call<endstone::ActorChangeBlockEvent>(
        actor->getEndstoneActor(), endstone::core::EndstoneBlock::at(**event.block_source_handle, event.pos));
    return !e->isCancelled();
}

bool handleEvent(::ActorBeforeAcquireItemEvent &event)
{
    if ((event.acquire_method != ItemAcquisitionMethod::PickedUp &&
         event.acquire_method != ItemAcquisitionMethod::Fishing) ||
        !::ItemActor::tryGetFromEntity(event.item.getEntity())) {
        return true;
    }
    if (!endstone::core::EndstoneServer::getInstance()
             .getEndstonePluginManager()
             .isEventRegistered<endstone::ActorPickupItemEvent>()) {
        return true;
    }
    const auto *mob = ::Mob::tryGetFromEntity(event.actor.getEntity());
    if (!mob) {
        return true;
    }

    const auto item = event.item.getEndstoneActor<endstone::core::EndstoneItem>();
    const auto &stack = item->getHandle().getItemStack();
    const int count = stack.getCount();
    int taken = event.amount_acquired;
    if (auto *player = ::Player::tryGetFromEntity(event.actor.getEntity())) {
        taken = player->isCreative() ? count : endstone::core::EndstonePlayerInventory(*player).canHold(stack);
        if (taken <= 0) {
            return true;
        }
    }
    else if (const auto *shareable = event.actor.tryGetComponent<ShareableComponent>()) {
        taken = shareable->getCountToPickUp(event.actor, stack);
    }
    taken = std::clamp(taken, 0, count);
    const auto e = EndstoneEventFactory::call<endstone::ActorPickupItemEvent>(mob->getEndstoneActor<endstone::Mob>(),
                                                                              item, count - taken);
    return !e->isCancelled();
}
}  // namespace

HandlerResult ScriptActorGameplayHandler::handleEvent1(const ActorGameplayEvent<void> &event)
{
    auto visitor = [&](auto &&arg) -> HandlerResult {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Details::ValueOrRef<const ActorDiedEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const ActorRemovedEvent>>) {
            if (!handleEvent(arg.value())) {
                return HandlerResult::BypassListeners;
            }
        }
        return ENDSTONE_VHOOK_CALL_ORIGINAL(&ScriptActorGameplayHandler::handleEvent1, this, event);
    };
    return event.visit(visitor);
}

GameplayHandlerResult<CoordinatorResult> ScriptActorGameplayHandler::handleEvent3(
    const ActorGameplayEvent<CoordinatorResult> &event)
{
    auto visitor = [&](auto &&arg) -> GameplayHandlerResult<CoordinatorResult> {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Details::ValueOrRef<const ActorStopRidingEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<const ActorGriefingBlockEvent>>) {
            if (!handleEvent(arg.value())) {
                return {HandlerResult::BypassListeners, CoordinatorResult::Cancel};
            }
        }
        return ENDSTONE_VHOOK_CALL_ORIGINAL(&ScriptActorGameplayHandler::handleEvent3, this, event);
    };
    return event.visit(visitor);
}

GameplayHandlerResult<CoordinatorResult> ScriptActorGameplayHandler::handleEvent4(
    MutableActorGameplayEvent<CoordinatorResult> &event)
{
    auto visitor = [&](auto &&arg) -> GameplayHandlerResult<CoordinatorResult> {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Details::ValueOrRef<::ActorBeforeHurtEvent>> ||
                      std::is_same_v<T, Details::ValueOrRef<::ActorBeforeAcquireItemEvent>>) {
            if (!handleEvent(arg.value())) {
                return {HandlerResult::BypassListeners, CoordinatorResult::Cancel};
            }
        }
        return ENDSTONE_VHOOK_CALL_ORIGINAL(&ScriptActorGameplayHandler::handleEvent4, this, event);
    };
    return event.visit(visitor);
}
