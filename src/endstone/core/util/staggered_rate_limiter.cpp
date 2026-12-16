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

#include "endstone/core/util/staggered_rate_limiter.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace endstone::core {
StaggeredRateLimiter::StaggeredRateLimiter(std::vector<Limiter> limiters, double rate)
    : limiters_(std::move(limiters)), rate_(rate)
{
    if (limiters_.empty()) {
        throw std::invalid_argument("Must define at least one limiter");
    }
    if (rate < 0.0) {
        throw std::invalid_argument("Initial rate must be >= 0.0");
    }

    for (const auto &limiter : limiters_) {
        if (limiter.rate_factor <= 0.0) {
            throw std::invalid_argument("Rate factor must be > 0.0");
        }
    }

    reset(rate);
}

StaggeredRateLimiter::Builder StaggeredRateLimiter::builder()
{
    return {};
}

void StaggeredRateLimiter::tick(std::int64_t time_now)
{
    tick(time_now, rate_, 0.0);
}

void StaggeredRateLimiter::tick(std::int64_t time_now, double new_rate, double alloc_factor)
{
    if (new_rate != rate_) {
        reset(new_rate, alloc_factor);
    }

    for (auto &limiter : limiters_) {
        limiter.tick(time_now);
    }
}

std::int64_t StaggeredRateLimiter::previewAllocation(std::int64_t max_take) const
{
    auto min = std::numeric_limits<std::int64_t>::max();

    for (const auto &limiter : limiters_) {
        min = std::min(min, limiter.limiter.previewAllocation(max_take));
    }

    return min;
}

std::int64_t StaggeredRateLimiter::takeAllocation(std::int64_t max_take)
{
    const auto take = previewAllocation(max_take);

    for (auto &limiter : limiters_) {
        std::int64_t to_take;
        if (take == limiter.limiter.previewAllocation(take + 1)) {
            to_take = take + 1;
        }
        else {
            to_take = take;
        }

        if (take != limiter.limiter.takeAllocation(to_take)) {
            throw std::logic_error("StaggeredRateLimiter allocation mismatch");
        }
    }

    return take;
}

void StaggeredRateLimiter::returnUnused(std::int64_t unused)
{
    for (auto &limiter : limiters_) {
        limiter.limiter.returnUnused(unused);
    }
}

void StaggeredRateLimiter::reset(double alloc_factor)
{
    reset(rate_, alloc_factor);
}

void StaggeredRateLimiter::reset(double rate, double alloc_factor)
{
    rate_ = rate;

    for (auto &limiter : limiters_) {
        limiter.adjustRate(rate, alloc_factor);
    }
}

void StaggeredRateLimiter::Limiter::tick(std::int64_t time_now)
{
    limiter.tickAllocation(time_now);
}

void StaggeredRateLimiter::Limiter::adjustRate(double rate, double alloc_factor)
{
    const double adjusted_rate = rate_factor * rate;

    const double allocation =
        alloc_factor * AllocatingRateLimiter::getMaxAllocation(adjusted_rate, limiter.getIntervalNS());

    limiter.reset(adjusted_rate, limiter.getIntervalNS(), allocation, limiter.getLastAllocationUpdate());
}

StaggeredRateLimiter::Builder::Builder()
    : time_now_(
          std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
              .count())
{
}

StaggeredRateLimiter::Builder &StaggeredRateLimiter::Builder::setRate(double rate)
{
    initial_rate_ = rate;
    return *this;
}

StaggeredRateLimiter::Builder &StaggeredRateLimiter::Builder::add(std::chrono::nanoseconds interval, double rate_factor)
{
    limiters_.push_back({rate_factor, AllocatingRateLimiter(0.0, interval.count(), 0.0, time_now_)});
    return *this;
}

StaggeredRateLimiter StaggeredRateLimiter::Builder::build() const
{
    auto limiters = limiters_;
    std::ranges::stable_sort(limiters, {}, [](const Limiter &l) { return l.limiter.getIntervalNS(); });

    return {std::move(limiters), initial_rate_};
}
}  // namespace endstone::core
