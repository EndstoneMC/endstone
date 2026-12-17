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

#include "endstone/core/network/server_player_lookup.h"

#include <algorithm>
#include <utility>

#include "bedrock/server/server_player.h"
#include "bedrock/world/actor/player/player.h"

namespace endstone::core {

ServerPlayer *ServerPlayerLookup::find(const NetworkIdentifier &id, const SubClientId sub_id) const
{
    const auto it = players_.find(id);
    if (it == players_.end()) {
        return nullptr;
    }
    return static_cast<ServerPlayer *>(it->second[std::to_underlying(sub_id)].tryUnwrap<::Player>());
}

void ServerPlayerLookup::store(const NetworkIdentifier &id, const SubClientId sub_id, ServerPlayer &player)
{
    players_[id][std::to_underlying(sub_id)] = player.getWeakEntity();
    std::erase_if(players_, [](const auto &entry) {
        return std::ranges::none_of(entry.second, [](const auto &ref) { return ref.template tryUnwrap<::Player>(); });
    });
}

}  // namespace endstone::core
