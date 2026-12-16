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

#include "bedrock/server/network_chunk_publisher.h"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <unordered_set>
#include <utility>
#include <vector>

#include "bedrock/network/server_network_handler.h"
#include "bedrock/network/server_network_system.h"
#include "bedrock/server/blob_cache/active_transfers_manager.h"
#include "bedrock/server/blob_cache/transfer_builder.h"
#include "bedrock/server/server_instance.h"
#include "bedrock/server/server_player.h"
#include "bedrock/world/level/chunk/chunk_view_source.h"
#include "bedrock/world/level/chunk/level_chunk.h"
#include "bedrock/world/level/chunk/level_chunk_event_manager.h"
#include "bedrock/world/level/dimension/dimension.h"
#include "bedrock/world/level/level_interface.h"
#include "endstone/core/server.h"
#include "endstone/core/util/staggered_rate_limiter.h"
#include "endstone/runtime/hook.h"

namespace {
using endstone::core::StaggeredRateLimiter;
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

struct ChunkSendLimiterComponent {
    StaggeredRateLimiter chunk_send_limiter = createChunkLimiter();
};

using AddCallback = GridArea<std::shared_ptr<LevelChunk>>::AddCallback;

std::shared_ptr<LevelChunk> findSendable(ChunkSource &source, const ChunkPos &pos,
                                         const std::weak_ptr<LevelChunk> &weak)
{
    auto chunk = weak.lock();
    if (!chunk || source.getExistingChunk(pos) != chunk || chunk->getState() != ChunkState::Loaded) {
        return nullptr;
    }
    return chunk;
}

class ChunkSendQueue {
public:
    struct Entry {
        std::int64_t distance;
        ChunkPositionAndDimension key;
        std::weak_ptr<LevelChunk> chunk;
    };

    explicit ChunkSendQueue(AddCallback add_to_queue) : add_to_queue_(std::move(add_to_queue)) {}

    void offer(brstd::span<std::shared_ptr<LevelChunk>> chunks)
    {
        for (const auto &chunk : chunks) {
            if (!chunk || chunk->getState() != ChunkState::Loaded) {
                continue;
            }
            const ChunkPositionAndDimension key{chunk->getPosition(), chunk->getDimension().getDimensionId(), false};
            if (pending_.insert(key).second) {
                push({squaredDistance(key.pos), key, chunk});
            }
        }
    }

    void requeue(Entry entry)
    {
        pending_.insert(entry.key);
        push(std::move(entry));
    }

    std::optional<Entry> popSendable(ChunkSource &source)
    {
        while (!heap_.empty()) {
            std::pop_heap(heap_.begin(), heap_.end(), Farther{});
            auto entry = std::move(heap_.back());
            heap_.pop_back();
            pending_.erase(entry.key);
            if (findSendable(source, entry.key.pos, entry.chunk)) {
                return entry;
            }
        }
        return std::nullopt;
    }

    void offerLoaded(LevelChunk &loaded)
    {
        if (const auto source = source_.lock()) {
            if (auto chunk = source->getExistingChunk(loaded.getPosition()); chunk.get() == &loaded) {
                offer(brstd::span<std::shared_ptr<LevelChunk>>(&chunk, 1));
            }
        }
    }

    void moveView(const std::shared_ptr<ChunkViewSource> &source, const ChunkPos &center, std::uint32_t radius)
    {
        source_ = source;
        if (center.packed == center_.packed && radius == radius_) {
            return;
        }
        center_ = center;
        radius_ = radius;
        std::erase_if(heap_, [&](const Entry &entry) {
            if (findSendable(*source, entry.key.pos, entry.chunk)) {
                return false;
            }
            pending_.erase(entry.key);
            return true;
        });
        for (auto &entry : heap_) {
            entry.distance = squaredDistance(entry.key.pos);
        }
        std::make_heap(heap_.begin(), heap_.end(), Farther{});
    }

    [[nodiscard]] std::size_t size() const { return heap_.size(); }

private:
    struct Farther {
        bool operator()(const Entry &a, const Entry &b) const { return a.distance > b.distance; }
    };

    void push(Entry entry)
    {
        heap_.push_back(std::move(entry));
        std::push_heap(heap_.begin(), heap_.end(), Farther{});
    }

    [[nodiscard]] std::int64_t squaredDistance(const ChunkPos &pos) const
    {
        const auto dx = static_cast<std::int64_t>(pos.x) - center_.x;
        const auto dz = static_cast<std::int64_t>(pos.z) - center_.z;
        return dx * dx + dz * dz;
    }

    AddCallback add_to_queue_;
    std::weak_ptr<ChunkViewSource> source_;
    ChunkPos center_;
    std::uint32_t radius_ = 0;
    std::vector<Entry> heap_;
    std::unordered_set<ChunkPositionAndDimension> pending_;
};

class ChunkSendQueueOffer {
public:
    explicit ChunkSendQueueOffer(std::shared_ptr<ChunkSendQueue> send_queue) : send_queue_(std::move(send_queue)) {}

    void operator()(brstd::span<std::shared_ptr<LevelChunk>> chunks) const { send_queue_->offer(chunks); }

    [[nodiscard]] const std::shared_ptr<ChunkSendQueue> &sendQueue() const { return send_queue_; }

private:
    std::shared_ptr<ChunkSendQueue> send_queue_;
};

std::vector<std::weak_ptr<ChunkSendQueue>> send_queues;

std::shared_ptr<ChunkSendQueue> getSendQueue(NetworkChunkPublisher &publisher)
{
    if (const auto *offer = publisher.add_callback_.target<ChunkSendQueueOffer>()) {
        return offer->sendQueue();
    }
    auto send_queue = std::make_shared<ChunkSendQueue>(std::move(publisher.add_callback_));
    publisher.add_callback_ = ChunkSendQueueOffer(send_queue);
    send_queues.push_back(send_queue);
    return send_queue;
}
}  // namespace

void NetworkChunkPublisher::sendQueuedChunks()
{
    if (!source_) {
        return;
    }
    if (level_.isClientSide()) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&NetworkChunkPublisher::sendQueuedChunks, this);
        return;
    }
    if (network_ && !network_->getPeerForUser(owner_)) {
        return;
    }
    auto *player = endstone::core::EndstoneServer::getInstance()
                       .getServer()
                       .getMinecraft()
                       ->getServerNetworkHandler()
                       ->getServerPlayer(owner_, sub_client_id_);
    if (!player) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&NetworkChunkPublisher::sendQueuedChunks, this);
        return;
    }
    const bool use_cache = client_cache_->isCacheEnabledFor(owner_);

    if (!add_callback_) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&NetworkChunkPublisher::sendQueuedChunks, this);
        return;
    }
    static const auto on_chunk_loaded = level_.getLevelChunkEventManager()->getOnChunkLoadedConnector().connect(
        [](ChunkSource &, LevelChunk &lc, int) {
            std::erase_if(send_queues, [&](const auto &weak) {
                const auto send_queue = weak.lock();
                if (send_queue) {
                    send_queue->offerLoaded(lc);
                }
                return !send_queue;
            });
        },
        Bedrock::PubSub::ConnectPosition::AtBack, nullptr);

    const auto send_queue = getSendQueue(*this);
    for (auto &entry : queued_chunks_) {
        if (auto chunk = entry.second.lock()) {
            send_queue->offer(brstd::span<std::shared_ptr<LevelChunk>>(&chunk, 1));
        }
    }
    queued_chunks_.clear();
    send_queue->moveView(source_, ChunkPos(last_chunk_update_position_), last_chunk_update_radius_);

    const auto time =
        std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
            .count();
    auto &limiter = player->getEntity().getOrAddComponent<ChunkSendLimiterComponent>().chunk_send_limiter;
    limiter.tick(time, getMaxChunkSendRate(), INITIAL_ALLOCATION_FACTOR);
    const auto max_sends =
        std::max<std::int64_t>(0, std::min<std::int64_t>(MAX_RATE, static_cast<std::int64_t>(send_queue->size())));
    const auto max_sends_this_tick = limiter.takeAllocation(max_sends);
    if (max_sends_this_tick == 0) {
        return;
    }

    std::int64_t chunks_sent = 0;
    std::vector<ChunkSendQueue::Entry> refused;
    if (use_cache) {
        while (chunks_sent < max_sends_this_tick) {
            auto *tracker = client_cache_->getTrackerFor(owner_);
            if (!tracker || tracker->transfers_.size() > tracker->max_concurrent_transfers_) {
                break;
            }
            ClientBlobCache::Server::TransferBuilder builder(tracker->cache_, tracker->owner_);
            auto entry = send_queue->popSendable(*source_);
            if (!entry) {
                break;
            }
            if (_sendQueuedChunk(entry->key, &builder)) {
                ++chunks_sent;
            }
            else {
                refused.push_back(std::move(*entry));
            }
        }
    }
    else {
        while (chunks_sent < max_sends_this_tick) {
            auto entry = send_queue->popSendable(*source_);
            if (!entry) {
                break;
            }
            if (_sendQueuedChunk(entry->key, nullptr)) {
                ++chunks_sent;
            }
            else {
                refused.push_back(std::move(*entry));
            }
        }
    }
    for (auto &entry : refused) {
        send_queue->requeue(std::move(entry));
    }
}
