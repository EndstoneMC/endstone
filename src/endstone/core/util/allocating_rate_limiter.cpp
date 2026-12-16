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

#include "endstone/core/util/allocating_rate_limiter.h"

#include <algorithm>
#include <cmath>

namespace endstone::core {
AllocatingRateLimiter::AllocatingRateLimiter(double rate, std::int64_t interval_ns, double allocation,
                                             std::int64_t time)
{
    reset(rate, interval_ns, allocation, time);
}

double AllocatingRateLimiter::getRate() const
{
    return rate_;
}

std::int64_t AllocatingRateLimiter::getIntervalNS() const
{
    return interval_ns_;
}

double AllocatingRateLimiter::getAllocation() const
{
    return allocation_;
}

std::int64_t AllocatingRateLimiter::getLastAllocationUpdate() const
{
    return last_allocation_update_;
}

double AllocatingRateLimiter::getMaxAllocation(double rate, std::int64_t interval_ns)
{
    return rate * (static_cast<double>(interval_ns) / 1.0E9);
}

void AllocatingRateLimiter::reset(double rate, std::int64_t interval_ns, double allocation, std::int64_t time)
{
    rate_ = rate;
    interval_ns_ = interval_ns;
    max_allocation_ = getMaxAllocation(rate, interval_ns);

    take_carry_ = 0.0;
    allocation_ = std::min(allocation, max_allocation_);
    last_allocation_update_ = time;
}

void AllocatingRateLimiter::tickAllocation(std::int64_t time)
{
    const auto diff = std::max<std::int64_t>(0, time - last_allocation_update_);
    last_allocation_update_ = time;

    allocation_ = std::min(max_allocation_, allocation_ + rate_ * (static_cast<double>(diff) / 1.0E9));
}

std::int64_t AllocatingRateLimiter::previewAllocation(std::int64_t max_take) const
{
    if (max_take < 0) {
        return 0;
    }
    return static_cast<std::int64_t>(std::floor(std::min(static_cast<double>(max_take), allocation_ + take_carry_)));
}

std::int64_t AllocatingRateLimiter::takeAllocation(std::int64_t max_take)
{
    if (max_take < 0) {
        return 0;
    }

    double ret = take_carry_;

    const double take_from_allocation = std::min(static_cast<double>(max_take) - ret, allocation_);
    allocation_ -= take_from_allocation;
    ret += take_from_allocation;

    const auto ret_integer = static_cast<std::int64_t>(std::floor(ret));
    take_carry_ = ret - static_cast<double>(ret_integer);

    return ret_integer;
}

void AllocatingRateLimiter::returnUnused(std::int64_t unused)
{
    if (unused <= 0) {
        return;
    }
    const double new_allocation =
        std::min(max_allocation_ + 1.0, (allocation_ + take_carry_) + static_cast<double>(unused));
    allocation_ = std::min(new_allocation - 1.0, max_allocation_);
    take_carry_ = 0.9999999999999;
}
}  // namespace endstone::core
