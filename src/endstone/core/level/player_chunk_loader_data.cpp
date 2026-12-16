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

#include "endstone/core/level/player_chunk_loader_data.h"

#include <algorithm>
#include <chrono>

#include "bedrock/world/level/chunk/chunk_state.h"
#include "bedrock/world/level/chunk/chunk_view_source.h"
#include "bedrock/world/level/chunk/level_chunk.h"
#include "bedrock/world/level/dimension/dimension.h"

namespace endstone::core {

namespace {
using namespace std::chrono_literals;

constexpr std::int64_t MAX_RATE = 10'000L;
constexpr double INITIAL_ALLOCATION_FACTOR = 0.0;
constexpr double PLAYER_MAX_CHUNK_SEND_RATE = 80.0;

StaggeredRateLimiter createChunkLimiter()
{
    return StaggeredRateLimiter::builder().add(100ms, 4.0).add(500ms, 2.0).add(1'000ms, 1.25).add(3'000ms, 1.0).build();
}

double getMaxChunkSendRate()
{
    const double config_rate = PLAYER_MAX_CHUNK_SEND_RATE;

    return config_rate <= 0.0 || config_rate > static_cast<double>(MAX_RATE) ? static_cast<double>(MAX_RATE)
                                                                             : std::max(1.0, config_rate);
}
}  // namespace

PlayerChunkLoaderData::PlayerChunkLoaderData(::GridArea<std::shared_ptr<::LevelChunk>>::AddCallback add_to_queue)
    : add_to_queue_(std::move(add_to_queue)), chunk_send_limiter_(createChunkLimiter())
{
}

void PlayerChunkLoaderData::addToQueue(brstd::span<std::shared_ptr<::LevelChunk>> chunks) const
{
    add_to_queue_(chunks);
}

void PlayerChunkLoaderData::offerQueued(const ::ChunkPositionAndDimension &key,
                                        const std::weak_ptr<::LevelChunk> &chunk)
{
    Entry entry{key, chunk};
    if (findSendable(entry) && queued_.insert(key).second) {
        enqueue(std::move(entry));
    }
}

void PlayerChunkLoaderData::offerLoaded(::LevelChunk &loaded) const
{
    if (const auto source = source_.lock()) {
        if (auto chunk = source->getExistingChunk(loaded.getPosition()); chunk.get() == &loaded) {
            add_to_queue_(brstd::span<std::shared_ptr<::LevelChunk>>(&chunk, 1));
        }
    }
}

void PlayerChunkLoaderData::update(const std::shared_ptr<::ChunkViewSource> &source, const ::ChunkPos &center,
                                   std::uint32_t radius)
{
    source_ = source;
    if (center.packed == last_chunk_.packed && radius == last_send_distance_) {
        return;
    }
    last_chunk_ = center;
    last_send_distance_ = radius;
    std::erase_if(send_queue_, [&](const Entry &entry) {
        if (findSendable(entry)) {
            return false;
        }
        queued_.erase(entry.key);
        return true;
    });
    std::make_heap(send_queue_.begin(), send_queue_.end(),
                   [this](const Entry &lhs, const Entry &rhs) { return queueComparator(lhs, rhs); });
}

void PlayerChunkLoaderData::updateQueues(std::int64_t time, const SendChunk &send_chunk)
{
    chunk_send_limiter_.tick(time, getMaxChunkSendRate(), INITIAL_ALLOCATION_FACTOR);
    const auto max_sends = std::max<std::int64_t>(0, std::min<std::int64_t>(MAX_RATE, send_queue_.size()));
    const auto max_sends_this_tick = chunk_send_limiter_.takeAllocation(max_sends);
    std::vector<Entry> refused;
    for (std::int64_t sent = 0; sent < max_sends_this_tick;) {
        auto entry = pollSendable();
        if (!entry) {
            break;
        }
        const auto result = send_chunk(entry->key);
        if (result == SendResult::Sent) {
            ++sent;
            continue;
        }
        refused.push_back(std::move(*entry));
        if (result == SendResult::Stop) {
            break;
        }
    }
    for (auto &entry : refused) {
        queued_.insert(entry.key);
        enqueue(std::move(entry));
    }
}

std::int64_t PlayerChunkLoaderData::squaredDistance(const ::ChunkPos &pos) const
{
    const auto dx = static_cast<std::int64_t>(pos.x) - last_chunk_.x;
    const auto dz = static_cast<std::int64_t>(pos.z) - last_chunk_.z;
    return dx * dx + dz * dz;
}

bool PlayerChunkLoaderData::queueComparator(const Entry &lhs, const Entry &rhs) const
{
    return squaredDistance(lhs.key.pos) > squaredDistance(rhs.key.pos);
}

std::shared_ptr<::LevelChunk> PlayerChunkLoaderData::findSendable(const Entry &entry) const
{
    const auto source = source_.lock();
    auto chunk = entry.chunk.lock();
    if (!source || !chunk || source->getExistingChunk(entry.key.pos) != chunk ||
        chunk->getState() != ChunkState::Loaded) {
        return nullptr;
    }
    return chunk;
}

std::optional<PlayerChunkLoaderData::Entry> PlayerChunkLoaderData::pollSendable()
{
    const auto comparator = [this](const Entry &lhs, const Entry &rhs) {
        return queueComparator(lhs, rhs);
    };
    while (!send_queue_.empty()) {
        std::pop_heap(send_queue_.begin(), send_queue_.end(), comparator);
        auto entry = std::move(send_queue_.back());
        send_queue_.pop_back();
        queued_.erase(entry.key);
        if (findSendable(entry)) {
            return entry;
        }
    }
    return std::nullopt;
}

void PlayerChunkLoaderData::enqueue(Entry entry)
{
    send_queue_.push_back(std::move(entry));
    std::push_heap(send_queue_.begin(), send_queue_.end(),
                   [this](const Entry &lhs, const Entry &rhs) { return queueComparator(lhs, rhs); });
}

}  // namespace endstone::core
