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

#include "bedrock/world/level/chunk/main_chunk_source.h"

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <memory>
#include <tuple>
#include <unordered_map>

#include <boost/unordered/unordered_flat_map.hpp>

#include "bedrock/util/random.h"
#include "bedrock/world/level/dimension/dimension.h"
#include "endstone/runtime/hook.h"

namespace {
constexpr int MaxEmptyBucketsPerPick = 20;

struct BucketCursor {
    std::size_t bucket = 0;
    std::size_t offset = 0;
};
std::unordered_map<const MainChunkSource *, BucketCursor> cursors;
boost::unordered_flat_map<const MainChunkSource *, boost::unordered_flat_map<std::int64_t, std::weak_ptr<LevelChunk>>>
    full_chunks;
}  // namespace

std::shared_ptr<LevelChunk> MainChunkSource::getExistingChunk(const ChunkPos &cp)
{
    auto &chunks = full_chunks[this];
    if (const auto it = chunks.find(cp.packed); it != chunks.end()) {
        if (auto chunk = it->second.lock()) {
            return chunk;
        }
    }
    auto chunk = ENDSTONE_HOOK_CALL_ORIGINAL(&MainChunkSource::getExistingChunk, this, cp);
    if (chunk) {
        chunks.insert_or_assign(cp.packed, chunk);
    }
    return chunk;
}

void MainChunkSource::onChunkDiscarded(LevelChunk &lc)
{
    auto &chunks = full_chunks[static_cast<MainChunkSource *>(&lc.getDimension().getChunkSource())];
    if (const auto it = chunks.find(lc.getPosition().packed); it != chunks.end() && it->second.expired()) {
        chunks.erase(it);
    }
}

std::shared_ptr<LevelChunk> MainChunkSource::getRandomChunk(Random &random)
{
    // #blameMojang - autosave picks up to 20 random chunks per tick, and each pick walks the chunk map's
    // node list to the drawn index, tens of thousands of nodes with spread players.
    // Fix: visit the chunks in turn, bucket by bucket.
    const auto &map = *getChunkMap();
    if (map.empty()) {
        return nullptr;
    }
    // Draw as vanilla does so the level's random sequence stays the same.
    std::ignore = random.nextInt(static_cast<int>(map.size()));
    auto &cursor = cursors[this];
    auto buckets_scanned = 0;
    while (cursor.bucket >= map.bucket_count() || cursor.offset >= map.bucket_size(cursor.bucket)) {
        if (++buckets_scanned > MaxEmptyBucketsPerPick) {
            return nullptr;
        }
        cursor.bucket = (cursor.bucket + 1) % map.bucket_count();
        cursor.offset = 0;
    }
    const auto it = std::next(map.begin(cursor.bucket), cursor.offset);
    ++cursor.offset;
    auto chunk = it->second.lock();
    if (!chunk || chunk->getState() < ChunkState::Loaded) {
        return nullptr;
    }
    return chunk;
}
