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

#include <functional>
#include <memory>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

#include <nlohmann/json.hpp>

#include "bedrock/network/connection_request.h"
#include "bedrock/network/sub_client_connection_request.h"
#include "bedrock/world/events/player_events.h"
#include "bedrock/world/item/item_stack.h"
#include "bedrock/world/level/block_pos.h"
#include "endstone/core/actor/mob.h"
#include "endstone/core/inventory/player_inventory.h"
#include "endstone/core/util/uuid.h"
#include "endstone/player.h"
#include "endstone/util/pointers.h"
#include "permissions/permissible_base.h"

class Block;
class ExperienceOrb;
class Packet;
class Player;
class ServerNetworkHandler;

namespace endstone::core {

struct EndstoneServerPlayerComponent {
    struct BlockPlaceOverride {
        BlockPos pos;
        const ::Block *placed;
        const ::Block *block;
    };

    bool internal_teleport = false;
    bool internal_disconnect = false;
    ExperienceOrb *touching_experience_orb = nullptr;
    int inventory_transaction_depth = 0;
    std::vector<std::pair<int, ::ItemStack>> inventory_transaction_pending_restores;
    std::optional<BlockPlaceOverride> block_place_override;
};

class EndstonePlayer : public EndstoneMobBase<Player, ::Player> {
public:
    EndstonePlayer(EndstoneServer &server, ::Player &player);

    // Permissible
    [[nodiscard]] PermissionLevel getPermissionLevel() const override;
    [[nodiscard]] bool isPermissionSet(std::string name) const override;
    [[nodiscard]] bool isPermissionSet(const NotNull<Permission> &perm) const override;
    [[nodiscard]] bool hasPermission(std::string name) const override;
    [[nodiscard]] bool hasPermission(const NotNull<Permission> &perm) const override;
    NotNull<PermissionAttachment> addAttachment(const NotNull<Plugin> &plugin, const std::string &name,
                                                bool value) override;
    NotNull<PermissionAttachment> addAttachment(const NotNull<Plugin> &plugin) override;
    void removeAttachment(const NotNull<PermissionAttachment> &attachment) override;
    void recalculatePermissions() override;
    [[nodiscard]] std::unordered_set<NotNull<PermissionAttachmentInfo>> getEffectivePermissions() const override;

    // CommandSender
    void sendMessage(const Message &message) const override;
    void sendErrorMessage(const Message &message) const override;
    [[nodiscard]] std::string getName() const override;

    // Actor
    void remove() override;
    bool teleport(const Location &location) override;

    // OfflinePlayer
    [[nodiscard]] UUID getUniqueId() const override;

    // Player
    [[nodiscard]] bool isOp() const override;
    void setOp(bool value) override;
    [[nodiscard]] std::string getXuid() const override;
    [[nodiscard]] SocketAddress getAddress() const override;
    void transfer(std::string host, int port) const override;
    void kick(std::string message) const override;
    bool performCommand(std::string command) const override;  // NOLINT(*-use-nodiscard)
    [[nodiscard]] bool isSneaking() const override;
    void setSneaking(bool sneak) override;
    [[nodiscard]] bool isSprinting() const override;
    void setSprinting(bool sprinting) override;
    void playSound(Location location, std::string sound, float volume, float pitch) override;
    void stopSound(std::string sound) override;
    void stopAllSounds() override;
    void giveExp(int amount) override;
    void giveExpLevels(int amount) override;
    [[nodiscard]] float getExpProgress() const override;
    void setExpProgress(float progress) override;
    [[nodiscard]] int getExpLevel() const override;
    void setExpLevel(int level) override;
    [[nodiscard]] int getTotalExp() const override;
    [[nodiscard]] bool getAllowFlight() const override;
    void setAllowFlight(bool flight) override;
    [[nodiscard]] bool isFlying() const override;
    void setFlying(bool value) override;
    [[nodiscard]] bool isCrawling() const override;
    [[nodiscard]] float getFlySpeed() const override;
    void setFlySpeed(float value) const override;
    [[nodiscard]] float getWalkSpeed() const override;
    void setWalkSpeed(float value) const override;
    [[nodiscard]] NotNull<Scoreboard> getScoreboard() const override;
    void setScoreboard(const NotNull<Scoreboard> &scoreboard) override;
    void sendActionBar(std::string message) const override;
    void sendPopup(std::string message) const override;
    void sendTip(std::string message) const override;
    void sendToast(std::string title, std::string content) const override;
    void sendTitle(std::string title, std::string subtitle) const override;
    void sendTitle(std::string title, std::string subtitle, int fade_in, int stay, int fade_out) const override;
    void resetTitle() const override;
    void spawnParticle(std::string name, Location location) const override;
    void spawnParticle(std::string name, float x, float y, float z) const override;
    void spawnParticle(std::string name, Location location,
                       std::optional<std::string> molang_variables_json) const override;
    void spawnParticle(std::string name, float x, float y, float z,
                       std::optional<std::string> molang_variables_json) const override;
    [[nodiscard]] std::chrono::milliseconds getPing() const override;
    void updateCommands() const override;

    [[nodiscard]] NotNull<PlayerInventory> getInventory() const override;
    [[nodiscard]] NotNull<Inventory> getEnderChest() const override;
    [[nodiscard]] GameMode getGameMode() const override;
    void setGameMode(GameMode mode) override;
    [[nodiscard]] std::string getLocale() const override;
    [[nodiscard]] std::string getDeviceOS() const override;
    [[nodiscard]] std::string getDeviceId() const override;
    [[nodiscard]] std::string getGameVersion() const override;
    [[nodiscard]] Skin getSkin() const override;
    void sendForm(FormVariant form) override;
    void closeForm() override;
    void sendPacket(int packet_id, std::string_view payload) const override;
    void sendMap(const NotNull<MapView> &map) override;

    [[nodiscard]] bool canOpenContainer(const NotNull<EndstoneBlock> &block);
    void onContainerOpened(const PlayerOpenedContainerEvent &event);
    void onContainerClosed();
    void onFormClose(std::uint32_t form_id, PlayerFormCloseReason reason);
    void onFormResponse(std::uint32_t form_id, const nlohmann::json &json);
    void doFirstSpawn();
    [[nodiscard]] bool isOnline() const { return online_; }
    void initFromConnectionRequest(std::variant<std::reference_wrapper<const ::ConnectionRequest>,
                                                std::reference_wrapper<const ::SubClientConnectionRequest>>
                                       request);
    void setForwardedAddress(std::string hostname);
    void disconnect();
    void updateAbilities() const;
    void checkOpStatus();
    void checkLevelChange();

private:
    friend class ::ServerNetworkHandler;

    bool deferToServerThread(std::function<void(EndstonePlayer &)> deliver) const;
    void sendNetworkPacket(std::shared_ptr<::Packet> packet) const;

    struct OpenContainer {
        void setBlock(const NotNull<EndstoneBlock> &owner);
        ContainerType type = ContainerType::NONE;
        Nullable<Block> block;
        ActorUniqueID actor_id;
        Nullable<EndstoneBlockInventory> inventory;
        bool ender_chest = false;
    };
    std::optional<OpenContainer> open_container_;
    template <typename EventType>
    bool sendInventoryEvent(const OpenContainer &container);

    UUID uuid_;
    std::string xuid_;
    SocketAddress address_;  // Cached, the connection is gone by the time we disconnect
    std::shared_ptr<PermissibleBase> perm_;
    NotNull<EndstonePlayerInventory> inventory_;
    NotNull<EndstoneInventory> ender_chest_;
    std::string locale_ = "en_US";
    std::string device_os_ = "Unknown";
    std::string device_id_;
    std::string game_version_;
    std::uint32_t form_ids_ = 0xffff;  // Set to a large value to avoid collision with forms created by script api
    std::unordered_map<std::uint32_t, FormVariant> forms_;
    bool online_ = false;
    bool last_op_status_ = false;
    int old_level_ = -1;
};

}  // namespace endstone::core
