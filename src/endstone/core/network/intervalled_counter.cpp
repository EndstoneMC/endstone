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

#include "endstone/core/network/intervalled_counter.h"

#include <algorithm>
#include <chrono>

namespace endstone::core {

IntervalledCounter::IntervalledCounter(const std::int64_t interval) : times_(8), counts_(8), interval_(interval) {}

void IntervalledCounter::updateCurrentTime()
{
    updateCurrentTime(
        std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
            .count());
}

void IntervalledCounter::updateCurrentTime(const std::int64_t current_time)
{
    auto sum = sum_;
    auto head = head_;
    const auto tail = tail_;
    const auto min_time = current_time - interval_;

    const auto array_len = static_cast<int>(times_.size());

    while (head != tail && times_[head] - min_time < 0) {
        sum -= counts_[head];
        counts_[head] = 0;
        if (++head >= array_len) {
            head = 0;
        }
    }

    sum_ = sum;
    head_ = head;
    min_time_ = min_time;
}

void IntervalledCounter::addTime(const std::int64_t curr_time)
{
    addTime(curr_time, 1);
}

void IntervalledCounter::addTime(const std::int64_t curr_time, const std::int64_t count)
{
    if (curr_time - min_time_ < 0) {
        return;
    }
    auto next_tail = (tail_ + 1) % static_cast<int>(times_.size());
    if (next_tail == head_) {
        resize();
        next_tail = (tail_ + 1) % static_cast<int>(times_.size());
    }

    times_[tail_] = curr_time;
    counts_[tail_] += count;
    sum_ += count;
    tail_ = next_tail;
}

void IntervalledCounter::updateAndAdd(const std::int64_t count)
{
    const auto curr_time =
        std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
            .count();
    updateCurrentTime(curr_time);
    addTime(curr_time, count);
}

void IntervalledCounter::updateAndAdd(const std::int64_t count, const std::int64_t curr_time)
{
    updateCurrentTime(curr_time);
    addTime(curr_time, count);
}

void IntervalledCounter::resize()
{
    const auto old_elements = times_;
    const auto old_counts = counts_;
    const auto old_length = static_cast<int>(old_elements.size());
    times_.assign(old_elements.size() * 2, 0);
    counts_.assign(old_elements.size() * 2, 0);

    const auto head = head_;
    const auto tail = tail_;
    const auto size = tail >= head ? (tail - head) : (tail + (old_length - head));
    head_ = 0;
    tail_ = size;

    if (tail >= head) {
        std::copy_n(old_elements.begin() + head, size, times_.begin());
        std::copy_n(old_counts.begin() + head, size, counts_.begin());
    }
    else {
        std::copy(old_elements.begin() + head, old_elements.end(), times_.begin());
        std::copy_n(old_elements.begin(), tail, times_.begin() + (old_length - head));

        std::copy(old_counts.begin() + head, old_counts.end(), counts_.begin());
        std::copy_n(old_counts.begin(), tail, counts_.begin() + (old_length - head));
    }
}

double IntervalledCounter::getRate() const
{
    return static_cast<double>(sum_) / (static_cast<double>(interval_) * 1.0E-9);
}

std::int64_t IntervalledCounter::getInterval() const
{
    return interval_;
}

std::int64_t IntervalledCounter::getSum() const
{
    return sum_;
}

int IntervalledCounter::totalDataPoints() const
{
    return tail_ >= head_ ? (tail_ - head_) : (tail_ + (static_cast<int>(counts_.size()) - head_));
}

}  // namespace endstone::core
