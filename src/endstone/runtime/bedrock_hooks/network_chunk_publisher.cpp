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
#include <memory>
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
#include "bedrock/world/level/level_interface.h"
#include "endstone/core/level/player_chunk_loader_data.h"
#include "endstone/core/server.h"
#include "endstone/runtime/hook.h"

namespace {
using endstone::core::PlayerChunkLoaderData;

class ChunkSendQueueOffer {
public:
    explicit ChunkSendQueueOffer(std::shared_ptr<PlayerChunkLoaderData> data) : data_(std::move(data)) {}

    void operator()(brstd::span<std::shared_ptr<LevelChunk>> chunks) const { data_->offer(chunks); }

    [[nodiscard]] const std::shared_ptr<PlayerChunkLoaderData> &data() const { return data_; }

private:
    std::shared_ptr<PlayerChunkLoaderData> data_;
};

std::vector<std::weak_ptr<PlayerChunkLoaderData>> loader_data_list;

std::shared_ptr<PlayerChunkLoaderData> getLoaderData(NetworkChunkPublisher &publisher)
{
    if (const auto *offer = publisher.add_callback_.target<ChunkSendQueueOffer>()) {
        return offer->data();
    }
    auto data = std::make_shared<PlayerChunkLoaderData>();
    publisher.add_callback_ = ChunkSendQueueOffer(data);
    loader_data_list.push_back(data);
    return data;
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
    if (!player || !add_callback_) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&NetworkChunkPublisher::sendQueuedChunks, this);
        return;
    }
    static const auto on_chunk_loaded = level_.getLevelChunkEventManager()->getOnChunkLoadedConnector().connect(
        [](ChunkSource &, LevelChunk &lc, int) {
            std::erase_if(loader_data_list, [&](const auto &weak) {
                const auto data = weak.lock();
                if (data) {
                    data->offerLoaded(lc);
                }
                return !data;
            });
        },
        Bedrock::PubSub::ConnectPosition::AtBack, nullptr);
    const bool use_cache = client_cache_->isCacheEnabledFor(owner_);

    const auto data = getLoaderData(*this);
    for (auto &entry : queued_chunks_) {
        if (auto chunk = entry.second.lock()) {
            data->offer(brstd::span<std::shared_ptr<LevelChunk>>(&chunk, 1));
        }
    }
    queued_chunks_.clear();
    data->update(source_, ChunkPos(last_chunk_update_position_), last_chunk_update_radius_);

    const auto time =
        std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
            .count();
    data->updateQueues(time, [&](const ChunkPositionAndDimension &key) {
        if (!use_cache) {
            return _sendQueuedChunk(key, nullptr) ? PlayerChunkLoaderData::SendResult::Sent
                                                  : PlayerChunkLoaderData::SendResult::Refused;
        }
        auto *tracker = client_cache_->getTrackerFor(owner_);
        if (!tracker || tracker->transfers_.size() > tracker->max_concurrent_transfers_) {
            return PlayerChunkLoaderData::SendResult::Stop;
        }
        ClientBlobCache::Server::TransferBuilder builder(tracker->cache_, tracker->owner_);
        return _sendQueuedChunk(key, &builder) ? PlayerChunkLoaderData::SendResult::Sent
                                               : PlayerChunkLoaderData::SendResult::Refused;
    });
}
