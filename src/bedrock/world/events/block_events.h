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

#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

#include "bedrock/core/math/vec3.h"
#include "bedrock/entity/gamerefs_entity/gamerefs_entity.h"
#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/gameplayhandlers/coordinator_result.h"
#include "bedrock/world/actor/actor_definition_identifier.h"
#include "bedrock/world/events/block_source_handle.h"
#include "bedrock/world/events/event_variant.h"
#include "bedrock/world/item/item_stack.h"
#include "bedrock/world/level/block/actor/piston_block_actor.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/dimension/dimension.h"

struct ActorInsideBlockEvent {
    const WeakRef<EntityContext> actor;
    const BlockType *const block;
    const BlockPos pos;
    const std::shared_ptr<BlockSourceHandle> block_source_handle;
};
struct ActorStandOnBlockEvent {
    const WeakRef<EntityContext> actor;
    const BlockType *const block;
    const BlockPos pos;
};
struct BlockPatternEvent {
    const ActorDefinitionIdentifier entity_type;
    const Vec3 pos;
    const WeakRef<EntityContext> entity;
    const std::shared_ptr<BlockSourceHandle> block_source_handle;
};
struct BlockRandomTickEvent {
    const BlockPos block_pos;
    const std::shared_ptr<BlockSourceHandle> block_source_handle;
};
struct BlockPatternPreEvent : BlockPatternEvent {};
struct BlockPatternPostEvent : BlockPatternEvent {};
struct ChestBlockTryPairEvent {
    const std::shared_ptr<BlockSourceHandle> block_source_handle;
    const Vec3 block_pos;
    const Vec3 other_block_pos;
};
struct CraftUISetResultNameEvent {
    enum class BlockType : int {
        Anvil = 0,
    };
    const BlockType type;
    const std::string name;
};
struct PistonActionEvent {
    std::shared_ptr<BlockSourceHandle> block_source_handle;
    const BlockPos piston_block_pos;
    PistonState action_type;
    bool should_check_attached_blocks;
};
struct LeverActionEvent {
    std::shared_ptr<BlockSourceHandle> block_source_handle;
    const BlockPos lever_block_pos;
    bool is_powered;
    WeakEntityRef player_ref;
};
struct ButtonPushEvent {
    std::shared_ptr<BlockSourceHandle> block_source_handle;
    const BlockPos button_block_pos;
    WeakEntityRef source;
};
struct PressurePlatePushEvent {
    const std::shared_ptr<BlockSourceHandle> block_source_handle;
    const BlockPos pressure_plate_block_pos;
    const int previous_redstone_power;
    const int redstone_power;
    const WeakEntityRef source;
};
struct PressurePlatePopEvent {
    const std::shared_ptr<BlockSourceHandle> block_source_handle;
    const BlockPos pressure_plate_block_pos;
    const int previous_redstone_power;
    const int redstone_power;
};
struct TargetBlockHitEvent {
    const std::shared_ptr<BlockSourceHandle> block_source_handle;
    const BlockPos target_block_pos;
    const Vec3 hit_vector;
    const WeakEntityRef source;
    const int previous_redstone_power;
    const int redstone_power;
};
struct TripWireTripEvent {
    TripWireTripEvent(std::shared_ptr<BlockSourceHandle>, BlockPos, bool, std::vector<WeakEntityRef>);  // Endstone
    const std::shared_ptr<BlockSourceHandle> block_source_handle;
    const BlockPos trip_wire_block_pos;
    const bool is_powered;
    const std::vector<WeakEntityRef> sources;
};
struct ExplosionStartedEvent {
    std::unordered_set<BlockPos> blocks;  // +0
    Dimension &dimension;                 // +40
    WeakRef<EntityContext> source;        // +48
};
struct BlockTryDestroyByPlayerEvent {
    WeakRef<EntityContext> player;  // +0
    const Block &block;             // +24
    const BlockPos pos;             // +32
    ItemStack item_used;            // +48
};
struct BlockTryPlaceByPlayerEvent {
    WeakRef<EntityContext> player;      // +0
    const BlockPos pos;                 // +24
    const FacingID face;                // +36
    const Vec3 face_location;           // +40
    const Block &permutation_to_place;  // +56
};

template <typename Result>
struct BlockGameplayEvent;

template <>
struct BlockGameplayEvent<void> : ConstEventVariant<BlockPatternPostEvent> {};

template <>
struct BlockGameplayEvent<CoordinatorResult> : ConstEventVariant<ActorInsideBlockEvent,      // 0
                                                                 ActorStandOnBlockEvent,     // 1
                                                                 BlockPatternPreEvent,       // 2
                                                                 BlockRandomTickEvent,       // 3
                                                                 ChestBlockTryPairEvent,     // 4
                                                                 PistonActionEvent,          // 5
                                                                 LeverActionEvent,           // 6
                                                                 ButtonPushEvent,            // 7
                                                                 PressurePlatePushEvent,     // 8
                                                                 PressurePlatePopEvent,      // 9
                                                                 TargetBlockHitEvent,        // 10
                                                                 TripWireTripEvent,          // 11
                                                                 BlockTryPlaceByPlayerEvent  // 12
                                                                 > {};

template <>
struct BlockGameplayEvent<std::optional<std::string>> : ConstEventVariant<CraftUISetResultNameEvent> {};

template <typename Result>
struct MutableBlockGameplayEvent;

template <>
struct MutableBlockGameplayEvent<CoordinatorResult>
    : MutableEventVariant<ExplosionStartedEvent, BlockTryDestroyByPlayerEvent> {};
