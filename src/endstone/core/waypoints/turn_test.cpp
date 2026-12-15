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

#include "endstone/core/waypoints/turn_test.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <numbers>

namespace endstone::core {
namespace {
Vec3 normalized(const Vec3 &v)
{
    const auto length = std::sqrt(v.lengthSquared());
    if (length < 0.0001F) {
        return {0.0F, 0.0F, 0.0F};
    }
    return v / length;
}

bool hasTurnedByAngle(const Vec3 &viewer, const Vec3 &previous, const Vec3 &current)
{
    const auto a = normalized(previous - viewer);
    const auto b = normalized(current - viewer);
    const auto cx = (a.y * b.z) - (a.z * b.y);
    const auto cy = (a.z * b.x) - (a.x * b.z);
    const auto cz = (a.x * b.y) - (a.y * b.x);
    const auto dot = a * b;
    constexpr auto pi = std::numbers::pi_v<float>;
    auto angle = std::fmod(std::atan2(std::sqrt(((cx * cx) + (cy * cy)) + (cz * cz)), dot) + pi, 2.0F * pi);
    if (angle < 0.0F) {
        angle += 2.0F * pi;
    }
    return angle - pi > 0.06981317F;
}

bool hasTurned(const Vec3 &viewer, const Vec3 &previous, const Vec3 &current)
{
    const auto u = previous - viewer;
    const auto v = current - viewer;
    const auto dot = u * v;
    if (dot > 0.0F && u.lengthSquared() >= 1e-6F && v.lengthSquared() >= 1e-6F) {
        const auto cx = (u.y * v.z) - (u.z * v.y);
        const auto cy = (u.z * v.x) - (u.x * v.z);
        const auto cz = (u.x * v.y) - (u.y * v.x);
        const auto cross = ((cx * cx) + (cy * cy)) + (cz * cz);
        if (cross > 0.0049F * (dot * dot)) {
            return true;
        }
        if (cross < 0.00488F * (dot * dot)) {
            return false;
        }
    }
    return hasTurnedByAngle(viewer, previous, current);
}
}  // namespace

bool TurnTest::operator()(const Vec3 &viewer, const Vec3 &previous, const Vec3 &current)
{
    if (!previous_ || std::bit_cast<std::array<std::uint32_t, 3>>(*previous_) !=
                          std::bit_cast<std::array<std::uint32_t, 3>>(previous)) {
        previous_ = previous;
        turned_ = hasTurned(viewer, previous, current);
    }
    return turned_;
}

}  // namespace endstone::core
