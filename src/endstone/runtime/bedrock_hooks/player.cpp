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

#include "bedrock/world/actor/actor_data_ids.h"
#include "bedrock/world/actor/item/experience_orb.h"
#include "bedrock/world/actor/item/item_actor.h"
#include "bedrock/world/actor/projectile/thrown_trident.h"
#include "bedrock/world/level/block/bed_block.h"
#include "endstone/core/actor/item.h"
#include "endstone/core/block/block.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/inventory/item_stack.h"
#include "endstone/core/inventory/player_inventory.h"
#include "endstone/core/player.h"
#include "endstone/core/server.h"
#include "endstone/event/player/player_bed_enter_event.h"
#include "endstone/event/player/player_bed_leave_event.h"
#include "endstone/event/player/player_drop_item_event.h"
#include "endstone/event/player/player_exp_change_event.h"
#include "endstone/event/player/player_item_consume_event.h"
#include "endstone/event/player/player_pickup_arrow_event.h"
#include "endstone/event/player/player_pickup_item_event.h"
#include "endstone/event/player/player_teleport_event.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneEventFactory;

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
