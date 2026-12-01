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

#include <cstdint>
#include <vector>

namespace endstone::core {

/**
 * Counts events inside a sliding window.
 *
 * @see io.papermc.paper.util.IntervalledCounter
 */
class IntervalledCounter {
public:
    explicit IntervalledCounter(std::int64_t interval);

    void updateCurrentTime();
    void updateCurrentTime(std::int64_t current_time);
    void addTime(std::int64_t curr_time);
    void addTime(std::int64_t curr_time, std::int64_t count);
    void updateAndAdd(std::int64_t count);
    void updateAndAdd(std::int64_t count, std::int64_t curr_time);

    [[nodiscard]] double getRate() const;
    [[nodiscard]] std::int64_t getInterval() const;
    [[nodiscard]] std::int64_t getSum() const;
    [[nodiscard]] int totalDataPoints() const;

private:
    void resize();

    std::vector<std::int64_t> times_;
    std::vector<std::int64_t> counts_;
    std::int64_t interval_;
    std::int64_t min_time_ = 0;
    std::int64_t sum_ = 0;
    int head_ = 0;
    int tail_ = 0;
};

}  // namespace endstone::core
