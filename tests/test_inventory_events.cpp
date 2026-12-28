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
#include <type_traits>

#include <gtest/gtest.h>

#include "endstone/event/cancellable.h"
#include "endstone/event/inventory/inventory_close_event.h"
#include "endstone/event/inventory/inventory_open_attempt_event.h"
#include "endstone/event/inventory/inventory_open_event.h"

namespace endstone {

TEST(InventoryEventTest, CanDenyAndAllowAnOpenAttempt)
{
    InventoryOpenAttemptEvent event(std::shared_ptr<Player>{}, InventoryType::Container, nullptr, nullptr);
    EXPECT_EQ(event.getEventName(), "InventoryOpenAttemptEvent");
    EXPECT_FALSE(event.isCancelled());
    event.cancel();
    EXPECT_TRUE(event.isCancelled());
    event.setCancelled(false);
    EXPECT_FALSE(event.isCancelled());
}

TEST(InventoryEventTest, ReportsContainerDetails)
{
    const NotNull<Player> player{std::shared_ptr<Player>{}};
    const InventoryOpenEvent event(player, InventoryType::Furnace, nullptr, nullptr);
    EXPECT_EQ(event.getPlayer(), player);
    EXPECT_EQ(event.getInventoryType(), InventoryType::Furnace);
    EXPECT_FALSE(event.getBlock());
    EXPECT_FALSE(event.getActor());
    EXPECT_EQ(event.getEventName(), "InventoryOpenEvent");
    EXPECT_FALSE(event.isAsynchronous());
    static_assert(!std::is_base_of_v<ICancellable, InventoryOpenEvent>);
}

TEST(InventoryEventTest, AllowsMissingOwnerOnClose)
{
    const InventoryCloseEvent event(std::shared_ptr<Player>{}, InventoryType::MinecartChest, nullptr, nullptr);
    EXPECT_EQ(event.getEventName(), "InventoryCloseEvent");
    EXPECT_EQ(event.getInventoryType(), InventoryType::MinecartChest);
    EXPECT_FALSE(event.getInventory());
    EXPECT_FALSE(event.getActor());
    EXPECT_FALSE(event.getBlock());
    EXPECT_FALSE(event.isAsynchronous());
    static_assert(!std::is_base_of_v<ICancellable, InventoryCloseEvent>);
}

}  // namespace endstone
