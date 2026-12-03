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

#include "bedrock/world/level/levelgen/blending/chunk_blender_factory.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <mutex>
#include <shared_mutex>
#include <utility>
#include <vector>

#include "endstone/core/util/recency_table.h"
#include "endstone/runtime/hook.h"

namespace {
constexpr std::size_t MaxBlenders = 32768;
constexpr std::size_t TrimmedBlenders = MaxBlenders - MaxBlenders / 8;
endstone::core::RecencyTable<18> recency;
std::atomic_flag trimming;
}  // namespace

std::shared_ptr<ChunkBlender> ChunkBlenderFactory::getOrCreateChunkBlender(const ChunkPos &cp)
{
    // #blameMojang - BDS keeps a ~6 KB blender for every chunk position the generator asks about and wipes them all
    // at 10,000, so spread players rebuild most of them right after each wipe; with the cap raised it never shrinks.
    // Fix: past MaxBlenders, drop the least recently used blenders instead.
    auto blender = ENDSTONE_HOOK_CALL_ORIGINAL(&ChunkBlenderFactory::getOrCreateChunkBlender, this, cp);
    recency.touch(std::hash<ChunkPos>{}(cp));
    thread_local std::uint32_t calls = 0;
    if (++calls % 64 == 0 && !trimming.test_and_set(std::memory_order_acquire)) {
        trimBlenders();
        trimming.clear(std::memory_order_release);
    }
    return blender;
}

void ChunkBlenderFactory::trimBlenders()
{
    std::vector<ChunkPos> keys;
    {
        std::shared_lock lock(mutex_);
        if (blenders_.size() <= MaxBlenders) {
            return;
        }
        keys.reserve(blenders_.size());
        for (const auto &entry : blenders_) {
            keys.push_back(entry.first);
        }
    }
    recency.keepOldest(keys, keys.size() - TrimmedBlenders);

    std::vector<decltype(blenders_)::node_type> evicted;
    evicted.reserve(keys.size());
    {
        std::unique_lock lock(mutex_);
        for (const auto &cp : keys) {
            if (auto node = blenders_.extract(cp)) {
                evicted.push_back(std::move(node));
            }
        }
    }
}
