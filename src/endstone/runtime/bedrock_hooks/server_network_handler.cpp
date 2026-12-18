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

#include <algorithm>
#include <array>
#include <format>
#include <unordered_map>
#include <utility>

#include <magic_enum/magic_enum.hpp>

#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/locale/i18n.h"
#include "bedrock/network/packet/disconnect_packet.h"
#include "bedrock/server/server_instance.h"
#include "bedrock/shared_constants.h"
#include "endstone/core/entity/components/flag_components.h"
#include "endstone/core/player.h"
#include "endstone/core/proxy/endgate.h"
#include "endstone/core/server.h"
#include "endstone/core/util/socket_address.h"
#include "endstone/event/player/player_kick_event.h"
#include "endstone/event/player/player_login_event.h"
#include "endstone/runtime/hook.h"

void ServerNetworkHandler::disconnectClientWithMessage(const NetworkIdentifier &id, const SubClientId sub_id,
                                                       const Connection::DisconnectFailReason reason,
                                                       const std::string &message,
                                                       std::optional<std::string> filtered_message)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    auto disconnect_message = message;
    if (auto *player = getServerPlayer(id, sub_id)) {
        if (player->hasComponent<endstone::core::InternalDisconnectFlagComponent>()) {
            player->addOrRemoveComponent<endstone::core::InternalDisconnectFlagComponent>(false);
        }
        else {
            auto kick_message = getI18n().get(message, nullptr);
            endstone::PlayerKickEvent e{player->getEndstoneActor<endstone::core::EndstonePlayer>(), kick_message};
            server.getPluginManager().callEvent(e);
            if (e.isCancelled()) {
                return;
            }
            if (e.getReason() != disconnect_message) {
                disconnect_message = e.getReason();
            }
        }
    }

    ENDSTONE_HOOK_CALL_ORIGINAL(&ServerNetworkHandler::disconnectClientWithMessage, this, id, sub_id, reason,
                                disconnect_message, std::move(filtered_message));

    // #blameMojang - BDS politely asks clients to disconnect and waits for acknowledgment.
    // Malicious clients can simply ignore this and keep spamming packets indefinitely.
    // Fix: don't ask, just close the connection.
    if (sub_id == SubClientId::PrimaryClient) {
        server.getServer().getNetwork().setCloseConnection(id, reason);
    }
}

bool ServerNetworkHandler::tryToLoadPlayer(ServerPlayer &server_player, const ConnectionRequest &connection_request,
                                           const PlayerAuthenticationInfo &player_info)
{
    const auto new_player = ENDSTONE_HOOK_CALL_ORIGINAL(&ServerNetworkHandler::tryToLoadPlayer, this, server_player,
                                                        connection_request, player_info);
    const auto &server = endstone::core::EndstoneServer::getInstance();
    const auto endstone_player = server_player.getEndstoneActor<endstone::core::EndstonePlayer>();
    if (server.isEndgateEnabled()) {
        if (const auto player_info = endstone::core::EndgateProxy::readPlayerInfo(connection_request)) {
            endstone_player->setForwardedAddress(endstone::core::EndgateProxy::readAddress(*player_info));
        }
    }
    endstone_player->initFromConnectionRequest(connection_request);

    endstone::PlayerLoginEvent e{endstone_player};
    server.getPluginManager().callEvent(e);
    if (e.isCancelled()) {
        server_player.addOrRemoveComponent<endstone::core::InternalLoginCancelledFlagComponent>(true);
        const auto identifier = server_player.getPersistentComponent<UserEntityIdentifierComponent>();
        disconnect(identifier->getNetworkId(), identifier->getSubClientId(), e.getKickMessage());
    }
    return new_player;
}

// ServerPlayer &ServerNetworkHandler::_createNewPlayer(const NetworkIdentifier &network_id,
//                                                      const SubClientConnectionRequest &sub_client_connection_request,
//                                                      const PlayerAuthenticationInfo &player_info,
//                                                      SubClientId sub_client_id)
// {
//     auto &server_player = ENDSTONE_HOOK_CALL_ORIGINAL(&ServerNetworkHandler::_createNewPlayer, this, network_id,
//                                                       sub_client_connection_request, player_info, sub_client_id);
//     const auto &server = endstone::core::EndstoneServer::getInstance();
//     auto &endstone_player = server_player.getEndstoneActor<endstone::core::EndstonePlayer>();
//     endstone_player.initFromConnectionRequest(sub_client_connection_request);
//
//     endstone::PlayerLoginEvent e{endstone_player};
//     server.getPluginManager().callEvent(e);
//
//     if (e.isCancelled()) {
//         const auto identifier = server_player.getPersistentComponent<UserEntityIdentifierComponent>();
//         disconnect(identifier->getNetworkId(), identifier->getSubClientId(), e.getKickMessage());
//     }
//     return server_player;
// }

namespace {
std::unordered_map<NetworkIdentifier, std::array<WeakEntityRef, SharedConstants::NetworkMaxSubClients>> server_players;
}  // namespace

ServerPlayer *ServerNetworkHandler::_getServerPlayer(const NetworkIdentifier &id, const SubClientId sub_id)
{
    const auto index = std::to_underlying(sub_id);
    if (index >= SharedConstants::NetworkMaxSubClients) {
        return ENDSTONE_HOOK_CALL_ORIGINAL(&ServerNetworkHandler::_getServerPlayer, this, id, sub_id);
    }
    if (const auto it = server_players.find(id); it != server_players.end()) {
        if (auto *player = it->second[index].tryUnwrap<::Player>()) {
            return static_cast<ServerPlayer *>(player);
        }
    }
    auto *player = ENDSTONE_HOOK_CALL_ORIGINAL(&ServerNetworkHandler::_getServerPlayer, this, id, sub_id);
    if (player) {
        server_players[id][index] = player->getWeakEntity();
        std::erase_if(server_players, [](const auto &entry) {
            return std::ranges::none_of(entry.second,
                                        [](const auto &ref) { return ref.template tryUnwrap<::Player>(); });
        });
    }
    return player;
}

ServerPlayer *ServerNetworkHandler::getServerPlayer(const NetworkIdentifier &id, const SubClientId sub_id)
{
    return ServerNetworkHandler::_getServerPlayer(id, sub_id);
}

void ServerNetworkHandler::disconnect(NetworkIdentifier const &network_id, SubClientId sub_client_id,
                                      std::string const &reason)
{
    // Add InternalDisconnectFlagComponent to indicate this is an intended disconnect by us internally
    // to avoid calling PlayerKickEvent
    if (auto *player = getServerPlayer(network_id, sub_client_id)) {
        player->addOrRemoveComponent<endstone::core::InternalDisconnectFlagComponent>(true);
    }
    disconnectClientWithMessage(network_id, sub_client_id, Connection::DisconnectFailReason::NoReason, reason,
                                std::nullopt);
}

std::optional<PlayerAuthenticationInfo> ServerNetworkHandler::_validateLoginPacket(const NetworkIdentifier &source,
                                                                                   const LoginPacket &packet)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    auto network_handler = server.getServer().getMinecraft()->getServerNetworkHandler();
    if (!packet.payload.connection_request) {
        return std::nullopt;
    }

    std::optional<nlohmann::json> player_info;
    if (server.isEndgateEnabled()) {
        const auto &request = *packet.payload.connection_request;
        player_info = endstone::core::EndgateProxy::readPlayerInfo(request);
        if (!player_info) {
            network_handler->disconnect(source, SubClientId::PrimaryClient,
                                        "This server requires you to connect with endgate.");
            return std::nullopt;
        }
        if (!endstone::core::EndgateProxy::checkIntegrity(request)) {
            network_handler->disconnect(source, SubClientId::PrimaryClient, "Unable to verify player details");
            return std::nullopt;
        }
        const auto version = player_info->at("version").get<int>();
        if (version > endstone::core::EndgateProxy::MaxSupportedForwardingVersion) {
            network_handler->disconnect(source, SubClientId::PrimaryClient,
                                        std::format("Unsupported forwarding version {}, wanted upto {}", version,
                                                    endstone::core::EndgateProxy::MaxSupportedForwardingVersion));
            return std::nullopt;
        }
    }

    // Run the original logics before the ban checks so invalid login attempts will be rejected right away.
    auto auth_info = ENDSTONE_HOOK_CALL_ORIGINAL(&ServerNetworkHandler::_validateLoginPacket, this, source, packet);
    if (!auth_info) {
        return auth_info;
    }

    auto address = endstone::core::EndstoneSocketAddress::fromNetworkIdentifier(source);
    if (player_info) {
        address = endstone::SocketAddress(endstone::core::EndgateProxy::readAddress(*player_info), address.getPort());
    }

    // Check for IP-bans
    if (server.getIpBanList().isBanned(address.getHostname())) {
        network_handler->disconnect(source, SubClientId::PrimaryClient, "You have been IP banned from this server.");
        return std::nullopt;
    }

    const auto &info = *auth_info;
    const auto &name = info.xuid.empty() ? packet.payload.connection_request->getThirdPartyName() : info.xbox_live_name;
    const auto uuid = endstone::core::EndstoneUUID::fromMinecraft(info.authenticated_uuid);
    const auto &xuid = info.xuid;
    if (server.getBanList().isBanned(name, uuid, xuid)) {
        const gsl::not_null ban_entry = server.getBanList().getBanEntry(name, uuid, xuid);
        if (const auto reason = ban_entry->getReason(); !reason.empty()) {
            server.getServer().getMinecraft()->getServerNetworkHandler()->disconnect(
                source, SubClientId::PrimaryClient, "You have been banned from this server. Reason: " + reason);
        }
        else {
            server.getServer().getMinecraft()->getServerNetworkHandler()->disconnect(
                source, SubClientId::PrimaryClient, "You have been banned from this server.");
        }
        return std::nullopt;
    }
    // TODO(event): PlayerPreLoginEvent
    return auth_info;
}
