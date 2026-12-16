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
#include <utility>
#include <vector>

#include "bedrock/network/server_network_handler.h"
#include "bedrock/network/server_network_system.h"
#include "bedrock/server/blob_cache/active_transfers_manager.h"
#include "bedrock/server/blob_cache/transfer_builder.h"
#include "bedrock/server/server_instance.h"
#include "bedrock/server/server_player.h"
#include "bedrock/world/level/chunk/chunk_view_source.h"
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

    std::vector<std::pair<float, ChunkPositionAndDimension>> sorted_chunks;
    sorted_chunks.reserve(queued_chunks_.size());
    for (auto it = queued_chunks_.begin(); it != queued_chunks_.end();) {
        const auto &key = it->first;
        if (it->second.expired() || (source_ && source_->getDimension().getDimensionId() != key.type)) {
            it = queued_chunks_.erase(it);
            continue;
        }
        const auto dx = (last_chunk_update_position_.x >> 4) - key.pos.x;
        const auto dz = (last_chunk_update_position_.z >> 4) - key.pos.z;
        sorted_chunks.emplace_back(static_cast<float>(dx * dx + dz * dz), key);
        ++it;
    }
    const auto time =
        std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
            .count();
    auto &limiter = player->getEntity().getOrAddComponent<ChunkSendLimiterComponent>().chunk_send_limiter;
    limiter.tick(time, getMaxChunkSendRate(), INITIAL_ALLOCATION_FACTOR);
    const auto max_sends =
        std::max<std::int64_t>(0, std::min<std::int64_t>(MAX_RATE, static_cast<std::int64_t>(sorted_chunks.size())));
    const auto max_sends_this_tick = limiter.takeAllocation(max_sends);
    if (max_sends_this_tick == 0) {
        return;
    }
    std::sort(sorted_chunks.begin(), sorted_chunks.end(),
              [](const auto &lhs, const auto &rhs) { return lhs.first < rhs.first; });

    std::int64_t chunks_sent = 0;
    if (use_cache) {
        for (auto it = sorted_chunks.begin();; ++it) {
            auto *tracker = client_cache_->getTrackerFor(owner_);
            if (!tracker || tracker->transfers_.size() > tracker->max_concurrent_transfers_) {
                break;
            }
            ClientBlobCache::Server::TransferBuilder builder(tracker->cache_, tracker->owner_);
            if (it == sorted_chunks.end()) {
                break;
            }
            if (_sendQueuedChunk(it->second, &builder)) {
                if (const auto queued = queued_chunks_.find(it->second); queued != queued_chunks_.end()) {
                    queued_chunks_.erase(queued);
                }
                ++chunks_sent;
            }
            if (chunks_sent >= max_sends_this_tick) {
                break;
            }
        }
        return;
    }
    for (auto it = sorted_chunks.begin(); it != sorted_chunks.end() && chunks_sent < max_sends_this_tick; ++it) {
        if (_sendQueuedChunk(it->second, nullptr)) {
            if (const auto queued = queued_chunks_.find(it->second); queued != queued_chunks_.end()) {
                queued_chunks_.erase(queued);
            }
            ++chunks_sent;
        }
    }
}
