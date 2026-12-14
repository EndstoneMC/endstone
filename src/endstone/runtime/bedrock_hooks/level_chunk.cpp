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

#include <array>
#include <atomic>
#include <cstdint>
#include <functional>

#include "bedrock/symbol.h"
#include "bedrock/world/level/block/bedrock_block_names.h"
#include "bedrock/world/level/block/block.h"
#include "bedrock/world/level/block/registry/block_type_registry.h"
#include "bedrock/world/level/level.h"
#include "endstone/runtime/hook.h"

#ifdef ENDSTONE_VERIFY_RANDOM_TICKS
#include <chrono>
#include <vector>

#include "endstone/core/server.h"
#endif

namespace {
constexpr std::size_t MaxWarmedSamples = 256;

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

#ifdef ENDSTONE_VERIFY_RANDOM_TICKS
struct RandomTickCheck {
    const LevelChunk *chunk = nullptr;
    std::uint32_t value = 0;
    std::uint32_t steps = 0;
    std::vector<LevelChunk::RandomTickSample> samples[2];
    std::vector<BlockPos> ticked;
};

struct RandomTickStats {
    std::uint64_t chunks = 0;
    std::uint64_t lightning = 0;
    std::uint64_t stream_mismatches = 0;
    std::uint64_t ticked = 0;
    std::uint64_t position_mismatches = 0;
    std::chrono::steady_clock::time_point last_report = std::chrono::steady_clock::now();
};

thread_local RandomTickCheck check;
RandomTickStats stats;

void prepareCheck(const LevelChunk &chunk, std::uint32_t value, int speed, const Block &air)
{
    check.chunk = &chunk;
    check.value = value;
    check.ticked.clear();
    check.steps = chunk.predictRandomTickSamples(value, speed, air, {});
    for (int i = 0; i < 2; ++i) {
        check.samples[i].resize(check.steps);
        chunk.predictRandomTickSamples(value, speed, air, check.samples[i]);
        value = LevelChunk::nextRandomTickValue(value);
    }
}

void finishCheck(const LevelChunk &chunk)
{
    if (check.chunk != &chunk) {
        return;
    }
    check.chunk = nullptr;
    auto &logger = endstone::core::EndstoneServer::getInstance().getLogger();
    auto expected = check.value;
    for (std::uint32_t i = 0; i < check.steps; ++i) {
        expected = LevelChunk::nextRandomTickValue(expected);
    }
    const auto actual = getRandValue().load(std::memory_order_relaxed);
    ++stats.chunks;
    int stream = 0;
    if (actual == LevelChunk::nextRandomTickValue(expected)) {
        stream = 1;
        ++stats.lightning;
    }
    else if (actual != expected) {
        if (++stats.stream_mismatches <= 20) {
            logger.warning("Random tick stream mismatch at chunk ({}, {}): {} steps from {:#x}, got {:#x}",
                           chunk.getPosition().x, chunk.getPosition().z, check.steps, check.value, actual);
        }
    }

    const auto sub_chunks = chunk.getAllSubChunks();
    const auto &min = chunk.getMin();
    const auto &samples = check.samples[stream];
    std::size_t cursor = 0;
    for (const auto &pos : check.ticked) {
        ++stats.ticked;
        const auto y = pos.y - min.y;
        const auto *sub_chunk = (y >> 4) < static_cast<int>(sub_chunks.size()) ? &sub_chunks[y >> 4] : nullptr;
        const auto index = static_cast<std::uint16_t>(((pos.x - min.x) << 8) | ((pos.z - min.z) << 4) | (y & 15));
        while (cursor < samples.size() && (samples[cursor].sub_chunk != sub_chunk || samples[cursor].index != index)) {
            ++cursor;
        }
        if (cursor == samples.size()) {
            if (++stats.position_mismatches <= 20) {
                logger.warning("Random tick position mismatch at chunk ({}, {}): ({}, {}, {}) is no predicted sample",
                               chunk.getPosition().x, chunk.getPosition().z, pos.x, pos.y, pos.z);
            }
            break;
        }
        ++cursor;
    }

    const auto now = std::chrono::steady_clock::now();
    if (now - stats.last_report >= std::chrono::minutes(1)) {
        stats.last_report = now;
        logger.info("Random tick verify: chunks={} lightning={} stream_mismatches={} ticked={} position_mismatches={}",
                    stats.chunks, stats.lightning, stats.stream_mismatches, stats.ticked, stats.position_mismatches);
    }
}
#endif

void warmRandomTicks(const LevelChunk &chunk)
{
    auto &level = chunk.getLevel();
    const auto speed = level.getGameRules().getInt(GameRuleId(GameRules::RANDOM_TICK_SPEED));
    const auto *air = getAir(*level.getBlockTypeRegistry());
    if (!air) {
        return;
    }

    const auto value = getRandValue().load(std::memory_order_relaxed);
#ifdef ENDSTONE_VERIFY_RANDOM_TICKS
    prepareCheck(chunk, value, speed, *air);
#endif
    std::array<LevelChunk::RandomTickSample, MaxWarmedSamples> samples;
    const auto n = std::min<std::size_t>(chunk.predictRandomTickSamples(value, speed, *air, samples), samples.size());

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

#ifdef ENDSTONE_VERIFY_RANDOM_TICKS
void verifyRandomTickPos(const BlockPos &pos)
{
    if (check.chunk) {
        check.ticked.push_back(pos);
    }
}
#endif

void LevelChunk::tickImpl(BlockSource &tick_region, const Tick &tick, std::function<void()> spawner_callback)
{
    ENDSTONE_HOOK_CALL_ORIGINAL(&LevelChunk::tickImpl, this, tick_region, tick,
                                std::function<void()>([this, &spawner_callback] {
                                    if (spawner_callback) {
                                        spawner_callback();
                                    }
                                    warmRandomTicks(*this);
                                }));
#ifdef ENDSTONE_VERIFY_RANDOM_TICKS
    finishCheck(*this);
#endif
}
