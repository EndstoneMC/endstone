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

#include <array>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <thread>
#include <utility>
#include <variant>
#include <vector>

#include <gtest/gtest.h>

#include "endstone/core/level/poi_update_queue.h"

using endstone::core::PoiUpdateQueue;
using Change = PoiUpdateQueue::Change;
using Replacement = PoiUpdateQueue::Replacement;
using Update = PoiUpdateQueue::Update;

// NOLINTNEXTLINE
TEST(PoiUpdateQueueTest, ReplaysWholeColumnsBetweenBlockEdits)
{
    PoiUpdateQueue queue;
    const BlockPos pos{16, 64, -32};
    std::thread worker([&] {
        queue.add({{}, Change{pos, std::nullopt, 1}});
        Replacement column{.origin = {16, 0, -32}};
        column.scan(pos, [](std::uint16_t index) -> std::optional<std::uint16_t> {
            if (index == 0 || index == 1 || index == 16 || index == 256) {
                return index;
            }
            return std::nullopt;
        });
        queue.add({{}, std::move(column)});
    });
    worker.join();
    queue.add({{}, Change{pos, 0, std::nullopt}});

    std::vector<int> types;
    queue.drain([&](const Update &update) {
        if (const auto *edit = std::get_if<Change>(&update.edit)) {
            types.push_back(edit->new_type ? *edit->new_type : -1);
            return;
        }
        const auto &column = std::get<Replacement>(update.edit);
        EXPECT_TRUE(column.mark_empty);
        ASSERT_EQ(column.points.size(), 4);
        EXPECT_EQ(column.points[1].pos.z, -31);
        EXPECT_EQ(column.points[2].pos.y, 65);
        EXPECT_EQ(column.points[3].pos.x, 17);
        for (const auto &point : column.points) {
            types.push_back(point.type);
        }
    });
    EXPECT_EQ(types, (std::vector<int>{1, 0, 16, 1, 256, -1}));
}

// NOLINTNEXTLINE
TEST(PoiUpdateQueueTest, KeepsAClearWithoutAnyPoints)
{
    PoiUpdateQueue queue;
    Replacement column{.origin = {-16, 0, -16}};
    queue.add({{}, column});
    column.scan({-16, -64, -16}, [](std::uint16_t) { return std::optional<std::uint16_t>{}; });
    queue.add({{}, std::move(column)});
    std::vector<bool> matches;
    queue.drain([&](const Update &update) {
        const auto &replacement = std::get<Replacement>(update.edit);
        EXPECT_TRUE(replacement.points.empty());
        matches.push_back(replacement.mark_empty);
    });
    EXPECT_EQ(matches, (std::vector<bool>{false, true}));
}

// NOLINTNEXTLINE
TEST(PoiUpdateQueueTest, NeverDrainsNewWorkInsideABatch)
{
    PoiUpdateQueue queue;
    queue.add({{}, Change{{1, 0, 0}, 1, 2}});
    queue.add({{}, Change{{2, 0, 0}, 2, 3}});
    std::vector<int> seen;
    const auto record = [&](const Update &update) {
        seen.push_back(std::get<Change>(update.edit).pos.x);
    };
    queue.drain([&](const Update &update) {
        record(update);
        if (seen.size() == 1) {
            std::thread worker([&] { queue.add({{}, Change{{3, 0, 0}, 3, 4}}); });
            worker.join();
            EXPECT_FALSE(queue.drain(record));
        }
    });
    EXPECT_EQ(seen, (std::vector<int>{1, 2}));
    EXPECT_TRUE(queue.drain(record));
    EXPECT_EQ(seen, (std::vector<int>{1, 2, 3}));
}

// NOLINTNEXTLINE
TEST(PoiUpdateQueueTest, RetriesTheFailedEditBeforeLaterWork)
{
    PoiUpdateQueue queue;
    for (int x = 1; x <= 3; ++x) {
        queue.add({{}, Change{{x, 0, 0}, 1, 2}});
    }
    const auto fail_second = [&](const Update &update) {
        if (std::get<Change>(update.edit).pos.x == 2) {
            queue.add({{}, Change{{4, 0, 0}, 2, 3}});
            throw std::runtime_error("retry");
        }
    };
    EXPECT_THROW(queue.drain(fail_second), std::runtime_error);
    EXPECT_FALSE(queue.isApplying());
    std::vector<int> seen;
    queue.drain([&](const Update &update) { seen.push_back(std::get<Change>(update.edit).pos.x); });
    EXPECT_EQ(seen, (std::vector<int>{2, 3, 4}));
}

// NOLINTNEXTLINE
TEST(PoiUpdateQueueTest, OnlyTheBoundThreadIsTheServerThread)
{
    PoiUpdateQueue::bindServerThread();
    bool worker_is_server = true;
    std::thread worker([&] { worker_is_server = PoiUpdateQueue::isServerThread(); });
    worker.join();
    EXPECT_TRUE(PoiUpdateQueue::isServerThread());
    EXPECT_FALSE(worker_is_server);
}

// NOLINTNEXTLINE
TEST(PoiUpdateQueueTest, PreservesEachWorkersPublicationOrder)
{
    PoiUpdateQueue queue;
    const auto publish = [&](int worker) {
        for (int i = 0; i < 64; ++i) {
            queue.add({{}, Change{{worker, i, 0}, 1, 2}});
        }
    };
    std::thread first(publish, 0);
    std::thread second(publish, 1);
    std::array<int, 2> counts{};
    const auto record = [&](const Update &update) {
        const auto &pos = std::get<Change>(update.edit).pos;
        EXPECT_EQ(pos.y, counts.at(pos.x));
        ++counts.at(pos.x);
    };
    queue.drain(record);
    first.join();
    second.join();
    queue.drain(record);
    EXPECT_EQ(counts, (std::array<int, 2>{64, 64}));
}
