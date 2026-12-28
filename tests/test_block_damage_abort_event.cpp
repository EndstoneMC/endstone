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

#include <memory>
#include <optional>
#include <type_traits>

#include <gtest/gtest.h>

#include "endstone/block/block.h"
#include "endstone/event/block/block_damage_abort_event.h"
#include "endstone/event/cancellable.h"
#include "endstone/player.h"

using endstone::Block;
using endstone::BlockDamageAbortEvent;
using endstone::NotNull;
using endstone::Player;

TEST(BlockDamageAbortEventTest, ReportsAnEmptyHand)
{
    const NotNull<Block> block{std::shared_ptr<Block>{}};
    const NotNull<Player> player{std::shared_ptr<Player>{}};
    const BlockDamageAbortEvent event(block, player, std::nullopt);

    EXPECT_EQ(event.getBlock(), block);
    EXPECT_EQ(event.getPlayer(), player);
    EXPECT_FALSE(event.getItemInHand().has_value());
}

TEST(BlockDamageAbortEventTest, IsSynchronousAndNotCancellable)
{
    static_assert(!std::is_base_of_v<endstone::ICancellable, BlockDamageAbortEvent>);
    const BlockDamageAbortEvent event(std::shared_ptr<Block>{}, std::shared_ptr<Player>{}, std::nullopt);
    const endstone::BlockEvent &base = event;
    EXPECT_EQ(base.getEventName(), "BlockDamageAbortEvent");
    EXPECT_FALSE(base.isAsynchronous());
}
