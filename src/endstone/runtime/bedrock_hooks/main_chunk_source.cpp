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

#include <iterator>
#include <unordered_map>

#include "bedrock/util/random.h"

namespace {
std::unordered_map<const MainChunkSource *, ChunkPos> cursors;
}  // namespace

std::shared_ptr<LevelChunk> MainChunkSource::getRandomChunk(Random &random)
{
    // #blameMojang - autosave picks up to 20 random chunks per tick, and each pick walks the chunk map's
    // node list to the drawn index, tens of thousands of nodes with spread players.
    // Fix: visit the chunks in turn from the last one picked.
    const auto &map = *getChunkMap();
    if (map.empty()) {
        return nullptr;
    }
    random.nextInt(static_cast<int>(map.size()));
    auto &cursor = cursors[this];
    auto it = map.find(cursor);
    it = it == map.end() ? map.begin() : std::next(it);
    if (it == map.end()) {
        it = map.begin();
    }
    cursor = it->first;
    auto chunk = it->second.lock();
    if (!chunk || chunk->getState() < ChunkState::Loaded) {
        return nullptr;
    }
    return chunk;
}
