// Copyright (c) 2023, The Endstone Project. (https://endstone.dev) All Rights Reserved.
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

#include <atomic>
#include <chrono>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include <moodycamel/concurrentqueue.h>

#include "bedrock/core/utility/pub_sub/subscription.h"
#include "bedrock/resources/resource_pack_repository_interface.h"
#include "bedrock/server/server_text_settings.h"
#include "bedrock/shared_constants.h"
#include "endstone/block/block_type.h"
#include "endstone/core/command/command_map.h"
#include "endstone/core/crash_handler.h"
#include "endstone/core/entity/activation_range.h"
#include "endstone/core/lang/language.h"
#include "endstone/core/level/level.h"
#include "endstone/core/plugin/plugin_manager.h"
#include "endstone/core/plugin/service_manager.h"
#include "endstone/core/scheduler/scheduler.h"
#include "endstone/core/scoreboard/scoreboard.h"
#include "endstone/core/signal_handler.h"
#include "endstone/game_mode.h"
#include "endstone/server.h"

class RemoteConnector;
class ServerInstance;

namespace endstone::core {
class EndstoneConsoleCommandSender;
class EndstoneIpBanList;
class EndstoneMetrics;
class EndstonePlayer;
class EndstonePlayerBanList;

struct PacketLimit {
    double interval;
    double max_packet_rate;
    bool kick;

    [[nodiscard]] bool isEnabled() const { return interval > 0.0 && max_packet_rate > 0.0; }
};

struct PacketLimiter {
    std::string kick_message;
    PacketLimit all_packets;
    double decompressed_bytes_per_second;
    std::unordered_map<int, PacketLimit> overrides;
};

class EndstoneServer : public Server {
public:
    explicit EndstoneServer();
    ~EndstoneServer() override;
    EndstoneServer(EndstoneServer const &) = delete;
    EndstoneServer(EndstoneServer &&) = delete;
    EndstoneServer &operator=(EndstoneServer const &) = delete;
    EndstoneServer &operator=(EndstoneServer &&) = delete;

    [[nodiscard]] std::string getName() const override;
    [[nodiscard]] std::string getVersion() const override;
    [[nodiscard]] std::string getMinecraftVersion() const override;
    [[nodiscard]] int getProtocolVersion() const override;

    [[nodiscard]] Logger &getLogger() const override;
    [[nodiscard]] Language &getLanguage() const override;
    [[nodiscard]] EndstoneCommandMap &getCommandMap() const;
    [[nodiscard]] PluginManager &getPluginManager() const override;
    [[nodiscard]] EndstonePluginManager &getEndstonePluginManager() const;
    [[nodiscard]] Nullable<PluginCommand> getPluginCommand(std::string name) const override;
    [[nodiscard]] NotNull<ConsoleCommandSender> getCommandSender() const override;
    [[nodiscard]] bool dispatchCommand(const NotNull<CommandSender> &sender, std::string command_line) const override;

    void loadPlugins();
    void enablePlugins(PluginLoadOrder type);
    void disablePlugins() const;

    [[nodiscard]] Scheduler &getScheduler() const override;
    [[nodiscard]] EndstoneScheduler &getEndstoneScheduler() const;

    [[nodiscard]] Nullable<Level> getLevel() const override;
    [[nodiscard]] Nullable<EndstoneLevel> getEndstoneLevel() const;

    [[nodiscard]] std::vector<NotNull<Player>> getOnlinePlayers() const override;
    [[nodiscard]] int getMaxPlayers() const override;
    void setMaxPlayers(int max_players) override;
    [[nodiscard]] Nullable<Player> getPlayer(UUID id) const override;
    [[nodiscard]] Nullable<Player> getPlayer(std::string name) const override;

    [[nodiscard]] int getPort() const override;
    [[nodiscard]] bool getOnlineMode() const override;
    void shutdown() override;
    void reload() override;
    void reloadData() override;

    void broadcast(const Message &message, const std::string &permission) const override;
    void broadcastMessage(const Message &message) const override;

    [[nodiscard]] bool isPrimaryThread() const override;
    bool deferToServerThread(std::function<void()> task) const;
    [[nodiscard]] moodycamel::ConcurrentQueue<std::function<void()>> &getProcessQueue() const;

    [[nodiscard]] ItemFactory &getItemFactory() const override;
    [[nodiscard]] Nullable<Recipe> getRecipe(Identifier<Recipe> id) const override;
    [[nodiscard]] std::vector<NotNull<Recipe>> getRecipes() const override;
    [[nodiscard]] Nullable<Scoreboard> getScoreboard() const override;
    [[nodiscard]] NotNull<Scoreboard> createScoreboard() override;
    float getCurrentMillisecondsPerTick() override;
    float getAverageMillisecondsPerTick() override;
    float getCurrentTicksPerSecond() override;
    float getAverageTicksPerSecond() override;
    float getCurrentTickUsage() override;
    float getAverageTickUsage() override;
    [[nodiscard]] std::chrono::system_clock::time_point getStartTime() override;
    [[nodiscard]] NotNull<BossBar> createBossBar(std::string title, BarColor color, BarStyle style) const override;
    [[nodiscard]] NotNull<BossBar> createBossBar(std::string title, BarColor color, BarStyle style,
                                                 std::vector<BarFlag> flags) const override;
    [[nodiscard]] NotNull<BlockData> createBlockData(BlockTypeId type) const override;
    [[nodiscard]] NotNull<BlockData> createBlockData(BlockTypeId type, BlockStates block_states) const override;
    [[nodiscard]] PlayerBanList &getBanList() const override;
    [[nodiscard]] IpBanList &getIpBanList() const override;
    [[nodiscard]] ServiceManager &getServiceManager() const override;
    [[nodiscard]] Nullable<IRegistry> _getRegistry(ClassInfo type) const override;
    [[nodiscard]] Nullable<MapView> getMap(std::int64_t id) const override;
    [[nodiscard]] NotNull<MapView> createMap(const NotNull<Dimension> &dimension) const override;

    [[nodiscard]] NotNull<EndstoneScoreboard> getPlayerBoard(const EndstonePlayer &player) const;
    void setPlayerBoard(EndstonePlayer &player, const NotNull<Scoreboard> &scoreboard);
    void removePlayerBoard(EndstonePlayer &player);

    void startTick();
    void tick(std::uint64_t current_tick, const std::function<void()> &tick_function);
    void endTick();
    [[nodiscard]] static bool isRunning();
    static void halt();
    void init(ServerInstance &server_instance);
    void setLevel(::Level &level);
    void initRegistries();
    void setResourcePackRepository(IResourcePackRepository &repo);
    [[nodiscard]] const std::string *getContentKey(const PackIdVersion &pack_id) const;
    [[nodiscard]] bool getAllowClientPacks() const;
    [[nodiscard]] const std::vector<std::string> &getStunServers() const;
    [[nodiscard]] bool logCommands() const;
    [[nodiscard]] bool isServerTextEnabled(ServerTextEvent event) const;
    /**
     * @see io.papermc.paper.configuration.GlobalConfiguration.Proxies.Velocity#enabled
     */
    [[nodiscard]] bool isEndgateEnabled() const;

    /**
     * Returns endgate's forwarding key as its base64 SPKI, the key id endgate signs with, or nothing until it loads.
     *
     * @see io.papermc.paper.configuration.GlobalConfiguration.Proxies.Velocity#secret
     */
    [[nodiscard]] const std::string &getEndgateForwardingKey() const;

    [[nodiscard]] const PacketLimiter &getPacketLimiter() const;
    [[nodiscard]] int getConnectionThrottle() const;
    [[nodiscard]] const ActivationRangeConfig &getActivationRangeConfig() const;

    struct ServerListPing {
        std::string motd;
        std::string level_name;
        GameMode game_mode;
        int num_players;
        int max_players;
    };
    [[nodiscard]] std::optional<ServerListPing> getServerListPing() const;

    [[nodiscard]] ServerInstance &getServer() const;
    [[nodiscard]] RemoteConnector &getRemoteConnector() const;
    [[nodiscard]] bool isUsingNetherNet() const;

    [[nodiscard]] static EndstoneServer &getInstance();
    static void setMainThread(std::thread::id thread_id);

private:
    friend class EndstonePlayer;
    void enablePlugin(const NotNull<Plugin> &plugin);
    void loadResourcePacks();
    [[nodiscard]] std::uint16_t getSignalingPort() const;
    void stopServer();

    ServerInstance *server_instance_{nullptr};
    Logger &logger_;
    std::unique_ptr<CrashHandler> crash_handler_;
    std::unique_ptr<SignalHandler> signal_handler_;
    std::unique_ptr<EndstonePlayerBanList> player_ban_list_;
    std::unique_ptr<EndstoneIpBanList> ip_ban_list_;
    std::unique_ptr<EndstoneLanguage> language_;
    std::unique_ptr<EndstonePluginManager> plugin_manager_;
    std::unique_ptr<EndstoneServiceManager> service_manager_;
    std::shared_ptr<EndstoneConsoleCommandSender> command_sender_;
    std::unique_ptr<EndstoneScheduler> scheduler_;
    mutable moodycamel::ConcurrentQueue<std::function<void()>> process_queue_;
    std::unique_ptr<EndstoneCommandMap> command_map_;
    Nullable<EndstoneLevel> level_;
    std::unordered_map<ClassInfo, NotNull<IRegistry>> registries_;
    Nullable<EndstoneScoreboard> scoreboard_;
    std::unique_ptr<EndstoneMetrics> metrics_;
    std::unordered_map<UUID, NotNull<EndstoneScoreboard>> player_boards_;
    std::chrono::system_clock::time_point start_time_;
    IResourcePackRepository *resource_pack_repository_ = nullptr;
    std::unordered_map<PackIdVersion, std::string> content_keys_;
    mutable std::mutex stats_lock_;
    float current_mspt_ = 0.0F;
    float average_mspt_[SharedConstants::TicksPerSecond] = {};
    std::size_t tick_index_ = 0;
    std::chrono::steady_clock::time_point tick_start_;
    bool tick_pending_ = false;
    mutable std::mutex server_list_ping_lock_;
    std::optional<ServerListPing> server_list_ping_;
    static std::atomic<bool> running_;
    bool has_stopped_ = false;
    // TODO(config): move the following the a separate class/struct
    bool allow_client_packs_ = false;
    std::vector<std::string> stun_servers_;
    bool log_commands_ = true;
    bool config_invalid_ = false;
    bool endgate_enabled_ = false;
    int connection_throttle_ = 4000;
    ActivationRangeConfig activation_range_config_;
    PacketLimiter packet_limiter_{"Kicked for exceeding packet rate limit",
                                  {7.0, 500.0, true},
                                  5242880.0,
                                  {{1, {3600.0, 0.0005, true}},
                                   {4, {3600.0, 0.0005, true}},
                                   {5, {10.0, 0.2, true}},
                                   {8, {10.0, 1.0, true}},
                                   {77, {1.0, 20.0, false}},
                                   {84, {100.0, 100.0, true}},
                                   {115, {4.0, 5.0, false}},
                                   {129, {3600.0, 0.0005, true}},
                                   {193, {3600.0, 0.0005, true}}}};
    std::string endgate_forwarding_key_file_ = "keys/forwarding_key.pem";
    std::string endgate_forwarding_key_;
    ServerTextSettings text_settings_;
    ::Bedrock::PubSub::Subscription on_gameplay_user_removed_;
    ::Bedrock::PubSub::Subscription on_chunk_load_;
    ::Bedrock::PubSub::Subscription on_chunk_unload_;
    ::Bedrock::PubSub::Subscription on_map_created_;
};

}  // namespace endstone::core
