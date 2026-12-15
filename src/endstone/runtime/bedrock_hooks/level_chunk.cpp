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

void warmRandomTicks(const LevelChunk &chunk)
{
    auto &level = chunk.getLevel();
    const auto speed = level.getGameRules().getInt(GameRuleId(GameRules::RANDOM_TICK_SPEED));
    const auto *air = getAir(*level.getBlockTypeRegistry());
    if (!air) {
        return;
    }

    const auto value = getRandValue().load(std::memory_order_relaxed);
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

void LevelChunk::tickImpl(BlockSource &tick_region, const Tick &tick, std::function<void()> spawner_callback)
{
    ENDSTONE_HOOK_CALL_ORIGINAL(&LevelChunk::tickImpl, this, tick_region, tick,
                                std::function<void()>([this, &spawner_callback] {
                                    if (spawner_callback) {
                                        spawner_callback();
                                    }
                                    warmRandomTicks(*this);
                                }));
}
