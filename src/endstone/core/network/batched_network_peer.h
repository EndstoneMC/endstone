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

#include <array>
#include <chrono>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

#include "bedrock/common_types.h"
#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/network/batched_network_peer.h"
#include "bedrock/network/network_identifier.h"
#include "bedrock/shared_constants.h"
#include "endstone/core/network/intervalled_counter.h"

namespace endstone::core {

class EndstoneCompressedNetworkPeer;
class EndstonePlayer;

class EndstoneBatchedNetworkPeer : public ::BatchedNetworkPeer {
public:
    EndstoneBatchedNetworkPeer(NetworkIdentifier id, std::shared_ptr<EndstoneCompressedNetworkPeer> peer,
                               std::shared_ptr<::BatchedNetworkPeer> async_peer);
    [[nodiscard]] static EndstoneBatchedNetworkPeer *from(::BatchedNetworkPeer *peer);

    void sendPacket(const std::string &data, Reliability reliability, Compressibility compressible) override;
    [[nodiscard]] NetworkStatus getNetworkStatus() const override;
    void update() override;
    void flush(std::function<void()> &&callback) override;
    [[nodiscard]] bool isLoginFinished() const { return login_finished_; }

protected:
    DataStatus _receivePacket(std::string &out_data, const PacketRecvTimepointPtr &timepoint_ptr) override;

private:
    void writePacket(std::string_view data, Compressibility compressible);
    [[nodiscard]] DataStatus readPacket(std::string &out_data, const PacketRecvTimepointPtr &timepoint_ptr);
    [[nodiscard]] ::BatchedNetworkPeer &batchingPeer();
    [[nodiscard]] EndstonePlayer *getPlayer(SubClientId sub_id);
    [[nodiscard]] bool isAllowed(std::optional<std::uint32_t> raw_header);
    void killForPacketSpam(const std::string &packet, SubClientId sub_id);
    void disconnect(const std::string &message);

    static const void *vtable_;
    NetworkIdentifier id_;
    std::shared_ptr<::BatchedNetworkPeer> async_peer_;
    std::weak_ptr<EndstoneCompressedNetworkPeer> compressed_peer_;
    std::array<WeakEntityRef, SharedConstants::NetworkMaxSubClients> players_;
    std::chrono::steady_clock::time_point created_ = std::chrono::steady_clock::now();
    bool login_finished_ = false;
    bool login_received_ = false;
    bool initialized_ = false;
    std::chrono::steady_clock::time_point last_progress_;
    std::set<std::pair<std::string, int>> requested_chunks_;
    std::optional<IntervalledCounter> all_packet_counts_;
    std::optional<IntervalledCounter> decompressed_bytes_;
    std::unordered_map<int, IntervalledCounter> packet_specific_limits_;
    bool stop_reading_packets_ = false;
};

}  // namespace endstone::core
