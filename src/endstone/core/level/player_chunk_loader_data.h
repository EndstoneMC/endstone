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

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <unordered_set>
#include <vector>

#include "bedrock/forward.h"
#include "bedrock/platform/brstd/span.h"
#include "bedrock/server/network_chunk_publisher.h"
#include "bedrock/world/level/chunk_pos.h"
#include "endstone/core/util/staggered_rate_limiter.h"

namespace endstone::core {

class PlayerChunkLoaderData {
public:
    enum class SendResult {
        Sent,
        Refused,
        Stop,
    };
    using SendChunk = std::function<SendResult(const ::ChunkPositionAndDimension &)>;

    explicit PlayerChunkLoaderData(::GridArea<std::shared_ptr<::LevelChunk>>::AddCallback add_to_queue);
    PlayerChunkLoaderData(const PlayerChunkLoaderData &) = delete;
    PlayerChunkLoaderData &operator=(const PlayerChunkLoaderData &) = delete;

    void addToQueue(brstd::span<std::shared_ptr<::LevelChunk>> chunks) const;
    void offerQueued(const ::ChunkPositionAndDimension &key, const std::weak_ptr<::LevelChunk> &chunk);
    void offerLoaded(::LevelChunk &loaded) const;
    void update(const std::shared_ptr<::ChunkViewSource> &source, const ::ChunkPos &center, std::uint32_t radius);
    void updateQueues(std::int64_t time, const SendChunk &send_chunk);

private:
    struct Entry {
        ::ChunkPositionAndDimension key;
        std::weak_ptr<::LevelChunk> chunk;
    };

    [[nodiscard]] std::int64_t squaredDistance(const ::ChunkPos &pos) const;
    [[nodiscard]] bool queueComparator(const Entry &lhs, const Entry &rhs) const;
    [[nodiscard]] std::shared_ptr<::LevelChunk> findSendable(const Entry &entry) const;
    std::optional<Entry> pollSendable();
    void enqueue(Entry entry);

    ::GridArea<std::shared_ptr<::LevelChunk>>::AddCallback add_to_queue_;
    std::weak_ptr<::ChunkViewSource> source_;
    ::ChunkPos last_chunk_;
    std::uint32_t last_send_distance_ = 0;
    StaggeredRateLimiter chunk_send_limiter_;
    std::vector<Entry> send_queue_;
    std::unordered_set<::ChunkPositionAndDimension> queued_;
};

}  // namespace endstone::core
