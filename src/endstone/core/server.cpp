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

#include "endstone/core/server.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <charconv>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <memory>
#include <numeric>
#include <optional>
#include <ranges>
#include <regex>
#include <sstream>
#include <system_error>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>

#include <boost/algorithm/string.hpp>
#include <entt/locator/locator.hpp>
#include <pybind11/pybind11.h>
#include <toml++/toml.h>

#include "bedrock/deps/nethernet/simple_network_interface_impl.h"
#include "bedrock/network/nethernet_connector.h"
#include "bedrock/network/packet/remove_objective_packet.h"
#include "bedrock/network/server_network_handler.h"
#include "bedrock/network/server_network_handler_dependencies.h"
#include "bedrock/platform/threading/assigned_thread.h"
#include "bedrock/server/server_instance.h"
#include "bedrock/server/server_map_data_manager.h"
#include "bedrock/shared_constants.h"
#include "bedrock/world/item/crafting/recipes.h"
#include "bedrock/world/item/enchanting/enchant.h"
#include "bedrock/world/level/block/block_descriptor.h"
#include "bedrock/world/level/block/crafting_tags.h"
#include "bedrock/world/level/block/furnace_types.h"
#include "bedrock/world/level/chunk/main_chunk_source.h"
#include "bedrock/world/scores/server_scoreboard.h"
#include "endstone/actor/actor_type.h"
#include "endstone/color_format.h"
#include "endstone/command/block_command_sender.h"
#include "endstone/command/plugin_command.h"
#include "endstone/core/ban/ip_ban_list.h"
#include "endstone/core/ban/player_ban_list.h"
#include "endstone/core/base64.h"
#include "endstone/core/block/block_data.h"
#include "endstone/core/block/block_type.h"
#include "endstone/core/boss/boss_bar.h"
#include "endstone/core/command/command_map.h"
#include "endstone/core/command/console_command_sender.h"
#include "endstone/core/enchantments/enchantment.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/game_mode.h"
#include "endstone/core/inventory/item_factory.h"
#include "endstone/core/inventory/item_type.h"
#include "endstone/core/inventory/recipe.h"
#include "endstone/core/level/chunk.h"
#include "endstone/core/level/dimension.h"
#include "endstone/core/level/level.h"
#include "endstone/core/logger_factory.h"
#include "endstone/core/map/map_view.h"
#include "endstone/core/message.h"
#include "endstone/core/metrics.h"
#include "endstone/core/network/http_signaling_server.h"
#include "endstone/core/network/stun_client.h"
#include "endstone/core/permissions/default_permissions.h"
#include "endstone/core/player.h"
#include "endstone/core/plugin/cpp_plugin_loader.h"
#include "endstone/core/plugin/python_plugin_loader.h"
#include "endstone/core/registry.h"
#include "endstone/core/signal_handler.h"
#include "endstone/core/type.h"
#include "endstone/core/util/uuid.h"
#include "endstone/event/chunk/chunk_load_event.h"
#include "endstone/event/chunk/chunk_unload_event.h"
#include "endstone/event/server/broadcast_message_event.h"
#include "endstone/event/server/map_initialize_event.h"
#include "endstone/event/server/server_load_event.h"
#include "endstone/plugin/plugin.h"
#include "endstone/util/format.h"

namespace fs = std::filesystem;
namespace py = pybind11;

namespace endstone::core {

namespace {
const std::array RECIPE_TAGS = {
    &CraftingTag::CRAFTING_TABLE, &FURNACE_TAG, &BLAST_FURNACE_TAG, &SMOKER_TAG, &CAMPFIRE_TAG, &SOUL_CAMPFIRE_TAG};

std::thread::id &mainThread()
{
    static std::thread::id thread_id;
    return thread_id;
}

// Only archives are auto-activated; an extracted pack still goes through world_resource_packs.json
bool isArchivePack(const ResourceLocation &location)
{
    static const std::regex archive(R"(\.(mcpack|zip)$)", std::regex::icase);
    return std::regex_search(location.getRelativePath().getContainer(), archive);
}

// An encrypted pack carries its content key in a sidecar file next to it, e.g. my_pack.mcpack.key
std::string readContentKey(const ResourceLocation &location, Logger &logger)
{
    const auto path = location.getRelativePath().getContainer() + ".key";
    if (!fs::exists(path)) {
        return {};
    }

    try {
        std::ifstream file(path);
        if (!file.is_open()) {
            logger.error("Could not open encryption key file: '{}'.", path);
            return {};
        }

        std::ostringstream ss;
        ss << file.rdbuf();
        auto key = ss.str();
        boost::algorithm::trim(key);

        if (key.length() != 32) {
            logger.error(
                "Could not open encryption key file: '{}'. Invalid encryption key length, must be exactly 32 bytes.",
                path);
            return {};
        }
        return key;
    }
    catch (const std::exception &e) {
        logger.error("Could not open encryption key file: '{}'. {}.", path, e.what());
        return {};
    }
}
}  // namespace

std::atomic<bool> EndstoneServer::running_{true};

EndstoneServer::EndstoneServer() : logger_(LoggerFactory::getLogger(""))
{
    registerTypes();
    EndstoneServer::getLogger().info("{}This server is running {} version: {} (Minecraft: {})",
                                     ColorFormat::DarkAqua + ColorFormat::Bold, EndstoneServer::getName(),
                                     EndstoneServer::getVersion(), EndstoneServer::getMinecraftVersion());

    crash_handler_ = std::make_unique<CrashHandler>();
    signal_handler_ = std::make_unique<SignalHandler>();
    player_ban_list_ = std::make_unique<EndstonePlayerBanList>("banned-players.json");
    if (auto result = player_ban_list_->load(); !result) {
        EndstoneServer::getLogger().error(result.error());
    }
    ip_ban_list_ = std::make_unique<EndstoneIpBanList>("banned-ips.json");
    if (auto result = ip_ban_list_->load(); !result) {
        EndstoneServer::getLogger().error(result.error());
    }
    language_ = std::make_unique<EndstoneLanguage>();
    plugin_manager_ = std::make_unique<EndstonePluginManager>(*this);
    service_manager_ = std::make_unique<EndstoneServiceManager>();
    scheduler_ = std::make_unique<EndstoneScheduler>(*this);
    command_map_ = std::make_unique<EndstoneCommandMap>(*this);
    // TODO(fixme): remove in v0.12, where enablePlugin registers commands through Server::getCommandMap
    plugin_manager_->setBeforeEnable([this](const NotNull<Plugin> &plugin) {
        for (const auto &command : plugin->getDescription().getCommands()) {
            if (const auto existing = command_map_->getCommand(command.getName()).as<PluginCommand>();
                existing && existing->getName() == command.getName() && plugin == existing->getPlugin()) {
                continue;
            }
            command_map_->registerCommand<PluginCommand>(command, plugin);
        }
    });
    start_time_ = std::chrono::system_clock::now();

    try {
        toml::table tbl = toml::parse_file("endstone.toml");
        log_commands_ = tbl.at_path("commands.log").value_or(true);
        allow_client_packs_ = tbl.at_path("settings.allow-client-packs").value_or(false);
        if (const auto *servers = tbl.at_path("network.stun-servers").as_array()) {
            for (const auto &node : *servers) {
                auto uri = node.value_or(std::string{});
                if (uri.empty()) {
                    continue;
                }
                if (!isValidStunServer(uri)) {
                    EndstoneServer::getLogger().error("Ignoring STUN server '{}': expected [stun:]host[:port].", uri);
                    continue;
                }
                stun_servers_.push_back(std::move(uri));
            }
        }
        endgate_enabled_ = tbl.at_path("proxies.endgate.enabled").value_or(false);
        connection_throttle_ = tbl.at_path("settings.connection-throttle").value_or(connection_throttle_);
        endgate_forwarding_key_file_ =
            tbl.at_path("proxies.endgate.forwarding-key-file").value_or(endgate_forwarding_key_file_);

        const auto parse_limit = [this](const toml::node &node, const std::string &name) -> std::optional<PacketLimit> {
            const auto *limit = node.as_table();
            const auto interval = limit ? (*limit)["interval"].value<double>() : std::nullopt;
            const auto rate = limit ? (*limit)["max-packet-rate"].value<double>() : std::nullopt;
            auto action = limit ? (*limit)["action"].value_or(std::string{"KICK"}) : std::string{};
            std::ranges::transform(action, action.begin(), [](unsigned char c) { return std::toupper(c); });
            if (!interval || !rate || !std::isfinite(*interval) || !std::isfinite(*rate) || *interval > 1.0e9 ||
                (action != "KICK" && action != "DROP")) {
                getLogger().error("Ignoring packet-limiter {}: it needs a finite interval of at most 1e9 seconds, a "
                                  "finite max-packet-rate and an action of KICK or DROP.",
                                  name);
                return std::nullopt;
            }
            return PacketLimit{*interval, *rate, action == "KICK"};
        };

        auto &activation = activation_range_config_;
        for (const auto &[key, field] :
             std::initializer_list<std::pair<std::string_view, int ActivationRangeConfig::*>>{
                 {"animals", &ActivationRangeConfig::animal_activation_range},
                 {"monsters", &ActivationRangeConfig::monster_activation_range},
                 {"raiders", &ActivationRangeConfig::raider_activation_range},
                 {"water", &ActivationRangeConfig::water_activation_range},
                 {"villagers", &ActivationRangeConfig::villager_activation_range},
                 {"flying-monsters", &ActivationRangeConfig::flying_monster_activation_range},
                 {"wake-up-inactive.animals-max-per-tick", &ActivationRangeConfig::wake_up_inactive_animals},
                 {"wake-up-inactive.animals-every", &ActivationRangeConfig::wake_up_inactive_animals_every},
                 {"wake-up-inactive.animals-for", &ActivationRangeConfig::wake_up_inactive_animals_for},
                 {"wake-up-inactive.monsters-max-per-tick", &ActivationRangeConfig::wake_up_inactive_monsters},
                 {"wake-up-inactive.monsters-every", &ActivationRangeConfig::wake_up_inactive_monsters_every},
                 {"wake-up-inactive.monsters-for", &ActivationRangeConfig::wake_up_inactive_monsters_for},
                 {"wake-up-inactive.villagers-max-per-tick", &ActivationRangeConfig::wake_up_inactive_villagers},
                 {"wake-up-inactive.villagers-every", &ActivationRangeConfig::wake_up_inactive_villagers_every},
                 {"wake-up-inactive.villagers-for", &ActivationRangeConfig::wake_up_inactive_villagers_for},
                 {"wake-up-inactive.flying-monsters-max-per-tick", &ActivationRangeConfig::wake_up_inactive_flying},
                 {"wake-up-inactive.flying-monsters-every", &ActivationRangeConfig::wake_up_inactive_flying_every},
                 {"wake-up-inactive.flying-monsters-for", &ActivationRangeConfig::wake_up_inactive_flying_for},
             }) {
            activation.*field = tbl.at_path("entity-activation-range." + std::string(key)).value_or(activation.*field);
        }
        activation.tick_inactive_villagers =
            tbl.at_path("entity-activation-range.tick-inactive-villagers").value_or(activation.tick_inactive_villagers);
        activation.ignore_spectator_activation =
            tbl.at_path("entity-activation-range.ignore-spectators").value_or(activation.ignore_spectator_activation);

        if (const auto *limiter = tbl["packet-limiter"].as_table()) {
            packet_limiter_.kick_message = (*limiter)["kick-message"].value_or(packet_limiter_.kick_message);
            if (const auto *all = (*limiter)["all-packets"].as_table()) {
                if (const auto limit = parse_limit(*all, "all-packets")) {
                    packet_limiter_.all_packets = {limit->interval, limit->max_packet_rate, true};
                }
            }
            if (const auto *bytes = (*limiter)["decompressed-bytes-per-second"].node()) {
                if (const auto value = bytes->value<double>(); value && std::isfinite(*value)) {
                    packet_limiter_.decompressed_bytes_per_second = *value;
                }
                else {
                    getLogger().error(
                        "Ignoring packet-limiter decompressed-bytes-per-second: it needs a finite number.");
                }
            }
            if (const auto *overrides = (*limiter)["overrides"].as_table()) {
                packet_limiter_.overrides.clear();
                for (const auto &[key, value] : *overrides) {
                    int packet_id = 0;
                    const auto name = std::string{key.str()};
                    const auto *end = name.data() + name.size();
                    if (const auto [ptr, ec] = std::from_chars(name.data(), end, packet_id);
                        ec != std::errc{} || ptr != end) {
                        getLogger().error("Ignoring packet-limiter override {}: it is not a packet id.", name);
                    }
                    else if (const auto limit = parse_limit(value, name)) {
                        packet_limiter_.overrides[packet_id] = *limit;
                    }
                }
            }
        }
    }
    catch (const toml::parse_error &err) {
        EndstoneServer::getLogger().error("Failed to parse config file: {}", err.what());
        config_invalid_ = std::filesystem::exists("endstone.toml");
    }

    if (!config_invalid_) {
        loadPlugins();
    }
}

EndstoneServer::~EndstoneServer() = default;

void EndstoneServer::init(ServerInstance &server_instance)
{
    if (server_instance_) {
        throw std::runtime_error("Server instance already initialized.");
    }
    server_instance_ = &server_instance;
    command_sender_ = std::make_shared<EndstoneConsoleCommandSender>();
    command_sender_->recalculatePermissions();
    if (config_invalid_) {
        EndstoneServer::getLogger().error("endstone.toml could not be parsed. Fix it and start the server again. "
                                          "Stopping the server.");
        shutdown();
        return;
    }
    enablePlugins(PluginLoadOrder::Startup);
    if (endgate_enabled_) {
        std::ifstream file(endgate_forwarding_key_file_);
        std::string key;
        for (std::string line; std::getline(file, line);) {
            boost::algorithm::trim(line);
            if (!line.starts_with("-----")) {
                key += line;
            }
        }
        constexpr std::string_view p384_spki_prefix(
            "\x30\x76\x30\x10\x06\x07\x2A\x86\x48\xCE\x3D\x02\x01\x06\x05\x2B\x81\x04\x00\x22\x03\x62\x00\x04", 24);
        const auto der = base64_decode<std::string>(key);
        if (!file.is_open()) {
            EndstoneServer::getLogger().error("endgate is enabled, but no forwarding key was found at {0}. Copy "
                                              "keys/forwarding_key.pem from endgate to {0}. Stopping the server.",
                                              endgate_forwarding_key_file_);
            shutdown();
        }
        else if (!der || der->size() != 120 || !der->starts_with(p384_spki_prefix)) {
            EndstoneServer::getLogger().error("endgate is enabled, but {0} is not a P-384 public key. Copy "
                                              "keys/forwarding_key.pem from endgate to {0} again. Stopping the server.",
                                              endgate_forwarding_key_file_);
            shutdown();
        }
        else {
            endgate_forwarding_key_ = key;
        }
    }
}

void EndstoneServer::setLevel(::Level &level)
{
    if (level_) {
        throw std::runtime_error("Level already initialized.");
    }
    level_ = std::make_shared<EndstoneLevel>(level);
    scoreboard_ = EndstoneScoreboard::create(level.getScoreboard());
    command_map_->attach();
    metrics_ = std::make_unique<EndstoneMetrics>(*this);  // start metrics
    loadResourcePacks();
    initRegistries();

    // enable packet rate limiter
    (void)dispatchCommand(getCommandSender(), "reloadpacketlimitconfig");

    // prevent BDS from sending these messages by default - we allow plugin to override these messages
    if (const auto &text_settings_owner =
            server_instance_->getMinecraft()->getServerNetworkHandler()->impl_->dependencies.text_settings;
        text_settings_owner) {
        auto &text_settings = const_cast<ServerTextSettingsBitset &>(text_settings_owner->getEnabledServerTextEvents());
        text_settings_ = text_settings;
        text_settings.reset(std::to_underlying(ServerTextEvent::PlayerConnection));
        text_settings.reset(std::to_underlying(ServerTextEvent::PlayerChangedSkin));
    }
    level._getPlayerDeathManager()->packet_sender_.reset();  // player death

    // #blameMojang - MapItemSavedData tracks players for map updates but never cleans up on disconnect.
    // Each stale tracker pins a 256x256 chunk area in memory. Players come and go, memory only goes up.
    // Fix: actually remove players from map trackers when they leave.
    on_gameplay_user_removed_ = level.getGameplayUserManager()->getGameplayUserRemovedConnector().connect(
        [&](EntityContext &entity) {
            if (auto *player = ::Player::tryGetFromEntity(entity, true); player) {
                for (const auto &data : level.getMapDataManager()->getMapDataMap() | std::ranges::views::values) {
                    data->removeTrackedMapEntity(*player);
                }
            }
        },
        Bedrock::PubSub::ConnectPosition::AtBack, nullptr);

    on_chunk_load_ = level.getLevelChunkEventManager()->getOnChunkLoadedConnector().connect(
        [&](ChunkSource & /*chunk_source*/, LevelChunk &lc, int /*closest_player_distance_squared*/) -> void {
            if (lc.getState() >= ChunkState::Loaded) {
                EndstoneEventFactory::call<ChunkLoadEvent>(std::make_shared<EndstoneChunk>(lc));
            }
        },
        Bedrock::PubSub::ConnectPosition::AtBack, nullptr);

    on_chunk_unload_ = level.getLevelChunkEventManager()->getOnChunkDiscardedConnector().connect(
        [&](LevelChunk &lc) -> void {
            MainChunkSource::onChunkDiscarded(lc);
            EndstoneEventFactory::call<ChunkUnloadEvent>(std::make_shared<EndstoneChunk>(lc));
        },
        Bedrock::PubSub::ConnectPosition::AtBack, nullptr);

    on_map_created_ = static_cast<ServerMapDataManager *>(level.getMapDataManager().get().access())
                          ->getOnCreateMapSavedDataConnector()
                          .connect(
                              [&](const MapItemSavedData &map_data) {
                                  // The map origin isn't initialized yet at this point.
                                  // Defer the event to the next tick to ensure all data is fully set.
                                  process_queue_.enqueue([this, id = map_data.getMapId().raw_id]() {
                                      if (const auto map = getMap(id)) {
                                          EndstoneEventFactory::call<MapInitializeEvent>(map.value());
                                      }
                                  });
                              },
                              Bedrock::PubSub::ConnectPosition::AtBack, nullptr);

    enablePlugins(PluginLoadOrder::PostWorld);
    EndstoneEventFactory::call<ServerLoadEvent>(ServerLoadEvent::LoadType::Startup);
}

void EndstoneServer::initRegistries()
{
    registries_.insert_or_assign(typeid(ActorType), EndstoneRegistry<ActorType, std::string>::create());
    registries_.insert_or_assign(typeid(BlockType), EndstoneRegistry<BlockType, ::BlockType>::create());
    registries_.insert_or_assign(typeid(Enchantment), EndstoneRegistry<Enchantment, ::Enchant>::create());
    registries_.insert_or_assign(typeid(ItemType), EndstoneRegistry<ItemType, ::Item>::create());
    BlockStateRegistry::get().unregisterBlockStates();
    ::BlockState::forEachState([](const auto &state) {
        BlockStateRegistry::get().registerBlockState(state);
        return true;
    });
}

void EndstoneServer::setResourcePackRepository(IResourcePackRepository &repo)
{
    if (resource_pack_repository_) {
        throw std::runtime_error("Resource pack repository already set.");
    }
    resource_pack_repository_ = &repo;
}

const std::string *EndstoneServer::getContentKey(const PackIdVersion &pack_id) const
{
    const auto it = content_keys_.find(pack_id);
    return it == content_keys_.end() ? nullptr : &it->second;
}

bool EndstoneServer::getAllowClientPacks() const
{
    return allow_client_packs_;
}

const std::vector<std::string> &EndstoneServer::getStunServers() const
{
    return stun_servers_;
}

bool EndstoneServer::logCommands() const
{
    return log_commands_;
}

bool EndstoneServer::isServerTextEnabled(ServerTextEvent event) const
{
    return text_settings_.getEnabledServerTextEvents().test(std::to_underlying(event));
}

bool EndstoneServer::isEndgateEnabled() const
{
    return endgate_enabled_;
}

const std::string &EndstoneServer::getEndgateForwardingKey() const
{
    return endgate_forwarding_key_;
}

const PacketLimiter &EndstoneServer::getPacketLimiter() const
{
    return packet_limiter_;
}

int EndstoneServer::getConnectionThrottle() const
{
    return endgate_enabled_ ? 0 : connection_throttle_;
}

const ActivationRangeConfig &EndstoneServer::getActivationRangeConfig() const
{
    return activation_range_config_;
}

std::optional<EndstoneServer::ServerListPing> EndstoneServer::getServerListPing() const
{
    std::scoped_lock lock(server_list_ping_lock_);
    return server_list_ping_;
}

void EndstoneServer::loadResourcePacks()
{
    auto &repo = *resource_pack_repository_;
    const auto *manager = level_->getHandle().getClientResourcePackManager();
    auto &level_stack = const_cast<ResourcePackStack &>(manager->getStack(ResourcePackStackType::LEVEL));

    // Packs listed in world_resource_packs.json are already on the stack
    std::unordered_set<PackIdVersion> seen;
    for (const auto &pack_instance : level_stack.stack) {
        seen.insert(pack_instance.getManifest().getIdentity());
    }

    // Activate the archives dropped into resource_packs, which BDS discovers but leaves off the stack
    std::vector<PackInstanceId> pack_ids;
    for (const auto *pack : repo.getPacksByResourceLocation(PackOrigin::User)) {
        const auto &manifest = pack->getManifest();

        // Behavior packs live in the same origin, but belong to the server, not the client stack
        if (manifest.getPackType() != PackType::Resources) {
            continue;
        }

        // An extracted pack is left to world_resource_packs.json, as it is in vanilla
        if (!isArchivePack(manifest.getLocation())) {
            continue;
        }

        // Already activated, either by world_resource_packs.json or by a duplicate of this pack
        if (!seen.insert(manifest.getIdentity()).second) {
            continue;
        }

        if (auto key = readContentKey(manifest.getLocation(), getLogger()); !key.empty()) {
            content_keys_[manifest.getIdentity()] = std::move(key);
        }
        pack_ids.emplace_back(manifest.getIdentity(), std::string{});
    }

    std::vector<PackInstance> pack_instances;
    pack_instances.reserve(pack_ids.size());
    repo.getResourcePacksByPackId(pack_ids, pack_instances);

    for (auto &pack_instance : pack_instances) {
        const auto &manifest = pack_instance.getManifest();
        const bool encrypted = content_keys_.contains(manifest.getIdentity());
        getLogger().info("Loading resource pack {} v{}{}", manifest.getNameRaw(),
                         manifest.getIdentity().version.asString(),
                         encrypted ? ColorFormat::Green + " [encrypted]" : "");
        level_stack.stack.push_back(std::move(pack_instance));
    }
}

std::string EndstoneServer::getName() const
{
    return "Endstone";
}

std::string EndstoneServer::getVersion() const
{
    return ENDSTONE_VERSION;
}

std::string EndstoneServer::getMinecraftVersion() const
{
    return std::format("{}.{}", SharedConstants::MinorVersion, SharedConstants::PatchVersion);
}

int EndstoneServer::getProtocolVersion() const
{
    return SharedConstants::NetworkProtocolVersion;
}

Logger &EndstoneServer::getLogger() const
{
    return logger_;
}

Language &EndstoneServer::getLanguage() const
{
    return *language_;
}

EndstoneCommandMap &EndstoneServer::getCommandMap() const
{
    return *command_map_;
}

PluginManager &EndstoneServer::getPluginManager() const
{
    return *plugin_manager_;
}

EndstonePluginManager &EndstoneServer::getEndstonePluginManager() const
{
    return *plugin_manager_;
}

Nullable<PluginCommand> EndstoneServer::getPluginCommand(std::string name) const
{
    return command_map_->getCommand(name).as<PluginCommand>();
}

NotNull<ConsoleCommandSender> EndstoneServer::getCommandSender() const
{
    return command_sender_;
}

bool EndstoneServer::dispatchCommand(const NotNull<CommandSender> &sender, std::string command_line) const
{
    return command_map_->dispatch(sender, std::move(command_line));
}

void EndstoneServer::loadPlugins()
{
    plugin_manager_->registerLoader(std::make_unique<CppPluginLoader>(*this));
    plugin_manager_->registerLoader(std::make_unique<PythonPluginLoader>(*this));

    auto plugin_dir = fs::current_path() / "plugins";

    if (exists(plugin_dir)) {
        plugin_manager_->loadPlugins(plugin_dir.string());
    }
    else {
        create_directories(plugin_dir);
    }
}

void EndstoneServer::enablePlugins(PluginLoadOrder type)
{
    if (type == PluginLoadOrder::PostWorld) {
        command_map_->setPluginNames();
        DefaultPermissions::registerCorePermissions();
        MinecraftDefaultPermissions::registerCorePermissions();
    }

    auto plugins = plugin_manager_->getPlugins();
    for (const auto &plugin : plugins) {
        if (!plugin->isEnabled() && plugin->getDescription().getLoad() == type) {
            enablePlugin(plugin);
        }
    }
}

void EndstoneServer::enablePlugin(const NotNull<Plugin> &plugin)
{
    auto perms = plugin->getDescription().getPermissions();
    for (const auto &perm : perms) {
        if (plugin_manager_->getPermission(perm.getName()) == nullptr) {
            plugin_manager_->addPermission(std::make_shared<Permission>(perm));
        }
        else {
            getLogger().error("Plugin {} tried to register permission '{}' that was already registered.",
                              plugin->getDescription().getFullName(), perm.getName());
        }
    }
    plugin_manager_->dirtyPermissibles(PermissionLevel::Default);
    plugin_manager_->dirtyPermissibles(PermissionLevel::Operator);
    plugin_manager_->dirtyPermissibles(PermissionLevel::Console);
    plugin_manager_->enablePlugin(plugin);
}

void EndstoneServer::disablePlugins() const
{
    plugin_manager_->disablePlugins();
}

Scheduler &EndstoneServer::getScheduler() const
{
    return *scheduler_;
}

EndstoneScheduler &EndstoneServer::getEndstoneScheduler() const
{
    return *scheduler_;
}

Nullable<Level> EndstoneServer::getLevel() const
{
    return level_;
}

Nullable<EndstoneLevel> EndstoneServer::getEndstoneLevel() const
{
    return level_;
}

std::vector<NotNull<Player>> EndstoneServer::getOnlinePlayers() const
{
    std::vector<NotNull<Player>> result;
    if (!level_) {
        return result;
    }
    level_->getHandle().forEachPlayer([&](const ::Player &player) {
        result.emplace_back(player.getEndstoneActor<EndstonePlayer>());
        return true;
    });
    return result;
}

int EndstoneServer::getMaxPlayers() const
{
    return getServer().getMinecraft()->getServerNetworkHandler()->getMaxNumPlayers();
}

void EndstoneServer::setMaxPlayers(int max_players)
{
    Preconditions::checkArgument(max_players >= 0, "Max number of players must be >= 0");
    getServer().getMinecraft()->getServerNetworkHandler()->setMaxNumPlayers(max_players);
}

Nullable<Player> EndstoneServer::getPlayer(UUID id) const
{
    if (!level_) {
        return nullptr;
    }
    if (auto *player = level_->getHandle().getPlayer(EndstoneUUID::toMinecraft(id))) {
        return player->getEndstoneActor<EndstonePlayer>();
    }
    return nullptr;
}

Nullable<Player> EndstoneServer::getPlayer(std::string name) const
{
    for (const auto &player : getOnlinePlayers()) {
        if (boost::iequals(player->getName(), name)) {
            return player;
        }
    }
    return nullptr;
}

int EndstoneServer::getPort() const
{
    return getSignalingPort();
}

bool EndstoneServer::getOnlineMode() const
{
    return getServer().getMinecraft()->getServerNetworkHandler()->network_server_config_.require_trusted_authentication;
}

void EndstoneServer::shutdown()
{
    halt();
}

void EndstoneServer::reload()
{
    if (!level_) {
        throw std::runtime_error("Level has not been loaded yet.");
    }
    command_map_->clearCommands();

    // Wait for at most 2.5 seconds for plugins to close their async tasks
    plugin_manager_->disablePlugins();
    auto &scheduler = static_cast<EndstoneScheduler &>(getScheduler());
    for (int poll_count = 0; poll_count < 50 && !scheduler.getActiveWorkers().empty(); ++poll_count) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    for (const auto &worker : scheduler.getActiveWorkers()) {
        const auto &description = worker.owner_->getDescription();
        getLogger().error("Nag author(s): '{}' of '{}' about the following: {}",
                          detail::join(description.getAuthors(), ", "), description.getFullName(),
                          "This plugin is not properly shutting down its async tasks when it is being reloaded. This "
                          "may cause conflicts with the newly loaded version of the plugin");
    }
    scheduler.removeCancelledTasks();

    plugin_manager_->clearPlugins();
    reloadData();
    loadPlugins();
    enablePlugins(PluginLoadOrder::Startup);
    enablePlugins(PluginLoadOrder::PostWorld);
    EndstoneEventFactory::call<ServerLoadEvent>(ServerLoadEvent::LoadType::Reload);

    // sync commands
    for (const auto &player : getOnlinePlayers()) {
        player->updateCommands();
    }
}

void EndstoneServer::reloadData()
{
    if (!level_) {
        throw std::runtime_error("Level has not been loaded yet.");
    }
    server_instance_->onRequestResourceReload();
    level_->getHandle().loadFunctionManager();
}

void EndstoneServer::broadcast(const Message &message, const std::string &permission) const
{
    std::unordered_set<NotNull<CommandSender>> recipients;
    for (const auto &permissible : getPluginManager().getPermissionSubscriptions(permission)) {
        if (const auto sender = permissible.as<CommandSender>();
            sender && !sender.is<BlockCommandSender>() && sender->hasPermission(permission)) {
            recipients.insert(sender.value());
        }
    }

    auto event = EndstoneEventFactory::call<BroadcastMessageEvent>(!isPrimaryThread(), message, recipients);

    if (event->isCancelled()) {
        return;
    }

    for (const auto &recipient : event->getRecipients()) {
        recipient->sendMessage(event->getMessage());
    }
}

void EndstoneServer::broadcastMessage(const Message &message) const
{
    broadcast(message, BroadcastChannelUser);
}

void EndstoneServer::setMainThread(std::thread::id thread_id)
{
    mainThread() = thread_id;
}

bool EndstoneServer::isPrimaryThread() const
{
    const std::thread::id invalid;
    const auto main_thread = mainThread();
    if (main_thread == invalid) {
        return false;
    }
    const auto server_thread =
        server_instance_ != nullptr ? server_instance_->server_instance_thread_.get_id() : invalid;
    if (server_thread == invalid) {
        return std::this_thread::get_id() == main_thread;
    }
    return std::this_thread::get_id() == server_thread;
}

bool EndstoneServer::deferToServerThread(std::function<void()> task) const
{
    if (isPrimaryThread()) {
        return false;
    }
    process_queue_.enqueue(std::move(task));
    return true;
}

moodycamel::ConcurrentQueue<std::function<void()>> &EndstoneServer::getProcessQueue() const
{
    return process_queue_;
}

ItemFactory &EndstoneServer::getItemFactory() const
{
    return EndstoneItemFactory::instance();
}

Nullable<Scoreboard> EndstoneServer::getScoreboard() const
{
    return scoreboard_;
}

NotNull<Scoreboard> EndstoneServer::createScoreboard()
{
    if (!level_) {
        throw std::runtime_error("Level has not been loaded yet.");
    }
    auto registry = CommandSoftEnumRegistry();
    auto board = std::make_unique<ServerScoreboard>(registry, nullptr, level_->getHandle().getGameplayUserManager());
    board->setPacketSender(level_->getHandle().getPacketSender());
    return EndstoneScoreboard::create(std::move(board));
}

float EndstoneServer::getCurrentMillisecondsPerTick()
{
    std::scoped_lock lock(stats_lock_);
    return current_mspt_;
}

float EndstoneServer::getAverageMillisecondsPerTick()
{
    std::scoped_lock lock(stats_lock_);
    return std::accumulate(std::begin(average_mspt_), std::end(average_mspt_), 0.0F) / SharedConstants::TicksPerSecond;
}

float EndstoneServer::getCurrentTicksPerSecond()
{
    return std::min(1.0F * SharedConstants::TicksPerSecond, 1000.0F / std::max(1.0F, getCurrentMillisecondsPerTick()));
}

float EndstoneServer::getAverageTicksPerSecond()
{
    std::scoped_lock lock(stats_lock_);
    return std::accumulate(std::begin(average_mspt_), std::end(average_mspt_), 0.0F,
                           [](float sum, float mspt) {
                               return sum +
                                      std::min(1.0F * SharedConstants::TicksPerSecond, 1000.0F / std::max(1.0F, mspt));
                           }) /
           SharedConstants::TicksPerSecond;
}

float EndstoneServer::getCurrentTickUsage()
{
    return std::min(1.0F, getCurrentMillisecondsPerTick() / SharedConstants::MilliSecondsPerTick);
}

float EndstoneServer::getAverageTickUsage()
{
    std::scoped_lock lock(stats_lock_);
    return std::accumulate(std::begin(average_mspt_), std::end(average_mspt_), 0.0F,
                           [](float sum, float mspt) {
                               return sum + std::min(1.0F, mspt / SharedConstants::MilliSecondsPerTick);
                           }) /
           SharedConstants::TicksPerSecond;
}

std::chrono::system_clock::time_point EndstoneServer::getStartTime()
{
    return start_time_;
}

NotNull<BossBar> EndstoneServer::createBossBar(std::string title, BarColor color, BarStyle style) const
{
    return EndstoneBossBar::create(std::move(title), color, style);
}

NotNull<BossBar> EndstoneServer::createBossBar(std::string title, BarColor color, BarStyle style,
                                               std::vector<BarFlag> flags) const
{
    return EndstoneBossBar::create(std::move(title), color, style, flags);
}

NotNull<BlockData> EndstoneServer::createBlockData(BlockTypeId type) const
{
    return createBlockData(std::move(type), {});
}

NotNull<BlockData> EndstoneServer::createBlockData(BlockTypeId type, BlockStates block_states) const
{
    std::unordered_map<std::string, std::variant<int, std::string, bool>> states;
    for (const auto &state : block_states) {
        std::visit(overloaded{[&](auto &&arg) {
                       states.emplace(state.first, arg);
                   }},
                   state.second);
    }
    const auto block_descriptor =
        ScriptModuleMinecraft::ScriptBlockUtils::createBlockDescriptor(std::string(type), states);
    const auto *block = block_descriptor.tryGetBlockNoLogging();
    Preconditions::checkArgument(block != nullptr, "Block type {} cannot be found in the registry.", type);
    return std::make_shared<EndstoneBlockData>(const_cast<::Block &>(*block));
}

PlayerBanList &EndstoneServer::getBanList() const
{
    return *player_ban_list_;
}

IpBanList &EndstoneServer::getIpBanList() const
{
    return *ip_ban_list_;
}

ServiceManager &EndstoneServer::getServiceManager() const
{
    return *service_manager_;
}

Nullable<Recipe> EndstoneServer::getRecipe(Identifier<Recipe> id) const
{
    if (!level_) {
        return nullptr;
    }
    const auto &recipes = level_->getHandle().getRecipes().getRecipesAllTags();
    for (const auto *tag : RECIPE_TAGS) {
        const auto it = std::ranges::find_if(recipes, [tag](const auto &entry) { return entry.first == *tag; });
        if (it == recipes.end()) {
            continue;
        }
        for (const auto &[recipe_id, recipe] : it->second) {
            if (RecipeId(recipe_id) == id) {
                return EndstoneRecipe::fromMinecraft(*recipe);
            }
        }
    }
    return nullptr;
}

std::vector<NotNull<Recipe>> EndstoneServer::getRecipes() const
{
    std::vector<NotNull<Recipe>> result;
    if (!level_) {
        return result;
    }
    const auto &recipes = level_->getHandle().getRecipes().getRecipesAllTags();
    const auto campfire = std::ranges::find_if(recipes, [](const auto &entry) { return entry.first == CAMPFIRE_TAG; });
    for (const auto *tag : RECIPE_TAGS) {
        const auto it = std::ranges::find_if(recipes, [tag](const auto &entry) { return entry.first == *tag; });
        if (it == recipes.end()) {
            continue;
        }
        for (const auto &[recipe_id, recipe] : it->second) {
            if (*tag == SOUL_CAMPFIRE_TAG && campfire != recipes.end() && campfire->second.contains(recipe_id)) {
                continue;
            }
            if (const auto entry = EndstoneRecipe::fromMinecraft(*recipe)) {
                result.push_back(entry.value());
            }
        }
    }
    return result;
}

Nullable<IRegistry> EndstoneServer::_getRegistry(ClassInfo type) const
{
    const auto it = registries_.find(type);
    if (registries_.end() == it) {
        return nullptr;
    }
    return it->second;
}

Nullable<MapView> EndstoneServer::getMap(std::int64_t id) const
{
    if (!level_) {
        return nullptr;
    }
    const auto *saved_data = level_->getHandle().getMapSavedData(ActorUniqueID(id));
    if (!saved_data) {
        return nullptr;
    }
    return saved_data->getMapView();
}

NotNull<MapView> EndstoneServer::createMap(const NotNull<Dimension> &dimension) const
{
    auto &dim = static_cast<const EndstoneDimension &>(*dimension).getHandle();
    auto &level = dim.getLevel();
    // TODO: should we use dimension spawn point instead of BlockPos::ZERO?
    // creates a new map at world spawn with the scale of 3, without tracking position and unlimited tracking
    const auto &map = level.createMapSavedData(ActorUniqueID::INVALID_ID, BlockPos::ZERO, dim.getDimensionId(), 3);
    return map.getMapView();
}

NotNull<EndstoneScoreboard> EndstoneServer::getPlayerBoard(const EndstonePlayer &player) const
{
    auto it = player_boards_.find(player.getUniqueId());
    if (it == player_boards_.end()) {
        return scoreboard_.value();
    }
    return it->second;
}

void EndstoneServer::setPlayerBoard(EndstonePlayer &player, const NotNull<Scoreboard> &scoreboard)
{
    auto &old_board = getPlayerBoard(player)->getHandle();
    auto &new_board = static_cast<EndstoneScoreboard &>(*scoreboard).getHandle();

    if (&old_board == &new_board) {
        return;
    }

    // remove player from the old board
    getPlayerBoard(player)->resetScores(NotNull<Player>(player));

    std::unordered_set<const ::Objective *> removed;
    for (const auto &slot : old_board.getDisplayObjectiveSlotNames()) {
        const auto *display = old_board.getDisplayObjective(slot);
        if (!display || !display->isValid() || !removed.insert(&display->getObjective()).second) {
            continue;
        }
        const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::RemoveObjective);
        std::static_pointer_cast<RemoveObjectivePacket>(packet)->payload.objective_name =
            display->getObjective().getName();
        player.getHandle().sendNetworkPacket(*packet);
    }

    // update tracking records
    if (scoreboard == scoreboard_) {
        player_boards_.erase(player.getUniqueId());
    }
    else {
        player_boards_.insert_or_assign(player.getUniqueId(), scoreboard.cast<EndstoneScoreboard>());
    }

    // add player to the new board
    new_board.onPlayerJoined(player.getHandle());
}

void EndstoneServer::removePlayerBoard(EndstonePlayer &player)
{
    player_boards_.erase(player.getUniqueId());
}

void EndstoneServer::startTick()
{
    tick_start_ = std::chrono::steady_clock::now();
}

void EndstoneServer::tick(std::uint64_t current_tick, const std::function<void()> &tick_function)
{
    // A frame can run several ticks, so the previous one ends where this one starts
    endTick();

    if (!isRunning()) {
        stopServer();
    }
    scheduler_->mainThreadHeartbeat(current_tick);
    for (std::function<void()> task; process_queue_.try_dequeue(task);) {
        try {
            task();
        }
        catch (const std::exception &e) {
            getLogger().error("Could not execute a server task: {}", e.what());
        }
    }
    tick_function();
    for (const auto &p : getOnlinePlayers()) {
        static_cast<EndstonePlayer &>(*p).checkOpStatus();
        static_cast<EndstonePlayer &>(*p).checkLevelChange();
    }
    if (current_tick % SharedConstants::TicksPerSecond == 0) {
        ServerListPing ping{getServer().server_name_, level_->getName(),
                            EndstoneGameMode::fromMinecraft(level_->getHandle().getDefaultGameType()),
                            static_cast<int>(getOnlinePlayers().size()), getMaxPlayers()};
        std::scoped_lock lock(server_list_ping_lock_);
        server_list_ping_ = std::move(ping);
    }
    tick_pending_ = true;
}

void EndstoneServer::endTick()
{
    if (!tick_pending_) {
        return;
    }
    const auto end = std::chrono::steady_clock::now();
    const auto mspt = std::chrono::duration<float, std::milli>(end - tick_start_).count();
    tick_start_ = end;
    tick_pending_ = false;

    std::scoped_lock lock(stats_lock_);
    current_mspt_ = mspt;
    average_mspt_[tick_index_] = mspt;
    tick_index_ = (tick_index_ + 1) % SharedConstants::TicksPerSecond;
}

bool EndstoneServer::isRunning()
{
    return running_;
}

void EndstoneServer::halt()
{
    running_ = false;
}

void EndstoneServer::stopServer()
{
    if (has_stopped_) {
        return;
    }
    has_stopped_ = true;
    server_instance_->getMinecraft()->requestServerShutdown();
}

ServerInstance &EndstoneServer::getServer() const
{
    return *server_instance_;
}

RemoteConnector &EndstoneServer::getRemoteConnector() const
{
    return *getServer().getMinecraft()->getServerNetworkHandler()->network_.getRemoteConnector();
}

bool EndstoneServer::isUsingNetherNet() const
{
    return getServer().getMinecraft()->getServerNetworkHandler()->network_._isUsingNetherNetTransportLayer();
}

std::uint16_t EndstoneServer::getSignalingPort() const
{
    const auto &connector = static_cast<const NetherNetConnector &>(getRemoteConnector());
    const auto &transport = static_cast<const NetherNet::SimpleNetworkInterfaceImpl &>(*connector.transport_);
    const auto *signaling = transport.signaling_interface_.get();
    if (!signaling) {
        return 0;
    }
    return static_cast<const EndstoneHttpSignalingServer &>(*signaling).port();
}

EndstoneServer &EndstoneServer::getInstance()
{
    return entt::locator<EndstoneServer>::value();
}

}  // namespace endstone::core
