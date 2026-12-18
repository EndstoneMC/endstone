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

#include "endstone/actor/actor.h"
#include "endstone/actor/item.h"
#include "endstone/actor/mob.h"
#include "endstone/command/block_command_sender.h"
#include "endstone/command/command_sender.h"
#include "endstone/command/console_command_sender.h"
#include "endstone/core/type.h"
#include "endstone/inventory/meta/book_meta.h"
#include "endstone/inventory/meta/crossbow_meta.h"
#include "endstone/inventory/meta/item_meta.h"
#include "endstone/inventory/meta/map_meta.h"
#include "endstone/inventory/meta/writable_book_meta.h"
#include "endstone/object.h"
#include "endstone/permissions/permissible.h"
#include "endstone/permissions/permission.h"
#include "endstone/permissions/permission_attachment.h"
#include "endstone/player.h"
#include "endstone/plugin/plugin.h"
#include "endstone/scoreboard/scoreboard.h"
#include "endstone/util/pointers.h"

using namespace endstone;

namespace {
template <class T>
concept CanShareFromThis = requires(T &t) { t.shared_from_this(); };
}  // namespace

TEST(ObjectTest, SharedHandlesDeriveFromObject)
{
    static_assert(std::is_base_of_v<Object, Permissible>);
    static_assert(std::is_base_of_v<Object, Permission>);
    static_assert(std::is_base_of_v<Object, PermissionAttachment>);
    static_assert(std::is_base_of_v<Object, Plugin>);
    static_assert(std::is_base_of_v<Object, Scoreboard>);
}

TEST(ObjectTest, SharedFromThisIsNotPublic)
{
    static_assert(!CanShareFromThis<Object>);
    static_assert(!CanShareFromThis<Permission>);
    static_assert(!CanShareFromThis<Plugin>);
    static_assert(!CanShareFromThis<Scoreboard>);
}

TEST(ObjectTest, PermissionOwnedByUniquePtrHasNoSharedOwner)
{
    const auto permission = std::make_unique<Permission>("test.permission");
    EXPECT_THROW(NotNull<Permission>{*permission}, std::bad_weak_ptr);
    EXPECT_THROW(Nullable<Permission>{*permission}, std::bad_weak_ptr);
}

TEST(ObjectTest, PermissionOwnedBySharedPtrIsShared)
{
    const auto permission = std::make_shared<Permission>("test.permission");
    const NotNull<Permission> handle(*permission);
    EXPECT_EQ(handle.get(), permission);
    EXPECT_EQ(permission.use_count(), 2);
}

class ObjectTypeTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() { core::registerTypes(); }
};

TEST_F(ObjectTypeTest, PlayerIsPlayer)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(Player), typeid(Player)));
}

TEST_F(ObjectTypeTest, PlayerIsMob)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(Player), typeid(Mob)));
}

TEST_F(ObjectTypeTest, PlayerIsActor)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(Player), typeid(Actor)));
}

TEST_F(ObjectTypeTest, PlayerIsCommandSender)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(Player), typeid(CommandSender)));
}

TEST_F(ObjectTypeTest, PlayerIsPermissible)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(Player), typeid(Permissible)));
}

TEST_F(ObjectTypeTest, MobIsNotPlayer)
{
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(Mob), typeid(Player)));
}

TEST_F(ObjectTypeTest, PlayerIsNotItem)
{
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(Player), typeid(Item)));
}

TEST_F(ObjectTypeTest, ItemIsActor)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(Item), typeid(Actor)));
}

TEST_F(ObjectTypeTest, ItemIsNotMob)
{
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(Item), typeid(Mob)));
}

TEST_F(ObjectTypeTest, ConsoleIsCommandSender)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(ConsoleCommandSender), typeid(CommandSender)));
}

TEST_F(ObjectTypeTest, ConsoleIsNotActor)
{
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(ConsoleCommandSender), typeid(Actor)));
}

TEST_F(ObjectTypeTest, BlockSenderIsNotConsole)
{
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(BlockCommandSender), typeid(ConsoleCommandSender)));
}

TEST_F(ObjectTypeTest, ActorIsNotConsole)
{
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(Actor), typeid(ConsoleCommandSender)));
}

TEST_F(ObjectTypeTest, BookMetaIsWritableBookMeta)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(BookMeta), typeid(WritableBookMeta)));
}

TEST_F(ObjectTypeTest, BookMetaIsItemMeta)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(BookMeta), typeid(ItemMeta)));
}

TEST_F(ObjectTypeTest, WritableBookMetaIsItemMeta)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(WritableBookMeta), typeid(ItemMeta)));
}

TEST_F(ObjectTypeTest, WritableBookMetaIsNotBookMeta)
{
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(WritableBookMeta), typeid(BookMeta)));
}

TEST_F(ObjectTypeTest, MapMetaIsItemMeta)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(MapMeta), typeid(ItemMeta)));
}

TEST_F(ObjectTypeTest, MapMetaIsNotWritableBookMeta)
{
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(MapMeta), typeid(WritableBookMeta)));
}

TEST_F(ObjectTypeTest, CrossbowMetaIsItemMeta)
{
    EXPECT_TRUE(core::isTypeInstanceOf(typeid(CrossbowMeta), typeid(ItemMeta)));
}

TEST_F(ObjectTypeTest, PlayerIsNotItemMeta)
{
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(Player), typeid(ItemMeta)));
}

TEST_F(ObjectTypeTest, ItemMetaIsNotPermissible)
{
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(ItemMeta), typeid(Permissible)));
}

TEST_F(ObjectTypeTest, UnregisteredTypeReturnsFalse)
{
    struct Unknown : Object {};
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(Unknown), typeid(Permissible)));
    EXPECT_FALSE(core::isTypeInstanceOf(typeid(Player), typeid(Unknown)));
}
