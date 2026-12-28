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

#include "endstone/block/block.h"
#include "endstone/event/player/player_event.h"
#include "endstone/inventory/inventory_type.h"

namespace endstone {

/** A player's interaction with a container interface. */
class InventoryEvent : public PlayerEvent {
public:
    InventoryEvent(const NotNull<Player> &player, InventoryType type, const Nullable<Block> &block,
                   const Nullable<Actor> &actor)
        : PlayerEvent(player), type_(type), block_(block), actor_(actor)
    {
    }

    /** Gets the type of interface opened by the player. */
    [[nodiscard]] InventoryType getInventoryType() const { return type_; }

    /** Gets the block at the original container position, if applicable. */
    [[nodiscard]] const Nullable<Block> &getBlock() const { return block_; }

    /** Gets the owning actor if it is still available. */
    [[nodiscard]] const Nullable<Actor> &getActor() const { return actor_; }

private:
    InventoryType type_;
    Nullable<Block> block_;
    Nullable<Actor> actor_;
};

}  // namespace endstone
