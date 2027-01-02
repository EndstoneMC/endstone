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

#include "bedrock/world/actor/player/player.h"

#include <algorithm>
#include <stdexcept>

#include "bedrock/entity/components/abilities_component.h"
#include "bedrock/entity/components/actor_game_type_component.h"
#include "bedrock/entity/components/player_component.h"
#include "bedrock/entity/utilities/synched_actor_data_access.h"
#include "bedrock/network/packet/available_commands_packet.h"
#include "bedrock/network/packet/mob_equipment_packet.h"
#include "bedrock/network/packet/set_spawn_position_packet.h"
#include "bedrock/symbol.h"
#include "bedrock/textobject/text_object.h"
#include "bedrock/util/color_format.h"
#include "bedrock/world/actor/actor_flags.h"
#include "bedrock/world/actor/actor_value_validation.h"
#include "bedrock/world/actor/provider/player_movement.h"
#include "bedrock/world/item/components/wearable_item_component.h"
#include "bedrock/world/level/block/vanilla_block_type_ids.h"
#include "bedrock/world/level/dimension/vanilla_dimensions.h"
#include "bedrock/world/level/level.h"

Player *Player::tryGetFromEntity(EntityContext &entity, const bool include_removed)
{
    if (!entity.hasComponent<PlayerComponent>()) {
        return nullptr;
    }
    return static_cast<Player *>(Actor::tryGetFromEntity(entity, include_removed));
}

bool Player::hasBedPosition() const
{
    if (player_respawn_point_.spawn_block_pos == BlockPos::MIN) {
        return false;
    }
    return player_respawn_point_.dimension == VanillaDimensions::Overworld;
}

const BlockPos &Player::getBedPosition() const
{
    return player_respawn_point_.spawn_block_pos;
}

bool Player::hasRespawnPosition() const
{
    return player_respawn_point_.player_position != BlockPos::MIN &&
           player_respawn_point_.dimension != VanillaDimensions::Undefined;
}

const BlockPos &Player::getSpawnPosition() const
{
    return player_respawn_point_.player_position;
}

DimensionType Player::getSpawnDimension() const
{
    return player_respawn_point_.dimension;
}

const PlayerInventory &Player::getSupplies() const
{
    return *inventory_;
}

PlayerInventory &Player::getSupplies()
{
    return *inventory_;
}

const Container &Player::getInventory() const
{
    return inventory_->getContainer();
}

Container &Player::getInventory()
{
    return inventory_->getContainer();
}

EnderChestContainer *Player::getEnderChestContainer()
{
    return ender_chest_inventory_.get();
}

const EnderChestContainer *Player::getEnderChestContainer() const
{
    return ender_chest_inventory_.get();
}

int Player::getSelectedItemSlot() const
{
    return inventory_->getSelectedSlot().slot;
}

const ItemStack &Player::setSelectedSlot(int slot)
{
    if (isClientSide()) {
        return ItemStack::EMPTY_ITEM;
    }
    if (!inventory_->selectSlot(slot, CONTAINER_ID_INVENTORY)) {
        return ItemStack::EMPTY_ITEM;
    }
    const auto &container = inventory_->getContainer();
    const auto &item = container.getItem(slot);
    const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::PlayerEquipment);
    const auto pk = std::static_pointer_cast<MobEquipmentPacket>(packet);
    pk->payload.runtime_id = getRuntimeID();
    pk->payload.item = item;
    pk->payload.slot = slot;
    pk->payload.selected_slot = slot;
    pk->payload.container_id = CONTAINER_ID_INVENTORY;
    getDimension().sendPacketForEntity(*this, *pk, nullptr);
    return item;
}

const std::string &Player::getPlatformOnlineId() const
{
    return platform_online_id_;
}

const std::string &Player::getName() const
{
    return name_;
}

void Player::setCommandPermissions(CommandPermissionLevel permission)
{
    const auto component = getPersistentComponent<AbilitiesComponent>();
    component->abilities.setCommandPermissions(permission);
}

// void Player::setBedRespawnPosition(const BlockPos &bed_position)
// {
//     if (!setSpawnBlockRespawnPosition(bed_position, VanillaDimensions::Overworld)) {
//         return;
//     }
//     TextObjectRoot object;
//     object.addChild<TextObjectText>(ColorFormat::GRAY);
//     object.addChild<TextObjectLocalizedText>("tile.bed.respawnSet");
//     displayTextObjectMessage(object, "", "");
// }

// bool Player::setSpawnBlockRespawnPosition(const BlockPos &spawn_block_position, DimensionType dimension)
// {
//     auto pos = getPosition();
//     pos.y = std::ceilf(getAABB().min.y);
//     const auto is_set =
//         dimension != player_respawn_point_.dimension || player_respawn_point_.spawn_block_pos !=
//         spawn_block_position;
//     player_respawn_point_.player_position = pos;
//     player_respawn_point_.dimension = dimension;
//     ActorValueValidation::validateBlockPos(spawn_block_position, "1 setSpawnPoint");
//     player_respawn_point_.spawn_block_pos = spawn_block_position;
//
//     if (is_initial_spawn_done_ && isAlive() && !respawning_from_the_end_ && !isLoading()) {
//         moveSpawnView(player_respawn_point_.player_position, player_respawn_point_.dimension);
//     }
//
//     if (!getLevel().isClientSide()) {
//         const auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::SetSpawnPosition);
//         auto &pk = *std::static_pointer_cast<SetSpawnPositionPacket>(packet);
//         pk.pos = player_respawn_point_.player_position;
//         pk.spawn_pos_type = SpawnPositionType::PlayerRespawn;
//         pk.dimension_type = player_respawn_point_.dimension;
//         pk.spawn_block_pos = player_respawn_point_.spawn_block_pos;
//         sendNetworkPacket(pk);
//     }
//     return is_set;
// }

bool Player::canSleep() const
{
    if (isSpectator()) {
        return false;
    }
    return isAlive();
}

bool Player::canStackInOffhand(const ItemStack &item) const
{
    const auto &offhand = getOffhandSlot();
    if (!offhand.ItemStackBase::operator bool() ||
        !offhand.sameItem(item, ItemStackBase::COMPARISONOPTIONS_RELEVANTUSERDATA)) {
        return false;
    }
    return offhand.getCount() < item.getMaxStackSize() && offhand.isStackable(item) && !item.isDamaged();
}

void Player::stopGliding()
{
    setStatusFlag(ActorFlags::GLIDING, false);
    queueBBUpdateFromDefinition();
    if (!isClientSide()) {
        PlayerMovement::setElytraFlightTimeTicks(getEntity(), Tick(0));
    }
}

const SerializedSkinRef &Player::getSkin() const
{
    return *skin_;
}

SerializedSkinRef &Player::getSkin()
{
    return *skin_;
}

GameType Player::getPlayerGameType() const
{
    auto game_type = GameType::Undefined;
    if (auto *component = tryGetComponent<ActorGameTypeComponent>(); component) {
        game_type = component->game_type;
    }
    if (game_type == GameType::Default) {
        game_type = getLevel().getDefaultGameType();
    }
    return game_type;
}

PlayerPermissionLevel Player::getPlayerPermissionLevel() const
{
    return getAbilities().getPlayerPermissions();
}

LayeredAbilities &Player::getAbilities()
{
    auto component = getPersistentComponent<AbilitiesComponent>();
    return component->abilities;
}

LayeredAbilities const &Player::getAbilities() const
{
    auto component = getPersistentComponent<AbilitiesComponent>();
    return component->abilities;
}

bool Player::isCrawling() const
{
    return getStatusFlag(ActorFlags::CRAWLING);
}

bool Player::isEmoting() const
{
    return getStatusFlag(ActorFlags::EMOTING);
}

bool Player::isFlying() const
{
    return getAbilities().getBool(AbilitiesIndex::Flying);
}

bool Player::isEquipmentHidden() const
{
    for (const auto slot : {ArmorSlot::Head, ArmorSlot::Torso, ArmorSlot::Legs, ArmorSlot::Feet}) {
        const auto *wearable = static_cast<const WearableItemComponent *>(
            getArmor(slot).getComponent(WearableItemComponent::getIdentifier()));
        if (wearable && wearable->hidesPlayerLocation()) {
            return true;
        }
    }
    const auto *wearable = static_cast<const WearableItemComponent *>(
        getOffhandSlot().getComponent(WearableItemComponent::getIdentifier()));
    if (wearable && wearable->hidesPlayerLocation()) {
        return true;
    }
    const auto &head = getArmor(ArmorSlot::Head);
    if (!head.isBlock()) {
        return false;
    }
    const auto &name = head.getBlockType()->getName();
    return std::ranges::any_of(VanillaBlockTypeGroups::SkullIds,
                               [&](const HashedString &skull) { return name == skull; }) ||
           name == VanillaBlockTypeIds::CarvedPumpkin;
}

int Player::getPlayerLevel() const
{
    const auto *instance = getAttribute("minecraft:player.level");
    if (!instance) {
        return 0;
    }
    return static_cast<int>(instance->getCurrentValue());
}

float Player::getLevelProgress() const
{
    const auto *instance = getAttribute("minecraft:player.experience");
    if (!instance) {
        return 0.0f;
    }
    return instance->getCurrentValue();
}

std::uint32_t Player::getXpNeededForLevelRange(int start, int end) const
{
    auto xp = 0;
    auto current = start;
    while (current < end) {
        if (current > 30) {
            xp += (9 * current - 138);
        }
        else if (current > 15) {
            xp += (5 * current - 38);
        }
        else {
            xp += (2 * current + 7);
        }
        ++current;
    }
    return xp;
}
