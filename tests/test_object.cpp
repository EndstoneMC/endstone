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

#include "endstone/object.h"
#include "endstone/permissions/permissible.h"
#include "endstone/permissions/permission.h"
#include "endstone/permissions/permission_attachment.h"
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
