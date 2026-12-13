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

#include "bedrock/util/random.h"

std::shared_ptr<LevelChunk> MainChunkSource::getRandomChunk(Random &random)
{
    // #blameMojang - autosave picks up to 20 random chunks per tick, and each pick walks the chunk map's
    // node list to the drawn index, tens of thousands of nodes with spread players.
    // Fix: start from the bucket the drawn index falls in.
    const auto &map = *getChunkMap();
    if (map.empty()) {
        return nullptr;
    }
    const auto index = static_cast<std::size_t>(random.nextInt(static_cast<int>(map.size())));
    auto bucket = index % map.bucket_count();
    while (map.bucket_size(bucket) == 0) {
        bucket = (bucket + 1) % map.bucket_count();
    }
    const auto it = std::next(map.begin(bucket), (index / map.bucket_count()) % map.bucket_size(bucket));
    auto chunk = it->second.lock();
    if (!chunk || chunk->getState() < ChunkState::Loaded) {
        return nullptr;
    }
    return chunk;
}
