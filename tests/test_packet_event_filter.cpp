// Copyright (c) 2026, The Endstone Project. (https://endstone.dev) All Rights Reserved.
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

#include <gtest/gtest.h>

#include "endstone/endstone.hpp"
#include "endstone/python/packet_event_filter.h"

using namespace endstone;

template <typename T>
class PacketEventFilterTest : public ::testing::Test {};

using PacketEvents = ::testing::Types<PacketReceiveEvent, PacketSendEvent>;
TYPED_TEST_SUITE(PacketEventFilterTest, PacketEvents);

TYPED_TEST(PacketEventFilterTest, CallsOnlyForSelectedIds)
{
    std::vector<int> calls;
    auto filtered = python::filterPacketIds<TypeParam>({12, 9, 12}, [&](const NotNull<Event> &event) {
        calls.push_back(static_cast<const TypeParam &>(*event).getPacketId());
    });
    for (const int id : {4, 9, 10, 12, 15}) {
        filtered(std::make_shared<TypeParam>(nullptr, id, "", SocketAddress{}, 0));
    }
    EXPECT_EQ(calls, (std::vector<int>{9, 12}));
}

TYPED_TEST(PacketEventFilterTest, EmptyFilterMatchesNothing)
{
    auto filtered = python::filterPacketIds<TypeParam>({}, [](const NotNull<Event> &) { ADD_FAILURE(); });
    filtered(std::make_shared<TypeParam>(nullptr, 9, "", SocketAddress{}, 0));
}

TEST(PacketEventFilterTest, IgnoresOtherEventTypes)
{
    auto filtered = python::filterPacketIds<PacketReceiveEvent>({9}, [](const NotNull<Event> &) { ADD_FAILURE(); });
    filtered(std::make_shared<PacketSendEvent>(nullptr, 9, "", SocketAddress{}, 0));
}

TEST(PacketEventFilterTest, RejectsNegativeIds)
{
    EXPECT_THROW(python::filterPacketIds<PacketReceiveEvent>({1, -1}, [](const NotNull<Event> &) {}),
                 std::invalid_argument);
}
