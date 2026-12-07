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
#include "endstone/core/network/nethernet_address_cache.h"

#include <algorithm>
#include <string>
#include <utility>

namespace endstone::core {

namespace {
constexpr std::string_view UFRAG_ATTRIBUTE = "a=ice-ufrag:";
}  // namespace

NetherNetAddressCache &NetherNetAddressCache::getInstance()
{
    static NetherNetAddressCache instance;
    return instance;
}

void NetherNetAddressCache::addSession(const NetherNet::NetworkID &id, const std::string_view sdp)
{
    const auto begin = sdp.find(UFRAG_ATTRIBUTE);
    if (begin == std::string_view::npos) {
        return;
    }
    const auto value = sdp.substr(begin + UFRAG_ATTRIBUTE.size());
    const auto ufrag = value.substr(0, value.find_first_of("\r\n"));
    if (ufrag.empty()) {
        return;
    }

    const std::lock_guard lock(mutex_);
    const auto now = Clock::now();
    auto key = std::string(ufrag);
    if (by_ufrag_.size() >= MAX_PENDING_SESSIONS && !by_ufrag_.contains(key)) {
        std::erase_if(by_ufrag_, [&](const auto &entry) { return now - entry.second.added > PENDING_TIMEOUT; });
        if (by_ufrag_.size() >= MAX_PENDING_SESSIONS) {
            return;
        }
    }
    by_ufrag_.insert_or_assign(std::move(key), Session{id, now});
}

void NetherNetAddressCache::addAddress(const webrtc::Candidate &candidate, const SocketAddress &address)
{
    const std::lock_guard lock(mutex_);
    const auto session = by_ufrag_.find(candidate.username_);
    if (session == by_ufrag_.end()) {
        return;
    }
    const auto id = session->second.id;
    const auto now = Clock::now();
    if (by_id_.size() >= MAX_PENDING_SESSIONS && !by_id_.contains(id)) {
        std::erase_if(by_id_, [&](const auto &entry) {
            return entry.second.connections == 0 && now - entry.second.added > PENDING_TIMEOUT;
        });
        const auto pending =
            std::ranges::count_if(by_id_, [](const auto &entry) { return entry.second.connections == 0; });
        if (static_cast<std::size_t>(pending) >= MAX_PENDING_SESSIONS) {
            return;
        }
    }
    auto &entry = by_id_[id];
    entry.address = address;
    entry.added = now;
}

void NetherNetAddressCache::addConnection(const NetherNet::NetworkID &id)
{
    const std::lock_guard lock(mutex_);
    if (const auto it = by_id_.find(id); it != by_id_.end()) {
        ++it->second.connections;
    }
}

void NetherNetAddressCache::removeConnection(const NetherNet::NetworkID &id)
{
    const std::lock_guard lock(mutex_);
    if (const auto it = by_id_.find(id);
        it != by_id_.end() && it->second.connections > 0 && --it->second.connections == 0) {
        // Kept a little longer: a client reconnecting with the same NetworkID may already have replaced it.
        it->second.added = Clock::now();
    }
}

SocketAddress NetherNetAddressCache::get(const NetherNet::NetworkID &id)
{
    const std::lock_guard lock(mutex_);
    const auto it = by_id_.find(id);
    if (it == by_id_.end()) {
        return {};
    }
    return it->second.address;
}

}  // namespace endstone::core
