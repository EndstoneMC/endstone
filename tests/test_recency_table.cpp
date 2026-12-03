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

#include <algorithm>
#include <memory>
#include <numeric>
#include <vector>

#include <gtest/gtest.h>

#include "endstone/core/util/recency_table.h"

using endstone::core::RecencyTable;

class RecencyTableTest : public ::testing::Test {
protected:
    void touch(int key) { table_->touch(std::hash<int>{}(key)); }

    std::vector<int> oldest(std::size_t count)
    {
        std::vector<int> keys(100);
        std::iota(keys.begin(), keys.end(), 0);
        table_->keepOldest(keys, count);
        return keys;
    }

    std::unique_ptr<RecencyTable<16>> table_ = std::make_unique<RecencyTable<16>>();
};

TEST_F(RecencyTableTest, KeepsAtMostCount)
{
    EXPECT_TRUE(oldest(0).empty());
    EXPECT_EQ(oldest(40).size(), 40);
    EXPECT_EQ(oldest(200).size(), 100);
}

TEST_F(RecencyTableTest, KeepsDistinctKeys)
{
    auto keys = oldest(60);
    std::ranges::sort(keys);
    EXPECT_EQ(std::ranges::adjacent_find(keys), keys.end());
}

TEST_F(RecencyTableTest, UntouchedComeFirst)
{
    for (int i = 0; i < 100; i += 2) {
        touch(i);
    }
    for (const auto key : oldest(50)) {
        EXPECT_EQ(key % 2, 1) << key;
    }
}

TEST_F(RecencyTableTest, RecentlyTouchedComeLast)
{
    for (int i = 0; i < 100; ++i) {
        touch(i);
    }
    oldest(1);
    for (int i = 50; i < 100; ++i) {
        touch(i);
    }
    for (const auto key : oldest(50)) {
        EXPECT_LT(key, 50) << key;
    }
}

TEST_F(RecencyTableTest, OlderRoundsComeFirst)
{
    for (int i = 0; i < 100; ++i) {
        touch(i);
    }
    oldest(1);
    for (int i = 30; i < 100; ++i) {
        touch(i);
    }
    oldest(1);
    for (int i = 60; i < 100; ++i) {
        touch(i);
    }
    for (const auto key : oldest(30)) {
        EXPECT_LT(key, 30) << key;
    }
}
