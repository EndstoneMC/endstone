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

#include "bedrock/world/level/block_source.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>

#include "bedrock/world/level/chunk/chunk_source.h"
#include "bedrock/world/level/chunk/level_chunk.h"
#include "bedrock/world/level/dimension/dimension.h"
#include "endstone/runtime/hook.h"

namespace {
constexpr std::size_t ChunksPerSide = 32;

struct alignas(64) RecentChunk {
    std::int64_t pos = 0;
    std::uintptr_t source = 0;
    LevelChunk *chunk = nullptr;
    std::weak_ptr<LevelChunk> alive;
};
using RecentChunks = std::array<RecentChunk, ChunksPerSide * ChunksPerSide>;
[[gnu::tls_model("initial-exec")]]
constinit thread_local RecentChunks *recent_chunks = nullptr;

[[gnu::noinline]] void createRecentChunks()
{
    // Owns the table until the thread ends. Reading it through a plain pointer skips the initialization check.
    thread_local const auto owner = std::make_unique<RecentChunks>();
    recent_chunks = owner.get();
}
}  // namespace

LevelChunk *BlockSource::getChunk(const ChunkPos &pos) const
{
    // #blameMojang - a block source remembers only the last chunk it used, so blocks and actors ticking around
    // spread players go back to the chunk map and its reference counts almost every time.
    // Fix: remember the main chunk source's recent chunks, checked for expiry as BDS checks the last one.
    if (&dimension_.getChunkSource() != &chunk_source_) {
        return ENDSTONE_HOOK_CALL_ORIGINAL_NAME(
            static_cast<LevelChunk *(BlockSource::*)(const ChunkPos &) const>(&BlockSource::getChunk),
            "_ZNK11BlockSource8getChunkERK8ChunkPos", this, pos);
    }
    const auto source = reinterpret_cast<std::uintptr_t>(&chunk_source_) | (allow_unpopulated_chunks_ ? 1U : 0U);
    if (recent_chunks == nullptr) [[unlikely]] {
        createRecentChunks();
    }
    auto &recent = (*recent_chunks)[(pos.x & (ChunksPerSide - 1)) * ChunksPerSide + (pos.z & (ChunksPerSide - 1))];
    if (recent.pos == pos.packed && recent.source == source && !recent.alive.expired()) {
        return recent.chunk;
    }
    const auto chunk = chunk_source_.getExistingChunk(pos);
    if (!chunk || chunk->getState() < (allow_unpopulated_chunks_ ? ChunkState::Generated : ChunkState::Loaded)) {
        return nullptr;
    }
    recent = {pos.packed, source, chunk.get(), chunk};
    return recent.chunk;
}
