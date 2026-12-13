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

#include "bedrock/network/network_system.h"

#include <algorithm>
#include <chrono>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>

#include <asio/error_code.hpp>
#include <asio/ip/address.hpp>
#include <asio/ip/address_v6.hpp>

#include "bedrock/network/batched_network_peer.h"
#include "bedrock/network/compressed_network_peer.h"
#include "bedrock/network/network_connection.h"
#include "endstone/core/network/batched_network_peer.h"
#include "endstone/core/network/compressed_network_peer.h"
#include "endstone/core/server.h"
#include "endstone/core/util/socket_address.h"
#include "endstone/runtime/hook.h"

namespace {
std::unordered_map<std::string, std::chrono::steady_clock::time_point> throttle_tracker;
int throttle_counter = 0;
}  // namespace

bool NetworkSystem::onNewIncomingConnection(const NetworkIdentifier &id, std::shared_ptr<NetworkPeer> &&peer,
                                            std::optional<WebKey> web_key)
{
    if (!ENDSTONE_HOOK_CALL_ORIGINAL(&NetworkSystem::onNewIncomingConnection, this, id, std::move(peer),
                                     std::move(web_key))) {
        return false;
    }

    const auto connection_throttle =
        std::chrono::milliseconds(endstone::core::EndstoneServer::getInstance().getConnectionThrottle());
    const auto address = endstone::core::EndstoneSocketAddress::fromNetworkIdentifier(id);
    const auto &host = address.getHostname();
    const auto is_loopback = [&host] {
        asio::error_code ec;
        const auto ip = asio::ip::make_address(host, ec);
        if (ec) {
            return false;
        }
        if (ip.is_v6() && ip.to_v6().is_v4_mapped()) {
            return asio::ip::make_address_v4(asio::ip::v4_mapped, ip.to_v6()).is_loopback();
        }
        return ip.is_loopback();
    };

    // BDS appends the new connection, while a lookup by id can find a closing one with the same id
    auto &connection = *connections_.back();
    auto refusal = std::optional<Connection::DisconnectFailReason>{};
    auto &server = endstone::core::EndstoneServer::getInstance();
    if (host.empty()) {
        if (id.getType() == NetworkIdentifier::Type::NetherNet) {
            refusal = Connection::DisconnectFailReason::NotAllowed;
        }
    }
    else if (!server.isEndgateEnabled() && server.getIpBanList().isBanned(host)) {
        refusal = Connection::DisconnectFailReason::Kicked;
    }

    auto throttled = false;
    if (connection_throttle.count() > 0 && !host.empty() && !is_loopback()) {
        const auto current_time = std::chrono::steady_clock::now();
        if (const auto last = throttle_tracker.find(host);
            last != throttle_tracker.end() && current_time - last->second < connection_throttle) {
            last->second = current_time;
            throttled = true;
        }
        else {
            throttle_tracker[host] = current_time;
        }
        if (!throttled && ++throttle_counter > 200) {
            throttle_counter = 0;
            std::erase_if(throttle_tracker,
                          [&](const auto &entry) { return current_time - entry.second > connection_throttle; });
        }
        if (throttled) {
            refusal = Connection::DisconnectFailReason::NotAllowed;
        }
        else if (!refusal) {
            const auto pending = std::count_if(connections_.begin(), connections_.end() - 1, [&](const auto &other) {
                if (other->shouldCloseConnection()) {
                    return false;
                }
                const auto other_batched = other->batched_peer.lock();
                const auto *endstone_batched = endstone::core::EndstoneBatchedNetworkPeer::from(other_batched.get());
                return endstone_batched && !endstone_batched->isLoginFinished() &&
                       endstone::core::EndstoneSocketAddress::fromNetworkIdentifier(other->id).getHostname() == host;
            });
            if (pending >= 3) {
                refusal = Connection::DisconnectFailReason::NotAllowed;
            }
        }
    }

    if (refusal) {
        connection.should_close_connection_ = true;
        connection.should_close_connection_reason_ = *refusal;
        connection.closed_time = std::chrono::steady_clock::now();
    }
    const auto compressed = connection.compressed_peer.lock();
    const auto batched = connection.batched_peer.lock();
    if (!compressed || !batched) {
        return true;
    }

    const auto *top = connection.peer.get();
    if (batched->peer_ != compressed || (top != batched.get() && top->peer_ != batched)) {
        endstone::core::EndstoneServer::getInstance().getLogger().error("Unable to splice the peer chain of {}.",
                                                                        id.getAddress());
        return true;
    }

    auto new_compressed =
        std::make_shared<endstone::core::EndstoneCompressedNetworkPeer>(compressed->peer_, *compressed);
    batched->peer_ = new_compressed;
    auto new_batched =
        std::make_shared<endstone::core::EndstoneBatchedNetworkPeer>(connection.id, new_compressed, batched);
    connection.compressed_peer = new_compressed;
    connection.batched_peer = new_batched;
    // Leaves out PacketTraceNetworkPeer, which nothing on the server reads
    connection.peer = std::move(new_batched);
    return true;
}
