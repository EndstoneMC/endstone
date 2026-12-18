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

#include "bedrock/scripting/event_handlers/script_item_gameplay_handler.h"

#include <iostream>

#include "endstone/core/entity/components/block_place_override_component.h"
#include "endstone/core/inventory/item_stack.h"
#include "endstone/core/player.h"
#include "endstone/core/server.h"
#include "endstone/event/player/player_interact_event.h"
#include "endstone/runtime/vtable_hook.h"

bool handleEvent(ItemUseEvent &event)
{
    if (const auto *player = WeakEntityRef(event.actor).tryUnwrap<::Player>(); player) {
        const auto &server = endstone::core::EndstoneServer::getInstance();
        const auto item = ItemStack(event.item_instance);
        endstone::PlayerInteractEvent e{
            player->getEndstoneActor<endstone::core::EndstonePlayer>(),
            endstone::PlayerInteractEvent::Action::RightClickAir,
            endstone::core::EndstoneItemStack::fromMinecraft(item),
            nullptr,
            endstone::BlockFace::South,
            std::nullopt,
        };
        server.getPluginManager().callEvent(e);
        if (e.isCancelled()) {
            return false;
        }
    }
    return true;
}

// Swaps in the block a BlockPlaceEvent listener set, now that Bedrock has placed its own.
void handleEvent(const ItemUsedOnEvent &event)
{
    using endstone::core::BlockPlaceOverrideComponent;
    auto *player = WeakEntityRef(event.actor).tryUnwrap<::Player>();
    if (!player) {
        return;
    }
    const auto *component = player->tryGetComponent<BlockPlaceOverrideComponent>();
    if (!component) {
        return;
    }
    const auto [pos, placed, block] = *component;
    player->addOrRemoveComponent<BlockPlaceOverrideComponent>(false);
    auto &block_source = player->getDimension().getBlockSourceFromMainChunkSource();
    if (&block_source.getBlock(pos) == placed) {
        block_source.setBlock(pos, *block, BlockType::UPDATE_ALL, nullptr, {});
    }
}

GameplayHandlerResult<CoordinatorResult> ScriptItemGameplayHandler::handleEvent2(
    MutableItemGameplayEvent<CoordinatorResult> &event)
{
    auto visitor = [&](auto &&arg) -> GameplayHandlerResult<CoordinatorResult> {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Details::ValueOrRef<ItemUseEvent>>) {
            if (!handleEvent(arg.value())) {
                return {HandlerResult::BypassListeners, CoordinatorResult::Cancel};
            }
            if (!arg.value().item_instance) {
                return {HandlerResult::NotifyListeners, CoordinatorResult::Continue};
            }
        }
        if constexpr (std::is_same_v<T, Details::ValueOrRef<ItemUsedOnEvent>>) {
            handleEvent(arg.value());
        }
        return ENDSTONE_VHOOK_CALL_ORIGINAL(&ScriptItemGameplayHandler::handleEvent2, this, event);
    };
    return event.visit(visitor);
}
