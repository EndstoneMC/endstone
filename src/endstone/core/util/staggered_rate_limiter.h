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

#include <chrono>
#include <cstdint>
#include <vector>

#include "endstone/core/util/allocating_rate_limiter.h"

namespace endstone::core {
class StaggeredRateLimiter {
public:
    class Builder;

    static Builder builder();

    void tick(std::int64_t time_now);
    void tick(std::int64_t time_now, double new_rate, double alloc_factor);
    std::int64_t takeAllocation(std::int64_t max_take);
    void returnUnused(std::int64_t unused);
    void reset(double alloc_factor);
    void reset(double rate, double alloc_factor);

private:
    struct Limiter {
        double rate_factor;
        AllocatingRateLimiter limiter;

        void tick(std::int64_t time_now);
        void adjustRate(double rate, double alloc_factor);
    };

    StaggeredRateLimiter(std::vector<Limiter> limiters, double rate);
    [[nodiscard]] std::int64_t previewAllocation(std::int64_t max_take) const;

    std::vector<Limiter> limiters_;
    double rate_;
};

class StaggeredRateLimiter::Builder {
public:
    Builder &setRate(double rate);
    Builder &add(std::chrono::nanoseconds interval, double rate_factor);
    [[nodiscard]] StaggeredRateLimiter build() const;

private:
    friend class StaggeredRateLimiter;
    Builder();

    std::int64_t time_now_;
    std::vector<Limiter> limiters_;
    double initial_rate_ = 0.0;
};
}  // namespace endstone::core
