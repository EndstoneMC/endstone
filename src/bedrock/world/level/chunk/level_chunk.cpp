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

#include "bedrock/world/level/chunk/level_chunk.h"

#include <algorithm>
#include <cstdlib>

ChunkState LevelChunk::getState() const
{
    return load_state_.load();
}

const Tick &LevelChunk::getLastTick() const
{
    return last_tick_;
}

const BlockPos &LevelChunk::getMin() const
{
    return min_;
}

const BlockPos &LevelChunk::getMax() const
{
    return max_;
}

const ChunkPos &LevelChunk::getPosition() const
{
    return position_;
}

ChunkSource *LevelChunk::getGenerator() const
{
    return generator_;
}

Dimension &LevelChunk::getDimension() const
{
    return dimension_;
}

ILevel &LevelChunk::getLevel() const
{
    return level_;
}

brstd::span<const SubChunk> LevelChunk::getAllSubChunks() const
{
    BEDROCK_STATIC_ASSERT_OFFSET(LevelChunk, sub_chunks_, 0x228, 0x1c8);
    return sub_chunks_;
}

std::uint32_t LevelChunk::nextRandomTickValue(std::uint32_t value)
{
    return value * 3 + 0x3C6EF35F;
}

ChunkBlockPos LevelChunk::getRandomTickPos(std::uint32_t value, std::int16_t height)
{
    const auto shifted = std::abs(static_cast<long>(value) >> 2);  // NOLINT(*-runtime-int)
    return {
        static_cast<std::uint8_t>(shifted & 15),
        static_cast<std::uint8_t>((shifted >> 8) & 15),
        static_cast<std::uint16_t>(static_cast<std::int16_t>(shifted >> 16) % height),
    };
}

std::uint32_t LevelChunk::predictRandomTickSamples(std::uint32_t value, int speed, const Block &air,
                                                   std::span<RandomTickSample> out) const
{
    auto top = static_cast<std::int16_t>(sub_chunks_.size() - 1);
    for (; top >= 0; --top) {
        if (!sub_chunks_[top].isPaletteUniform(air)) {
            break;
        }
    }
    const auto count = static_cast<int>(static_cast<float>(top + 1) * 2.5F) * speed;
    if (count <= 0) {
        return 0;
    }
    const auto height = static_cast<std::int16_t>(16 * (top + 1));
    const auto n = std::min(static_cast<std::size_t>(count), out.size());
    for (std::size_t i = 0; i < n; ++i) {
        value = nextRandomTickValue(value);
        const auto pos = getRandomTickPos(value, height);
        const auto sub_chunk = static_cast<std::size_t>(pos.y >> 4);
        out[i].sub_chunk = sub_chunk < sub_chunks_.size() ? &sub_chunks_[sub_chunk] : nullptr;
        out[i].index = static_cast<std::uint16_t>((pos.x << 8) | (pos.z << 4) | (pos.y & 15));
    }
    return static_cast<std::uint32_t>(count);
}
