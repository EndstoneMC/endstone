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

#include <cstddef>
#include <functional>

class ChunkPos {
public:
    union {
        std::int64_t packed{0};
        struct {
            int x;
            int z;
        };
    };

    ChunkPos() = default;
    ChunkPos(int x, int z)
    {
        this->x = x;
        this->z = z;
    }
    ChunkPos(const BlockPos &pos)
    {
        x = pos.x >> 4;
        z = pos.z >> 4;
    }
    ChunkPos(const Vec3 &pos) : ChunkPos(BlockPos(pos)) {}

    [[nodiscard]] std::size_t hashCode() const
    {
        std::hash<int> hasher;
        std::size_t seed = 0;
        seed ^= hasher(x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        seed ^= hasher(z) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        return seed;
    }

    bool operator==(const ChunkPos &other) const { return x == other.x && z == other.z; }
};

namespace std {
template <>
struct hash<ChunkPos> {  // NOLINT
    std::size_t operator()(const ChunkPos &pos) const noexcept { return pos.hashCode(); }
};
}  // namespace std
