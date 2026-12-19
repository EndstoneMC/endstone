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

#include "bedrock/entity/components/interact_component.h"

#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/world/actor/actor.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/item/item_stack.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/inventory/item_stack.h"
#include "endstone/core/player.h"
#include "endstone/core/server.h"
#include "endstone/event/player/player_shear_actor_event.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneEventFactory;

Interaction InteractComponent::_runInteraction(Actor &owner, const InteractionDescription &desc, Player &player,
                                               HandSlot hand)
{
    auto result = ENDSTONE_HOOK_CALL_ORIGINAL(&InteractComponent::_runInteraction, this, owner, desc, player, hand);
    if (!result.isSuccessful()) {
        return result;
    }

    const auto interact_text = result.getInteractText();
    if (interact_text != "action.interact.shear" && interact_text != "action.interact.mooshear" &&
        interact_text != "action.interact.take_sulfur_cube") {
        return result;
    }

    const auto &server = endstone::core::EndstoneServer::getInstance();
    if (!server.getEndstonePluginManager().isEventRegistered<endstone::PlayerShearActorEvent>()) {
        return result;
    }

    Bedrock::StaticOptimizedString text(interact_text, Bedrock::StaticOptimizedString::StorageType::Dynamic);
    const auto swing = result.shouldSwing();
    Interaction::ExecutionCallback callback = [original = std::move(result),
                                               owner_ref = WeakEntityRef(owner.getWeakEntity()),
                                               player_ref = WeakEntityRef(player.getWeakEntity()), hand]() mutable {
        auto *owner = owner_ref.tryUnwrap<::Actor>();
        auto *player = player_ref.tryUnwrap<::Player>();
        if (owner != nullptr && player != nullptr) {
            const auto is_main_hand = hand == HandSlot::Mainhand;
            const auto &item = is_main_hand ? player->getCarriedItem() : player->getOffhandSlot();
            auto event = EndstoneEventFactory::call<endstone::PlayerShearActorEvent>(
                player->getEndstoneActor<endstone::core::EndstonePlayer>(), owner->getEndstoneActor(),
                endstone::core::EndstoneItemStack::fromMinecraft(item),
                is_main_hand ? endstone::EquipmentSlot::Hand : endstone::EquipmentSlot::OffHand);
            if (event->isCancelled()) {
                return;
            }
        }
        original.execute();
    };
    return swing ? Interaction::Success(std::move(text), std::move(callback))
                 : Interaction::SuccessNoSwing(std::move(text), std::move(callback));
}
