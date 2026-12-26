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

#include <future>
#include <optional>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "endstone/runtime/console_input.h"

using namespace std::chrono_literals;
using endstone::runtime::readConsoleInput;

TEST(ConsoleInputTest, DeliversABurstInOrderThroughStop)
{
    SPSCQueue<std::string> queue;
    constexpr int count = 80;
    std::vector<std::string> lines;
    lines.reserve(count + 1);
    for (int i = 0; i < count; ++i) {
        lines.push_back(std::to_string(i));
    }
    lines.emplace_back("stop");
    auto next = lines.begin();
    const auto read_line = [&]() -> std::optional<std::string> {
        if (next == lines.end()) {
            ADD_FAILURE() << "Read past stop";
            return std::nullopt;
        }
        return *next++;
    };

    // Hold off the consumer until the producer has encountered a full queue.
    std::promise<void> full;
    const auto deadline = std::chrono::steady_clock::now() + 5s;
    auto producer = std::async(std::launch::async, [&] {
        bool notified = false;
        return readConsoleInput(queue, read_line, [&] {
            if (!notified && next == lines.begin() + 16) {
                full.set_value();
                notified = true;
            }
            return std::chrono::steady_clock::now() < deadline;
        });
    });
    ASSERT_EQ(full.get_future().wait_until(deadline), std::future_status::ready);
    std::vector<std::string> received;
    std::string value;
    while (received.size() < lines.size() && std::chrono::steady_clock::now() < deadline) {
        if (queue.try_dequeue(value)) {
            received.push_back(value);
        }
        else {
            std::this_thread::sleep_for(1ms);
        }
    }
    EXPECT_TRUE(producer.get());
    EXPECT_EQ(received, lines);
    EXPECT_FALSE(queue.try_dequeue(value));
}

TEST(ConsoleInputTest, InterruptedFullQueueKeepsTheAcceptedCommand)
{
    SPSCQueue<std::string> queue(1);
    ASSERT_TRUE(queue.try_enqueue("first"));
    int reads = 0;
    const auto read_line = [&]() -> std::optional<std::string> {
        ++reads;
        return "stop";
    };
    EXPECT_FALSE(readConsoleInput(queue, read_line, [&] { return reads == 0; }));
    EXPECT_EQ(reads, 1);
    std::string value;
    ASSERT_TRUE(queue.try_dequeue(value));
    EXPECT_EQ(value, "first");
    EXPECT_FALSE(queue.try_dequeue(value));
}

TEST(ConsoleInputTest, IgnoresEmptyLinesAndStopsAtEof)
{
    SPSCQueue<std::string> queue;
    int reads = 0;
    const auto read_line = [&]() -> std::optional<std::string> {
        if (++reads == 1) {
            return "";
        }
        return std::nullopt;
    };
    EXPECT_TRUE(readConsoleInput(queue, read_line, [] { return true; }));
    EXPECT_EQ(reads, 2);
    std::string value;
    EXPECT_FALSE(queue.try_dequeue(value));
}
