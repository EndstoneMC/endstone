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

#include "bedrock/network/server_network_handler.h"

#include "bedrock/locale/i18n.h"
#include "bedrock/server/allow_list.h"
#include "bedrock/shared_constants.h"
#include "bedrock/symbol.h"

ConnectionRequest const &ServerNetworkHandler::Client::getPrimaryRequest() const
{
    return *primary_request_;
}

PlayerAuthenticationInfo ServerNetworkHandler::Client::getPrimaryPlayerInfo() const
{
    return primary_player_info_;
}

const std::unordered_map<SubClientId, PlayerAuthenticationInfo> &ServerNetworkHandler::Client::getSubClientsPlayerInfo()
    const
{
    return sub_client_player_info_;
}

int ServerNetworkHandler::getMaxNumPlayers() const
{
    return max_num_players_;
}

int ServerNetworkHandler::setMaxNumPlayers(int max_players)
{
    const auto player_count = _getActiveAndInProgressPlayerCount(mce::UUID::EMPTY);
    auto result = 0;
    if (max_players > SharedConstants::NetworkDefaultMaxConnections) {
        max_players = SharedConstants::NetworkDefaultMaxConnections;
        result = 1;
    }
    else if (max_players < player_count) {
        max_players = player_count;
        result = -1;
    }

    if (max_num_players_ != max_players) {
        max_num_players_ = max_players;
        updateServerAnnouncement();
        impl_->dependencies.interface->onNetworkMaxPlayersChanged(max_num_players_);
    }
    return result;
}

void ServerNetworkHandler::updateServerAnnouncement()
{
    BEDROCK_CALL(&ServerNetworkHandler::updateServerAnnouncement, this);
}

int ServerNetworkHandler::_getActiveAndInProgressPlayerCount(mce::UUID exclude_player) const
{
    auto count = 0;
    const auto allow_list_enabled = allow_list_.isEnabled();
    for (const auto &[id, client] : clients_) {
        const auto primary_player_info = client->getPrimaryPlayerInfo();
        const auto &primary_uuid = primary_player_info.authenticated_uuid;
        if (exclude_player == mce::UUID::EMPTY || primary_uuid != exclude_player) {
            if (!allow_list_enabled || !allow_list_.isIgnoringPlayerLimit(primary_uuid, primary_player_info.xuid)) {
                ++count;
            }
        }
        for (const auto &[sub_client_id, player_info] : client->getSubClientsPlayerInfo()) {
            const auto &uuid = player_info.authenticated_uuid;
            if (exclude_player == mce::UUID::EMPTY || uuid != exclude_player) {
                if (!allow_list_enabled || !allow_list_.isIgnoringPlayerLimit(uuid, player_info.xuid)) {
                    ++count;
                }
            }
        }
    }
    return count;
}
