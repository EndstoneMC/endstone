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

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "bedrock/bedrock.h"
#include "bedrock/core/resource/pack_id_version.h"
#include "bedrock/core/threading/enable_queue_for_main_thread.h"
#include "bedrock/core/threading/task_group.h"
#include "bedrock/deps/json/value.h"
#include "bedrock/forward.h"
#include "bedrock/minecraft_app_interface.h"
#include "bedrock/network/connection_request.h"
#include "bedrock/network/disconnection_request_info.h"
#include "bedrock/network/net_event_callback.h"
#include "bedrock/network/network_identifier.h"
#include "bedrock/network/network_server_config.h"
#include "bedrock/network/packet/login_packet.h"
#include "bedrock/network/server_network_handler_dependencies.h"
#include "bedrock/network/server_network_system.h"
#include "bedrock/network/sub_client_connection_request.h"
#include "bedrock/network/xbox_live_user_observer.h"
#include "bedrock/platform/multiplayer_service_observer.h"
#include "bedrock/server/commands/minecraft_commands.h"
#include "bedrock/server/deny_list.h"
#include "bedrock/server/server_player.h"
#include "bedrock/server/server_player_loader.h"
#include "bedrock/server/server_text_settings.h"
#include "bedrock/world/events/server_network_events.h"
#include "bedrock/world/game_callbacks.h"
#include "bedrock/world/level/level_interface.h"
#include "bedrock/world/level/level_listener.h"
#include "bedrock/world/level/player_connection_connector.h"

namespace NetherNet {
class TransportFactoryImpl;
}

class ServerNetworkHandler : public Bedrock::Threading::EnableQueueForMainThread,
                             public NetEventCallback,
                             public LevelListener,
                             public Social::MultiplayerServiceObserver,
                             public Social::XboxLiveUserObserver,
                             public IPlayerConnectionConnector {
    class TransferBuilderBatcher;
    struct Impl {
        const ServerNetworkHandlerDependencies dependencies;
    };

public:
    ServerNetworkHandler(const Bedrock::NonOwnerPointer<ILevel> &, ServerNetworkSystem &, PrivateKeyManager &,
                         Bedrock::NotNullNonOwnerPtr<MinecraftServiceKeyManager>, ServerLocator &, PacketSender &,
                         PermissionsFile *, const KeyManager &, int, int, MinecraftCommands &,
                         const std::unordered_map<PackIdVersion, std::string> &, Scheduler &,
                         Bedrock::NonOwnerPointer<TextFilteringProcessor>, optional_ref<MinecraftGameTest>,
                         NetworkServerConfig, Bedrock::NotNullNonOwnerPtr<ServerPackSettingsFactory>,
                         ServerNetworkHandlerDependencies &&);

    ~ServerNetworkHandler() override = 0;
    void onValidPacketReceived(const NetworkIdentifier &, MinecraftPacketIds, SubClientId, SubClientId) override = 0;
    Bedrock::PubSub::Connector<void(const NetworkIdentifierWithSubId &)> &getOnPlayerNetworkDisconnectedConnector()
        override = 0;
    Bedrock::PubSub::Connector<void(const NetworkIdentifierWithSubId &, const BlockPos &, unsigned int,
                                    DimensionType)> &
    getOnPlayerNetworkConnectedConnector() override = 0;
    void onInvalidPlayerJoinedLobby(const mce::UUID &, const std::string &) override = 0;
    void onPlayerJoinedLobby(const Social::OnlineId &, const Social::Nonce &) override = 0;
    void onPlayerLeftLobby(const Social::OnlineId &) override = 0;
    void onXboxUserBlocked(const std::string &) override = 0;
    void onXboxUserUnblocked(const std::string &) override = 0;
    void onPlayerReady(Player &) override = 0;
    void onDisconnect(const NetworkIdentifier &, const Connection::DisconnectFailReason,
                      const Connection::DisconnectionStage, const std::string &, const std::string &, bool,
                      const std::string &) override = 0;
    IncomingPacketFilterResult allowIncomingPacketId(const NetworkIdentifierWithSubId &, MinecraftPacketIds,
                                                     size_t) override = 0;
    OutgoingPacketFilterResult allowOutgoingPacket(const std::vector<NetworkIdentifierWithSubId> &,
                                                   const Packet &) override = 0;
    virtual void sendSubClientLoginMessageLocal(const NetworkIdentifier &, const SubClientConnectionRequest &,
                                                const PlayerAuthenticationInfo &, SubClientId) = 0;
    void onTick() override = 0;
    void onConnect(const NetworkIdentifier &) override = 0;

    ENDSTONE_HOOK void disconnectClientWithMessage(const NetworkIdentifier &id, SubClientId sub_id,
                                                   Connection::DisconnectFailReason disconnect_reason,
                                                   const std::string &message,
                                                   std::optional<std::string> filtered_message);
    [[nodiscard]] int getMaxNumPlayers() const;
    int setMaxNumPlayers(int max_players);
    void updateServerAnnouncement();
    const ConnectionRequest &fetchConnectionRequest(const NetworkIdentifier &source);
    [[nodiscard]] PlayerAuthenticationInfo fetchPlayerAuthenticationInfo(const NetworkIdentifier &source);
    ENDSTONE_HOOK bool tryToLoadPlayer(ServerPlayer &, ConnectionRequest const &,
                                       const PlayerAuthenticationInfo &player_info);

    ServerPlayer *getServerPlayer(const NetworkIdentifier &, SubClientId);  // Endstone
    void disconnect(NetworkIdentifier const &network_id, SubClientId sub_client_id,
                    std::string const &reason);  // Endstone

protected:
    virtual void completeHandshake(const NetworkIdentifier &) = 0;

private:
    friend class endstone::core::EndstoneServer;
    friend class NetworkConnection;
    friend class NetworkSystem;
    friend class NetherNet::TransportFactoryImpl;
    ENDSTONE_HOOK virtual std::optional<PlayerAuthenticationInfo> _validateLoginPacket(const NetworkIdentifier &source,
                                                                                       const LoginPacket &packet);
    virtual void _onClientAsyncAuthorized(const NetworkIdentifier &, const ConnectionRequest &,
                                          const PlayerAuthenticationInfo &, const std::optional<MessToken> &) = 0;
    ENDSTONE_HOOK virtual ServerPlayer *_getServerPlayer(const NetworkIdentifier &id, SubClientId sub_id);
    // TODO: do not hook this method, listen for packet and then try get from sub player lists
    ServerPlayer &_createNewPlayer(NetworkIdentifier const &source,
                                   SubClientConnectionRequest const &connection_request,
                                   const PlayerAuthenticationInfo &player_info, SubClientId subid);
    [[nodiscard]] bool _isServerTextEnabled(ServerTextEvent const &) const;
    [[nodiscard]] int _getActiveAndInProgressPlayerCount(mce::UUID exclude_player) const;

protected:
    class Client {
        enum class LoginState : std::uint8_t {
            AwaitingHandshake = 0,
            AwaitingPlayerSpawn = 1,
            PlayerSpawned = 2,
        };

    public:
        [[nodiscard]] ConnectionRequest const &getPrimaryRequest() const;
        PlayerAuthenticationInfo getPrimaryPlayerInfo() const;
        const std::unordered_map<SubClientId, PlayerAuthenticationInfo> &getSubClientsPlayerInfo() const;
        void addSubClientPlayerInfo(SubClientId subClientId, PlayerAuthenticationInfo playerInfo);
        void removeSubClientPlayerInfo(SubClientId subClientId);

    private:
        std::unique_ptr<ConnectionRequest> primary_request_;
        PlayerAuthenticationInfo primary_player_info_;
        std::string client_info_party_id_;
        std::unordered_map<SubClientId, PlayerAuthenticationInfo> sub_client_player_info_;
        LoginState login_state_;
    };
    std::unordered_map<NetworkIdentifier, std::unique_ptr<Client>> clients_;

private:
    std::optional<bool> managed_chat_enabled_for_session_;
    Bedrock::NonOwnerPointer<ILevel> level_;
    ServerPlayerLoader player_loader_;
    ServerNetworkSystem &network_;
    PrivateKeyManager &server_keys_;
    gsl::not_null<std::unique_ptr<ServerAudioContentRegistrationHandler>> audio_content_registration_handler_;
    ServerLocator &server_locator_;
    gsl::not_null<PacketSender *> packet_sender_;
    AllowList &allow_list_;
    EditorAllowList &editor_allow_list_;
    PermissionsFile *permissions_file_;
    DenyList server_deny_list_;
    NetworkServerConfig network_server_config_;
    Bedrock::NotNullNonOwnerPtr<ServerPackSettingsFactory> pack_settings_factory_;
    bool has_displayed_pack_errors_;
    NetworkIdentifier my_id_;
    int max_chunk_radius_;
    MinecraftCommands &minecraft_commands_;
    Bedrock::NonOwnerPointer<TextFilteringProcessor> text_filtering_processor_;
    std::unique_ptr<ClientBlobCache::Server::ActiveTransfersManager> client_cache_manager_;
    std::unordered_map<NetworkIdentifierWithSubId, Json::Value> server_storage_for_clients_connecting_attempt_;
    std::unordered_map<std::string, Social::Nonce> player_nonces_;
    std::unique_ptr<ClassroomModeNetworkHandler> companion_handler_;
    Bedrock::Threading::Mutex validate_player_mutex_;
    bool allow_incoming_;
    std::unique_ptr<IServerNetworkController> server_network_controller_;
    std::string server_name_;
    int max_num_players_;
    std::unordered_set<mce::UUID> known_emote_piece_id_lookup_;
    std::vector<mce::UUID> known_emote_piece_ids_;
    std::unordered_map<std::uint64_t, std::unordered_map<std::string, std::shared_ptr<ResourcePackFileUploadManager>>>
        resource_upload_managers_;
    gsl::not_null<std::unique_ptr<ServerConnectionAuthValidator>> connection_auth_validator_;
    gsl::not_null<std::unique_ptr<TaskGroup>> network_task_group_;
    gsl::not_null<std::unique_ptr<AsyncJoinTaskManager>> async_join_task_manager_;
    std::unique_ptr<TaskGroup> io_task_group_;
    bool is_trial_;
    std::unordered_map<PackIdVersion, std::string> pack_id_to_content_key_;
    std::unique_ptr<GameSpecificNetEventCallback> game_specific_net_event_callback_;
    std::unordered_map<NetworkIdentifier, std::unique_ptr<TransferBuilderBatcher>> transfer_builder_batcher_;
    std::unique_ptr<GameTestNetworkAdapter> game_test_adapter_;
    std::unique_ptr<const BiomeDefinitionListPacket> biome_definition_list_without_cscg_;
    std::unique_ptr<const BiomeDefinitionListPacket> biome_definition_list_with_cscg_;
    Bedrock::NonOwnerPointer<IEduSystems> edu_systems_;
    gsl::not_null<std::unique_ptr<Impl>> impl_;
    // ...
};
