

# File block\_place\_event.h

[**File List**](files.md) **>** [**block**](dir_992e9ad7dc69726476903ba283e33c71.md) **>** [**block\_place\_event.h**](block__place__event_8h.md)

[Go to the documentation of this file](block__place__event_8h.md)


```C++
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

#include <memory>
#include <utility>

#include "endstone/block/block_state.h"
#include "endstone/event/block/block_event.h"
#include "endstone/event/cancellable.h"
#include "endstone/player.h"
#include "endstone/util/pointers.h"

namespace endstone {

class BlockPlaceEvent : public Cancellable<BlockEvent> {
public:
    ENDSTONE_EVENT(BlockPlaceEvent);
    explicit BlockPlaceEvent(const NotNull<BlockState> &placed_block, const NotNull<Block> &replaced_block,
                             const NotNull<Block> &placed_against, const NotNull<Player> &player)
        : Cancellable(replaced_block), placed_block_(placed_block), placed_against_(placed_against), player_(player)
    {
    }
    ~BlockPlaceEvent() override = default;

    [[nodiscard]] const NotNull<Player> &getPlayer() const { return player_; }

    [[nodiscard]] const NotNull<BlockState> &getBlockPlacedState() const { return placed_block_; }

    [[nodiscard]] const NotNull<Block> &getBlockReplaced() const { return getBlock(); }

    [[nodiscard]] const NotNull<Block> &getBlockAgainst() const { return placed_against_; }

private:
    NotNull<BlockState> placed_block_;
    NotNull<Block> placed_against_;
    NotNull<Player> player_;
    // TODO(event): add ItemStack item
    // TODO(event): add BlockState placedBlockState
};

}  // namespace endstone
```


