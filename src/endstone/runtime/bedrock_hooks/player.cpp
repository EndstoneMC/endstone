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

#include <iostream>
#include <optional>
#include <utility>

#include "bedrock/world/actor/actor_data_ids.h"
#include "bedrock/world/actor/item/experience_orb.h"
#include "bedrock/world/actor/item/item_actor.h"
#include "bedrock/world/actor/projectile/thrown_trident.h"
#include "bedrock/world/level/block/bed_block.h"
#include "bedrock/world/level/block/block.h"
#include "bedrock/world/level/block/vanilla_block_type_ids.h"
#include "bedrock/world/level/block_source.h"
#include "bedrock/world/level/dimension/vanilla_dimensions.h"
#include "endstone/core/actor/item.h"
#include "endstone/core/block/block.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/inventory/item_stack.h"
#include "endstone/core/inventory/player_inventory.h"
#include "endstone/core/level/dimension.h"
#include "endstone/core/player.h"
#include "endstone/core/server.h"
#include "endstone/event/player/player_bed_enter_event.h"
#include "endstone/event/player/player_bed_leave_event.h"
#include "endstone/event/player/player_drop_item_event.h"
#include "endstone/event/player/player_exp_change_event.h"
#include "endstone/event/player/player_item_consume_event.h"
#include "endstone/event/player/player_pickup_arrow_event.h"
#include "endstone/event/player/player_pickup_item_event.h"
#include "endstone/event/player/player_set_spawn_event.h"
#include "endstone/event/player/player_teleport_event.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneEventFactory;
using endstone::core::EndstonePlayer;
using endstone::core::EndstoneServerPlayerComponent;

namespace endstone::runtime {
bool isExecutingSpawnPointCommand();
}  // namespace endstone::runtime

namespace {
struct SpawnPoint {
    BlockPos position;
    DimensionType dimension;

    bool operator==(const SpawnPoint &) const = default;
};

bool callSetSpawnEvent(const endstone::NotNull<EndstonePlayer> &player, std::optional<SpawnPoint> &spawn, bool &forced,
                       endstone::PlayerSetSpawnEvent::Cause cause)
{
    std::optional<endstone::Location> location;
    if (spawn) {
        const auto dimension =
            endstone::core::EndstoneServer::getInstance().getEndstoneLevel()->getDimension(spawn->dimension.value);
        location = endstone::Location{dimension, spawn->position.x, spawn->position.y, spawn->position.z};
    }

    const auto e = EndstoneEventFactory::call<endstone::PlayerSetSpawnEvent>(player, cause, location, forced);
    if (e->isCancelled()) {
        return false;
    }

    forced = e->isForced();
    const auto &new_location = e->getLocation();
    if (new_location == location) {
        return true;
    }
    if (!new_location) {
        spawn.reset();
    }
    else if (new_location->isDimensionLoaded()) {
        const auto dimension = new_location->getDimension();
        spawn = SpawnPoint{BlockPos(new_location->getX(), new_location->getY(), new_location->getZ()),
                           dimension.cast<endstone::core::EndstoneDimension>()->getHandle().getDimensionId()};
    }
    return true;
}

bool setSpawnPoint(Player &player, BlockPos &stand_up_position, const std::optional<SpawnPoint> &spawn, bool forced)
{
    if (!spawn) {
        ENDSTONE_HOOK_CALL_ORIGINAL_NAME(&Player::setRespawnPosition, "Player::setRespawnPosition", &player,
                                         BlockPos::MIN, VanillaDimensions::Undefined);
        return false;
    }
    if (forced) {
        ENDSTONE_HOOK_CALL_ORIGINAL_NAME(&Player::setRespawnPosition, "Player::setRespawnPosition", &player,
                                         spawn->position, spawn->dimension);
        return true;
    }

    const auto changed =
        ENDSTONE_HOOK_CALL_ORIGINAL_NAME(&Player::setSpawnBlockRespawnPosition, "Player::setSpawnBlockRespawnPosition",
                                         &player, spawn->position, spawn->dimension);
    stand_up_position = spawn->position;
    return changed;
}
}  // namespace

void Player::teleportTo(const Vec3 &pos, bool should_stop_riding, int cause, int entity_type, bool keep_velocity)
{
    const auto player = getEndstoneActor<endstone::core::EndstonePlayer>();
    // Do not call PlayerTeleportEvent if EndstonePlayer::teleport was called internally
    // - (for example, when PlayerMoveEvent is cancelled).
    if (auto &state = getEntity().getComponent<endstone::core::EndstoneServerPlayerComponent>();
        state.internal_teleport) {
        state.internal_teleport = false;
        ENDSTONE_HOOK_CALL_ORIGINAL(&Player::teleportTo, this, pos, should_stop_riding, cause, entity_type,
                                    keep_velocity);
        return;
    }

    const endstone::Location to{player->getDimension(), pos.x, pos.y, pos.z, getRotation().x, getRotation().y};
    auto e = EndstoneEventFactory::call<endstone::PlayerTeleportEvent>(player, player->getLocation(), to);
    if (e->isCancelled() || !e->getTo().isDimensionLoaded()) {
        return;
    }

    if (e->getTo().getDimension() != player->getDimension()) {
        player->teleport(e->getTo());
        return;
    }

    auto final_pos = Vec3(e->getTo().getX(), e->getTo().getY(), e->getTo().getZ());
    ENDSTONE_HOOK_CALL_ORIGINAL(&Player::teleportTo, this, final_pos, should_stop_riding, cause, entity_type,
                                keep_velocity);
}

void Player::completeUsingItem()
{
    const auto item = endstone::core::EndstoneItemStack::fromMinecraft(item_in_use_.getItemInUse());
    const auto hand = inventory_->getSelectedSlot().container_id == CONTAINER_ID_INVENTORY
                        ? endstone::EquipmentSlot::Hand
                        : endstone::EquipmentSlot::OffHand;
    auto e = EndstoneEventFactory::call<endstone::PlayerItemConsumeEvent>(
        getEndstoneActor<endstone::core::EndstonePlayer>(), std::move(item), hand);
    if (e->isCancelled()) {
        setStatusFlag(ActorFlags::USINGITEM, false);
        item_in_use_.clearItemInUse(getEntity());
        return;
    }

    ENDSTONE_HOOK_CALL_ORIGINAL(&Player::completeUsingItem, this);
}

void Player::addExperience(int amount)
{
    auto &server = endstone::core::EndstoneServer::getInstance();
    auto *orb = getEntity().getComponent<endstone::core::EndstoneServerPlayerComponent>().touching_experience_orb;
    if (orb == nullptr || !server.getEndstonePluginManager().isEventRegistered<endstone::PlayerExpChangeEvent>()) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&Player::addExperience, this, amount);
        return;
    }
    auto e = EndstoneEventFactory::call<endstone::PlayerExpChangeEvent>(
        getEndstoneActor<endstone::core::EndstonePlayer>(), orb->getEndstoneActor(), amount);
    ENDSTONE_HOOK_CALL_ORIGINAL(&Player::addExperience, this, e->getAmount());
}

bool Player::drop(const ItemStack &item, bool randomly)
{
    const auto player = getEndstoneActor<endstone::core::EndstonePlayer>();
    if (isAlive() && isPlayerInitialized()) {
        const auto drop = endstone::core::EndstoneItemStack::fromMinecraft(item);
        auto e = EndstoneEventFactory::call<endstone::PlayerDropItemEvent>(player, drop);
        if (e->isCancelled()) {
            return false;
        }
    }
    return ENDSTONE_HOOK_CALL_ORIGINAL(&Player::drop, this, item, randomly);
}

bool Player::take(Actor &actor, int unknown, int favored_slot)
{
    if (isClientSide() || !canInteractWithOtherEntitiesInGame()) {
        return false;
    }

    // TODO(refactor): replace with SAPI's ActorBeforeAcquireItemEvent?
    if (::ItemActor::tryGetFromEntity(actor.getEntity())) {
        const auto player = getEndstoneActor<endstone::core::EndstonePlayer>();
        const auto item = actor.getEndstoneActor<endstone::core::EndstoneItem>();
        auto e = EndstoneEventFactory::call<endstone::PlayerPickupItemEvent>(player, item);
        if (e->isCancelled()) {
            return false;
        }
    }
    else if (actor.hasType(ActorType::AbstractArrow)) {
        if (!endstone::core::EndstoneServer::getInstance()
                 .getEndstonePluginManager()
                 .isEventRegistered<endstone::PlayerPickupArrowEvent>()) {
            return ENDSTONE_HOOK_CALL_ORIGINAL(&Player::take, this, actor, unknown, favored_slot);
        }
        ItemStack stack;
        if (actor.hasType(ActorType::Trident)) {
            const auto &trident = static_cast<ThrownTrident &>(actor).trident;
            stack = trident.isNull() ? ItemStack("minecraft:trident") : trident;
        }
        else {
            const auto aux = actor.entity_data.getInt8(static_cast<SynchedActorData::ID>(ActorDataIDs::CUSTOM_DISPLAY));
            stack = ItemStack("minecraft:arrow", 1, aux);
        }
        if (!isCreative() && endstone::core::EndstonePlayerInventory(*this).canHold(stack) <= 0) {
            return ENDSTONE_HOOK_CALL_ORIGINAL(&Player::take, this, actor, unknown, favored_slot);
        }
        const auto player = getEndstoneActor<endstone::core::EndstonePlayer>();
        auto e = EndstoneEventFactory::call<endstone::PlayerPickupArrowEvent>(player, actor.getEndstoneActor());
        if (e->isCancelled()) {
            return false;
        }
    }
    return ENDSTONE_HOOK_CALL_ORIGINAL(&Player::take, this, actor, unknown, favored_slot);
}

BedSleepingResult Player::getBedResult(const BlockPos &bed_pos)
{
    if (!isSleeping() && isAlive() && canSleep()) {
        const auto pos = getPosition();
        if (std::fabs(pos.x - static_cast<float>(bed_pos.x)) > 3.0F ||
            std::fabs(pos.y - static_cast<float>(bed_pos.y)) > 4.0F ||
            std::fabs(pos.z - static_cast<float>(bed_pos.z)) > 3.0F) {
            return BedSleepingResult::TOO_FAR_AWAY;
        }

        if (!getDimension().isNaturalDimension()) {
            return BedSleepingResult::NOT_POSSIBLE_HERE;
        }

        auto wakeup = BedBlock::findWakeupPosition(getDimensionBlockSource(), bed_pos, std::nullopt);
        if (!wakeup) {
            return BedSleepingResult::BED_OBSTRUCTED;
        }

        // setBedRespawnPosition(bed_pos);

        if (getDimension().isBrightOutside()) {
            return BedSleepingResult::NOT_POSSIBLE_NOW;
        }

        if (!isCreative() && getLevel().getDifficulty() != Difficulty::Peaceful) {
            const AABB bb(static_cast<float>(bed_pos.x) - 8.0F, static_cast<float>(bed_pos.y) - 5.0F,
                          static_cast<float>(bed_pos.z) - 8.0F, static_cast<float>(bed_pos.x) + 8.0F,
                          static_cast<float>(bed_pos.y) + 5.0F, static_cast<float>(bed_pos.z) + 8.0F);
            auto monsters = getDimensionBlockSource().fetchEntities(ActorType::Monster, bb, nullptr, nullptr);
            if (!monsters.empty()) {
                return BedSleepingResult::NOT_SAFE;
            }
        }

        return BedSleepingResult::OK;
    }

    return BedSleepingResult::OTHER_PROBLEM;
}

BedSleepingResult Player::startSleepInBed(BlockPos const &bed_block_pos, bool set_respawn, float sleep_offset)
{
    auto bed_result = getBedResult(bed_block_pos);
    if (bed_result == BedSleepingResult::OK) {
        const auto player = getEndstoneActor<endstone::core::EndstonePlayer>();
        const auto block = endstone::core::EndstoneBlock::at(getDimensionBlockSource(), bed_block_pos);

        auto e = EndstoneEventFactory::call<endstone::PlayerBedEnterEvent>(player, block);
        if (e->isCancelled()) {
            return BedSleepingResult::OTHER_PROBLEM;
        }
    }

    return ENDSTONE_HOOK_CALL_ORIGINAL(&Player::startSleepInBed, this, bed_block_pos, set_respawn, sleep_offset);
}

void Player::stopSleepInBed(bool forceful_wake_up, bool update_level_list)
{
    if (isSleeping()) {
        const auto player = getEndstoneActor<endstone::core::EndstonePlayer>();
        const auto bed_position_id = static_cast<SynchedActorData::ID>(ActorDataIDs::BED_POSITION);
        BlockPos bed_position;
        if (entity_data.hasData(bed_position_id)) {
            bed_position = entity_data.getPosition(bed_position_id);
        }
        else {
            const auto location = player->getLocation();
            bed_position = BlockPos(location.getX(), location.getY(), location.getZ());
        }
        const auto block = endstone::core::EndstoneBlock::at(getDimensionBlockSource(), bed_position);

        EndstoneEventFactory::call<endstone::PlayerBedLeaveEvent>(player, block);
    }

    ENDSTONE_HOOK_CALL_ORIGINAL(&Player::stopSleepInBed, this, forceful_wake_up, update_level_list);
}

bool Player::setSpawnBlockRespawnPosition(const BlockPos &spawn_block_position, DimensionType dimension)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    if (!isPlayerInitialized() ||
        !server.getEndstonePluginManager().isEventRegistered<endstone::PlayerSetSpawnEvent>()) {
        return ENDSTONE_HOOK_CALL_ORIGINAL(&Player::setSpawnBlockRespawnPosition, this, spawn_block_position,
                                           dimension);
    }

    auto cause = endstone::PlayerSetSpawnEvent::Cause::Unknown;
    const auto &block = getDimensionBlockSource().getBlock(spawn_block_position);
    if (block.getName() == VanillaBlockTypeIds::Bed) {
        cause = endstone::PlayerSetSpawnEvent::Cause::Bed;
    }
    else if (block.getName() == VanillaBlockTypeIds::RespawnAnchor) {
        cause = endstone::PlayerSetSpawnEvent::Cause::RespawnAnchor;
    }

    const SpawnPoint requested{spawn_block_position, dimension};
    std::optional<SpawnPoint> spawn = requested;
    auto forced = false;
    if (!callSetSpawnEvent(getEndstoneActor<EndstonePlayer>(), spawn, forced, cause)) {
        return false;
    }
    if (spawn == requested && !forced) {
        return ENDSTONE_HOOK_CALL_ORIGINAL(&Player::setSpawnBlockRespawnPosition, this, spawn_block_position,
                                           dimension);
    }
    return setSpawnPoint(*this, player_respawn_point_.player_position, spawn, forced);
}

void Player::setRespawnPosition(const BlockPos &respawn_position, DimensionType dimension)
{
    const auto player = getEndstoneActor<EndstonePlayer>();
    auto &state = getEntity().getComponent<EndstoneServerPlayerComponent>();
    const auto plugin_forced = std::exchange(state.plugin_spawn_forced, std::nullopt);

    std::optional<SpawnPoint> spawn;
    if (respawn_position != BlockPos::MIN && dimension != VanillaDimensions::Undefined) {
        spawn = SpawnPoint{respawn_position, dimension};
    }
    auto forced = spawn.has_value() && plugin_forced.value_or(true);

    const auto &server = endstone::core::EndstoneServer::getInstance();
    if (isPlayerInitialized() && server.getEndstonePluginManager().isEventRegistered<endstone::PlayerSetSpawnEvent>()) {
        auto cause = endstone::PlayerSetSpawnEvent::Cause::Unknown;
        if (plugin_forced) {
            cause = endstone::PlayerSetSpawnEvent::Cause::Plugin;
        }
        else if (endstone::runtime::isExecutingSpawnPointCommand()) {
            cause = endstone::PlayerSetSpawnEvent::Cause::Command;
        }
        if (!callSetSpawnEvent(player, spawn, forced, cause)) {
            return;
        }
    }

    setSpawnPoint(*this, player_respawn_point_.player_position, spawn, forced);
}
