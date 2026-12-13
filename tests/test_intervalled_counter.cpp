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

#include <gtest/gtest.h>

#include "endstone/core/network/intervalled_counter.h"

using endstone::core::IntervalledCounter;

// NOLINTNEXTLINE
TEST(IntervalledCounterTest, ReportsRateOverWindow)
{
    IntervalledCounter counter(2'000'000'000);
    counter.updateAndAdd(1, 100);
    counter.updateAndAdd(3, 200);
    EXPECT_EQ(counter.getSum(), 4);
    EXPECT_DOUBLE_EQ(counter.getRate(), 2.0);
    EXPECT_EQ(counter.totalDataPoints(), 2);
}

// NOLINTNEXTLINE
TEST(IntervalledCounterTest, ExpiresOldEntries)
{
    IntervalledCounter counter(1'000);
    counter.updateAndAdd(2, 100);
    counter.updateAndAdd(1, 600);
    EXPECT_EQ(counter.getSum(), 3);

    counter.updateCurrentTime(1'200);
    EXPECT_EQ(counter.getSum(), 1);
    EXPECT_EQ(counter.totalDataPoints(), 1);

    counter.updateCurrentTime(2'000);
    EXPECT_EQ(counter.getSum(), 0);
    EXPECT_EQ(counter.totalDataPoints(), 0);
}

// NOLINTNEXTLINE
TEST(IntervalledCounterTest, IgnoresTimesBeforeWindow)
{
    IntervalledCounter counter(1'000);
    counter.updateCurrentTime(5'000);
    counter.addTime(1'000);
    EXPECT_EQ(counter.getSum(), 0);
}

// NOLINTNEXTLINE
TEST(IntervalledCounterTest, ResizesKeepingOrder)
{
    IntervalledCounter counter(1'000'000);
    for (int i = 0; i < 100; ++i) {
        counter.updateAndAdd(1, i);
    }
    EXPECT_EQ(counter.getSum(), 100);
    EXPECT_EQ(counter.totalDataPoints(), 100);

    counter.updateCurrentTime(1'000'050);
    EXPECT_EQ(counter.getSum(), 50);
    EXPECT_EQ(counter.totalDataPoints(), 50);
}

// NOLINTNEXTLINE
TEST(IntervalledCounterTest, ResizesWrappedBuffer)
{
    IntervalledCounter counter(10);
    for (int i = 0; i < 6; ++i) {
        counter.updateAndAdd(1, i);
    }
    counter.updateCurrentTime(14);
    for (int i = 0; i < 20; ++i) {
        counter.updateAndAdd(1, 14 + (i / 4));
    }
    EXPECT_EQ(counter.getSum(), 20);
    counter.updateCurrentTime(24);
    EXPECT_EQ(counter.getSum(), 20);
    counter.updateCurrentTime(100);
    EXPECT_EQ(counter.getSum(), 0);
}

namespace {
int packetsToTrip(const double interval, const double max_packet_rate)
{
    IntervalledCounter counter(static_cast<std::int64_t>(interval * 1.0e9));
    for (int i = 1; i <= 100; ++i) {
        counter.updateAndAdd(1, i);
        if (counter.getRate() >= max_packet_rate) {
            return i;
        }
    }
    return 0;
}
}  // namespace

// NOLINTNEXTLINE
TEST(IntervalledCounterTest, DecompressedBytesLimitAdmitsALoginAndTripsAtTheBudget)
{
    IntervalledCounter counter(7'000'000'000);
    counter.updateAndAdd(10 * 1024 * 1024, 1);
    EXPECT_LT(counter.getRate(), 5242880.0);
    counter.updateAndAdd(25 * 1024 * 1024 - 1, 2);
    EXPECT_LT(counter.getRate(), 5242880.0);
    counter.updateAndAdd(2, 3);
    EXPECT_GE(counter.getRate(), 5242880.0);
}

// NOLINTNEXTLINE
TEST(IntervalledCounterTest, PreLoginPacketLimitsTripOnTheExpectedPacket)
{
    EXPECT_EQ(packetsToTrip(3600.0, 0.0005), 2);
    EXPECT_EQ(packetsToTrip(10.0, 0.2), 2);
    EXPECT_EQ(packetsToTrip(10.0, 1.0), 10);
}
