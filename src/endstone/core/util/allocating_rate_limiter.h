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

namespace endstone::core {
class AllocatingRateLimiter {
public:
    AllocatingRateLimiter(double rate, std::int64_t interval_ns, double allocation, std::int64_t time);

    [[nodiscard]] double getRate() const;
    [[nodiscard]] std::int64_t getIntervalNS() const;
    [[nodiscard]] double getAllocation() const;
    [[nodiscard]] std::int64_t getLastAllocationUpdate() const;
    static double getMaxAllocation(double rate, std::int64_t interval_ns);

    void reset(double rate, std::int64_t interval_ns, double allocation, std::int64_t time);
    void tickAllocation(std::int64_t time);
    [[nodiscard]] std::int64_t previewAllocation(std::int64_t max_take) const;
    std::int64_t takeAllocation(std::int64_t max_take);
    void returnUnused(std::int64_t unused);

private:
    double rate_;
    std::int64_t interval_ns_;
    double max_allocation_;
    double take_carry_ = 0.0;
    double allocation_ = 0.0;
    std::int64_t last_allocation_update_;
};
}  // namespace endstone::core
