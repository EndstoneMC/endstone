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

#include <xmmintrin.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <span>

#include "bedrock/symbol.h"
#include "bedrock/world/level/block/bedrock_block_names.h"
#include "bedrock/world/level/block/block.h"
#include "bedrock/world/level/block/registry/block_type_registry.h"
#include "bedrock/world/level/level.h"
#include "endstone/core/entity/activation_range.h"
#include "endstone/runtime/hook.h"

namespace {
constexpr std::size_t MaxWarmedSamples = 256;
constexpr float RandomTicksPerSubChunk = 2.5F;

struct RandomTickSample {
    const SubChunk *sub_chunk;
    std::uint16_t index;
};

std::uint32_t nextRandomTickValue(std::uint32_t value)
{
    return value * 3 + 0x3C6EF35F;
}

ChunkBlockPos getRandomTickPos(std::uint32_t value, std::int16_t height)
{
    const auto shifted = std::abs(static_cast<long>(value) >> 2);  // NOLINT(*-runtime-int)
    return {
        static_cast<std::uint8_t>(shifted & 15),
        static_cast<std::uint8_t>((shifted >> 8) & 15),
        static_cast<std::uint16_t>(static_cast<std::int16_t>(shifted >> 16) % height),
    };
}

std::uint32_t predictRandomTickSamples(const LevelChunk &chunk, std::uint32_t value, int speed, const Block &air,
                                       std::span<RandomTickSample> out)
{
    const auto sub_chunks = chunk.getAllSubChunks();
    auto top = static_cast<std::int16_t>(sub_chunks.size() - 1);
    for (; top >= 0; --top) {
        if (!sub_chunks[top].isPaletteUniform(air)) {
            break;
        }
    }
    const auto count = static_cast<int>(static_cast<float>(top + 1) * RandomTicksPerSubChunk) * speed;
    if (count <= 0) {
        return 0;
    }
    const auto height = static_cast<std::int16_t>(16 * (top + 1));
    const auto n = std::min(static_cast<std::size_t>(count), out.size());
    for (std::size_t i = 0; i < n; ++i) {
        value = nextRandomTickValue(value);
        const auto pos = getRandomTickPos(value, height);
        const auto sub_chunk = static_cast<std::size_t>(pos.y >> 4);
        out[i].sub_chunk = sub_chunk < sub_chunks.size() ? &sub_chunks[sub_chunk] : nullptr;
        out[i].index = static_cast<std::uint16_t>((pos.x << 8) | (pos.z << 4) | (pos.y & 15));
    }
    return static_cast<std::uint32_t>(n);
}

std::atomic<std::uint32_t> &getRandValue()
{
    static auto *value = BEDROCK_VAR(std::atomic<std::uint32_t> *, "LevelChunkConstants::RANDVALUE");
    return *value;
}

const Block *findAir(const BlockTypeRegistry &registry)
{
    const Block *result = nullptr;
    registry.forEachBlockType([&result](const BlockType &block_type) {
        if (block_type.getName() == BedrockBlockNames::Air) {
            result = &block_type.getDefaultState();
        }
        return result == nullptr;
    });
    return result;
}

const Block *getAir(const BlockTypeRegistry &registry)
{
    static const Block *air = findAir(registry);
    return air;
}

void warmRandomTicks(const LevelChunk &chunk)
{
    auto &level = chunk.getLevel();
    const auto speed = level.getGameRules().getInt(GameRuleId(GameRules::RANDOM_TICK_SPEED));
    const auto *air = getAir(*level.getBlockTypeRegistry());
    if (!air) {
        return;
    }

    const auto value = getRandValue().load(std::memory_order_relaxed);
    std::array<RandomTickSample, MaxWarmedSamples> samples;
    const auto n = predictRandomTickSamples(chunk, value, speed, *air, samples);

    for (std::size_t k = 0; k < n; ++k) {
        if (samples[k].sub_chunk) {
            _mm_prefetch(reinterpret_cast<const char *>(&samples[k].sub_chunk->blocks_read_ptr_[0]), _MM_HINT_T0);
        }
    }

    for (std::size_t k = 0; k < n; ++k) {
        if (samples[k].sub_chunk && samples[k].sub_chunk->blocks_read_ptr_[0]) {
            _mm_prefetch(reinterpret_cast<const char *>(samples[k].sub_chunk->blocks_read_ptr_[0]), _MM_HINT_T0);
        }
        else {
            samples[k].sub_chunk = nullptr;
        }
    }

    std::array<const Block *, MaxWarmedSamples> blocks;
    for (std::size_t k = 0; k < n; ++k) {
        blocks[k] = samples[k].sub_chunk ? &samples[k].sub_chunk->getBlock(samples[k].index) : nullptr;
    }

    for (std::size_t k = 0; k < n; ++k) {
        if (blocks[k]) {
            _mm_prefetch(reinterpret_cast<const char *>(&blocks[k]->getBlockType().getEventManager()), _MM_HINT_T0);
        }
    }
}
}  // namespace

void LevelChunk::tickImpl(BlockSource &tick_region, const Tick &tick, std::function<void()> spawner_callback)
{
    ENDSTONE_HOOK_CALL_ORIGINAL(&LevelChunk::tickImpl, this, tick_region, tick,
                                std::function<void()>([this, &spawner_callback] {
                                    if (spawner_callback) {
                                        spawner_callback();
                                    }
                                    warmRandomTicks(*this);
                                }));
    endstone::core::ActivationRange::tickChunkEntities(*this, entities_);
}
