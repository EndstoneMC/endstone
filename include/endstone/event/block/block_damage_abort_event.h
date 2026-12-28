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

#pragma once

#include <optional>
#include <utility>

#include "endstone/event/block/block_event.h"
#include "endstone/inventory/item_stack.h"
#include "endstone/player.h"
#include "endstone/util/pointers.h"

namespace endstone {

/**
 * @brief Called when a player stops damaging a block.
 */
class BlockDamageAbortEvent : public BlockEvent {
public:
    ENDSTONE_EVENT(BlockDamageAbortEvent);

    BlockDamageAbortEvent(const NotNull<Block> &block, const NotNull<Player> &player,
                          std::optional<ItemStack> item_in_hand)
        : BlockEvent(block), player_(player), item_in_hand_(std::move(item_in_hand))
    {
    }

    /**
     * @brief Gets the player who stopped damaging the block.
     *
     * @return The player.
     */
    [[nodiscard]] const NotNull<Player> &getPlayer() const { return player_; }

    /**
     * @brief Gets the item in the player's main hand when they stopped damaging the block.
     *
     * @return The item, or std::nullopt if the player's hand was empty.
     */
    [[nodiscard]] const std::optional<ItemStack> &getItemInHand() const { return item_in_hand_; }

private:
    NotNull<Player> player_;
    std::optional<ItemStack> item_in_hand_;
};

}  // namespace endstone
