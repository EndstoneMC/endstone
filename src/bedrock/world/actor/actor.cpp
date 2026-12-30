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

#include "bedrock/world/actor/actor.h"

#include <cmath>
#include <limits>
#include <utility>

#include "bedrock/entity/components/actor_definition_identifier_component.h"
#include "bedrock/entity/components/actor_equipment_component.h"
#include "bedrock/entity/components/actor_game_type_component.h"
#include "bedrock/entity/components/actor_owner_component.h"
#include "bedrock/entity/components/actor_type_flag_component.h"
#include "bedrock/entity/components/actor_unique_id_component.h"
#include "bedrock/entity/components/dimension_transition_component.h"
#include "bedrock/entity/components/dimension_type_component.h"
#include "bedrock/entity/components/fall_distance_component.h"
#include "bedrock/entity/components/is_dead_flag_component.h"
#include "bedrock/entity/components/mob_effects_component.h"
#include "bedrock/entity/components/passenger_component.h"
#include "bedrock/entity/components/player_component.h"
#include "bedrock/entity/components/portal_cooldown_duration_component.h"
#include "bedrock/entity/components/runtime_id_component.h"
#include "bedrock/entity/components/should_be_simulated_component.h"
#include "bedrock/entity/components/should_update_bounding_box_request_component.h"
#include "bedrock/entity/components/tags_component.h"
#include "bedrock/entity/systems/tag_system.h"
#include "bedrock/entity/utilities/rotation_utility.h"
#include "bedrock/entity/utilities/synched_actor_data_access.h"
#include "bedrock/symbol.h"
#include "bedrock/world/actor/actor_collision.h"
#include "bedrock/world/actor/actor_environment.h"
#include "bedrock/world/actor/armor_slot.h"
#include "bedrock/world/actor/mob_jump.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/actor/provider/actor_offset.h"
#include "bedrock/world/actor/provider/actor_riding.h"
#include "bedrock/world/level/block/states/vanilla_block_states.h"
#include "bedrock/world/level/dimension/vanilla_dimensions.h"
#include "bedrock/world/level/level.h"

namespace {
int clampAttributeToInt(float value)
{
    if (value <= 0.0f) {
        return 0;
    }
    if (value >= 2147483648.0f) {
        return std::numeric_limits<int>::max();
    }
    if (std::isnan(value)) {
        return std::numeric_limits<int>::min() + 1;
    }
    return static_cast<int>(std::ceil(value));
}
}  // namespace

Actor::~Actor() = default;

bool Actor::getStatusFlag(ActorFlags flag) const
{
    return SynchedActorDataAccess::getActorFlag(entity_context_, flag);
}

void Actor::setStatusFlag(ActorFlags flag, bool value)
{
    SynchedActorDataAccess::setActorFlag(entity_context_, flag, value);
}

bool Actor::isType(ActorType type) const
{
    return type == getEntityTypeId();
}

bool Actor::hasType(ActorType types) const
{
    if (std::to_underlying(types & ActorType::TypeMask)) {
        return types == getEntityTypeId();
    }
    return (types & getEntityTypeId()) == types;
}

ActorType Actor::getEntityTypeId() const
{
    return getPersistentComponent<ActorTypeComponent>()->type;
}

const ActorDefinitionIdentifier &Actor::getActorIdentifier() const
{
    static ActorDefinitionIdentifier empty;
    if (auto *component = tryGetComponent<ActorDefinitionIdentifierComponent>(); component) {
        return component->identifier;
    }
    return empty;
}

const BuiltInActorComponents &Actor::getBuiltInActorComponents() const
{
    return built_in_components_;
}

bool Actor::isSneaking() const
{
    return getStatusFlag(ActorFlags::SNEAKING);
}

bool Actor::isPlayer() const
{
    return hasComponent<PlayerComponent>();
}

bool Actor::isRemoved() const
{
    return removed_;
}

bool Actor::isOnGround() const
{
    return ActorCollision::isOnGround(entity_context_);
}

bool Actor::wasOnGround() const
{
    return ActorCollision::wasOnGround(entity_context_);
}

bool Actor::isInWater() const
{
    return ActorEnvironment::getIsInWater(entity_context_);
}

bool Actor::isInLava() const
{
    return ActorEnvironment::getIsInLava(entity_context_);
}
bool Actor::isClientSide() const
{
    if (!level_) {
        return true;
    }
    return level_->isClientSide();
}

BlockSource &Actor::getDimensionBlockSource() const
{
    return dimension_.unwrap()->getBlockSourceFromMainChunkSource();
}

Dimension &Actor::getDimension() const
{
    return *dimension_.unwrap();
}

DimensionType Actor::getDimensionId() const
{
    return getPersistentComponent<DimensionTypeComponent>()->type;
}

Level &Actor::getLevel()
{
    return *static_cast<Level *>(level_);
}

const Level &Actor::getLevel() const
{
    return *static_cast<Level *>(level_);
}

void Actor::setAABB(const AABB &bb)
{
    built_in_components_.aabb_shape_component->aabb = bb;
}

Vec3 const &Actor::getPosition() const
{
    return built_in_components_.state_vector_component->pos;
}

Vec3 const &Actor::getPosPrev() const
{
    return built_in_components_.state_vector_component->pos_prev;
}

// void Actor::setPos(const Vec3 &position)
// {
//     ActorSetPosSystem::setPosition(getEntity(), position, level_ == nullptr || level_->isClientSide());
// }

void Actor::applyImpulse(Vec3 const &impulse)
{
    built_in_components_.state_vector_component->pos_delta += impulse;
}

Vec3 const &Actor::getPosDelta() const
{
    return built_in_components_.state_vector_component->pos_delta;
}

void Actor::setPosDelta(const Vec3 &pos_delta)
{
    built_in_components_.state_vector_component->pos_delta = pos_delta;
}

Vec2 const &Actor::getRotation() const
{
    return built_in_components_.actor_rotation_component->rot;
}

const Vec2 &Actor::getRotationPrev() const
{
    return built_in_components_.actor_rotation_component->rot_prev;
}

void Actor::setRotationWrapped(const Vec2 &rot)
{
    RotationUtility::setRot(rot, built_in_components_.actor_rotation_component->rot,
                            built_in_components_.actor_rotation_component->rot_prev);
}

AABB const &Actor::getAABB() const
{
    return built_in_components_.aabb_shape_component->aabb;
}

const Vec2 &Actor::getAABBDim() const
{
    return built_in_components_.aabb_shape_component->bb_dim;
}

ActorRuntimeID Actor::getRuntimeID() const
{
    return tryGetComponent<RuntimeIDComponent>()->runtime_id;
}

const ActorUniqueID &Actor::getOrCreateUniqueID() const
{
    auto component = getPersistentComponent<ActorUniqueIDComponent const>();
    if (component->actor_unique_id.raw_id != -1) {
        return component->actor_unique_id;
    }
    auto unique_id = level_->getNewUniqueID();
    return entity_context_.getOrAddComponent<ActorUniqueIDComponent>(unique_id).actor_unique_id;
}

Actor *Actor::getVehicle() const
{
    const auto *component = tryGetComponent<PassengerComponent>();
    if (component && !component->vehicle.entity.isNull()) {
        return level_->fetchEntity(component->vehicle.actor_id, false);
    }
    return nullptr;
}

ActorUniqueID Actor::getTargetId() const
{
    return target_id_;
}

bool Actor::isRiding() const
{
    return getVehicle() != nullptr;
}

// void Actor::stopRiding(bool exit_from_passenger, bool actor_is_being_destroyed, bool switching_vehicles,
//                        bool is_being_teleported)
// {
//     BEDROCK_CALL(&Actor::stopRiding, this, exit_from_passenger, actor_is_being_destroyed, switching_vehicles,
//                  is_being_teleported);
// }

// bool Actor::hasPassenger() const
// {
//     return !ActorRiding::getPassengers(getEntity()).empty();
// }

bool Actor::hasCategory(ActorCategory categories) const
{
    return (categories & categories_) == categories;
}

float Actor::getLastHurtDamage() const
{
    return last_hurt_;
}

Actor *Actor::tryGetFromEntity(EntityContext &entity, bool include_removed)
{
    return const_cast<Actor *>(tryGetFromEntity(std::as_const(entity), include_removed));
}

const Actor *Actor::tryGetFromEntity(EntityContext const &entity, bool include_removed)
{
    auto *component = entity.tryGetComponent<ActorOwnerComponent>();
    if (!component) {
        return nullptr;
    }

    auto &actor = component->getActor();
    if (!actor.isRemoved() || include_removed) {
        return &actor;
    }
    return nullptr;
}

Actor *Actor::tryGetFromEntity(StackRefResult<EntityContext> entity, bool include_removed)
{
    if (!entity) {
        return nullptr;
    }
    return tryGetFromEntity(*entity, include_removed);
}

void Actor::setLastHurtDamage(float damage)
{
    last_hurt_ = damage;
}

void Actor::_setDimensionTransitionComponent(DimensionType from_id, DimensionType to_id, int portal_cooldown)
{
    auto axis = PortalAxis::Unknown;
    if ((from_id == VanillaDimensions::Nether || to_id == VanillaDimensions::Nether) &&
        to_id != VanillaDimensions::TheEnd) {
        const auto component = getPersistentComponent<PortalCooldownDurationComponent>();
        component->current_portal_cooldown_ticks = portal_cooldown;
        if (component->portal_block_pos != BlockPos::MAX) {
            const auto &portal = getDimensionBlockSource().getBlock(component->portal_block_pos);
            axis = portal.getState<PortalAxis>(VanillaStateIds::PortalAxis);
            component->portal_block_pos = BlockPos::MAX;
        }
    }
    auto &component = entity_context_.getOrAddComponent<DimensionTransitionComponent>();
    component.portal_entrance_position = getPosition();
    component.portal_entrance_dimension = from_id;
    component.portal_entrance_axis = axis;
    component.exisiting_target_position.reset();
}

// void Actor::_setHeightOffset(float offset)
// {
//     ActorOffset::setHeightOffset(getEntity(), offset);
//     auto pos = getPosition();
//     setAABB(ActorSetPosSystem::refreshAABB(offset, pos, getAABBDim()));
//     _moveHitboxTo(pos);
// }

// void Actor::_moveHitboxTo(const Vec3 &position)
// {
//     if (auto *component = tryGetComponent<HitboxComponent>(); component != nullptr) {
//         ActorSetPosSystem::moveHitboxTo(position, component->hitboxes);
//     }
// }

bool Actor::isJumping() const
{
    return MobJump::isJumping(entity_context_);
}

const std::vector<std::string> Actor::getTags() const
{
    auto *component = tryGetComponent<TagsComponent<IDType<LevelTagSetIDType>>>();
    if (!component) {
        return {};
    }
    return const_cast<Level &>(getLevel()).getTagRegistry().getTagsInSet(component->tag_set_id);
}

bool Actor::addTag(const std::string &tag)
{
    if (!level_) {
        return false;
    }
    auto &component = entity_context_.getOrAddComponent<TagsComponent<IDType<LevelTagSetIDType>>>();
    auto &tag_registry = getLevel().getTagRegistry();
    if (TagSystem::hasTag(component, tag, tag_registry)) {
        return false;
    }
    getLevel().incrementTagCache(tag, tag_registry);
    component.tag_set_id = tag_registry.addTagToSet(tag, component.tag_set_id);
    return true;
}

bool Actor::removeTag(const std::string &tag)
{
    if (!level_) {
        return false;
    }
    auto &component = entity_context_.getOrAddComponent<TagsComponent<IDType<LevelTagSetIDType>>>();
    auto &tag_registry = getLevel().getTagRegistry();
    if (!TagSystem::hasTag(component, tag, tag_registry)) {
        return false;
    }
    getLevel().decrementTagCache(tag, tag_registry);
    TagSystem::removeTag(component, tag, tag_registry);
    return true;
}

int Actor::getHealth() const
{
    if (const auto *component = entity_context_.tryGetComponent<AttributesComponent>(); component) {
        const auto *instance = component->attributes.getInstance("minecraft:health");
        if (!instance) {
            // Endstone: throws on a missing minecraft:health, an invariant worth surfacing
            throw std::runtime_error("Attribute not found by name: minecraft:health");
        }
        return clampAttributeToInt(instance->getCurrentValue());
    }
    return 0;
}

int Actor::getMaxHealth() const
{
    if (const auto *component = entity_context_.tryGetComponent<AttributesComponent>(); component) {
        const auto *instance = component->attributes.getInstance("minecraft:health");
        if (!instance) {
            // Endstone: throws on a missing minecraft:health, an invariant worth surfacing
            throw std::runtime_error("Attribute not found by name: minecraft:health");
        }
        return clampAttributeToInt(instance->getMaxValue());
    }
    return 0;
}

void Actor::setNameTagVisible(bool visible)
{
    setStatusFlag(ActorFlags::CAN_SHOW_NAME, visible);
}

const std::string &Actor::getNameTag() const
{
    return entity_data.getString(static_cast<SynchedActorData::ID>(ActorDataIDs::NAME));
}

void Actor::setNameTag(const std::string &name)
{
    entity_data.set(static_cast<SynchedActorData::ID>(ActorDataIDs::NAME), name);
    filtered_name_tag_.clear();
    name_tag_hash = HashedString(name).getHash();
}

const std::string &Actor::getScoreTag() const
{
    return entity_data.getString(static_cast<SynchedActorData::ID>(ActorDataIDs::SCORE));
}

void Actor::setScoreTag(const std::string &score)
{
    entity_data.set(static_cast<SynchedActorData::ID>(ActorDataIDs::SCORE), score);
}

const AttributeInstance *Actor::getAttribute(const HashedString &name) const
{
    auto component = getPersistentComponent<AttributesComponent>();
    return component->attributes.getInstance(name);
}

MutableAttributeWithContext Actor::getMutableAttribute(const HashedString &name)
{
    auto component = getPersistentComponent<AttributesComponent>();
    return component->attributes.getMutableInstanceWithContext(name);
}

void Actor::addEffect(const MobEffectInstance &effect)
{
    BEDROCK_CALL(&Actor::addEffect, this, effect);
}

void Actor::removeEffect(int effect_id)
{
    auto &effects = getPersistentComponent<MobEffectsComponent>()->mob_effects;
    if (effect_id >= static_cast<int>(effects.size()) || effects[effect_id].getId() == MobEffectInstance::NO_EFFECT) {
        return;
    }
    onEffectRemoved(effects[effect_id]);
    if (hasComponent<ShouldBeSimulatedComponent>()) {
        effects[effect_id].removeEffects(getPersistentComponent<AttributesComponent>()->attributes);
    }
    effects[effect_id] = MobEffectInstance();
}

void Actor::removeAllEffects()
{
    const auto data_id = static_cast<SynchedActorData::ID>(ActorDataIDs::VISIBLE_MOB_EFFECTS);
    entity_data.set(data_id, SynchedActorData::TypeInt64{0});
    for (std::uint32_t id = 0; id < MobEffect::NUM_EFFECTS; ++id) {
        removeEffect(static_cast<int>(id));
    }
    entity_data.set(data_id, SynchedActorData::TypeInt64{0});
}

const std::vector<MobEffectInstance> &Actor::getAllEffects() const
{
    return getPersistentComponent<MobEffectsComponent>()->mob_effects;
}

const MobEffectInstance *Actor::getEffect(std::uint32_t effect_id) const
{
    const auto &effects = getAllEffects();
    if (effect_id < effects.size() && effects[effect_id].getId() != MobEffectInstance::NO_EFFECT) {
        return &effects[effect_id];
    }
    return nullptr;
}

float Actor::getFallDistance() const
{
    auto component = getPersistentComponent<FallDistanceComponent>();
    return component->value;
}

void Actor::setFallDistance(float value)
{
    getPersistentComponent<FallDistanceComponent>()->value = value;
}

bool Actor::isDead() const
{
    return hasComponent<IsDeadFlagComponent>();
}

EntityContext &Actor::getEntity()
{
    return entity_context_;
}

const EntityContext &Actor::getEntity() const
{
    return entity_context_;
}

const WeakRef<EntityContext> Actor::getWeakEntity() const
{
    return entity_context_.getWeakRef();
}

const ItemStack &Actor::getOffhandSlot() const
{
    auto component = getPersistentComponent<ActorEquipmentComponent>();
    return component->hand->getItem(static_cast<int>(HandSlot::Offhand));
}

const ItemStack &Actor::getArmor(ArmorSlot slot) const
{
    auto component = getPersistentComponent<ActorEquipmentComponent>();
    return component->armor->getItem(std::to_underlying(slot));
}

bool Actor::isCreative() const
{
    if (const auto *component = tryGetComponent<ActorGameTypeComponent>()) {
        return component->game_type == GameType::Creative ||
               (component->game_type == GameType::Default && getLevel().getDefaultGameType() == GameType::Creative);
    }
    return false;
}

bool Actor::isSpectator() const
{
    if (const auto *component = tryGetComponent<ActorGameTypeComponent>()) {
        return component->game_type == GameType::Spectator ||
               (component->game_type == GameType::Default && getLevel().getDefaultGameType() == GameType::Spectator);
    }
    return false;
}

void Actor::queueBBUpdateFromValue(const Vec2 &value)
{
    getEntity().getOrAddComponent<ShouldUpdateBoundingBoxRequestComponent>().update =
        ShouldUpdateBoundingBoxRequestComponent::UpdateFromValue(value);
}

void Actor::queueBBUpdateFromDefinition()
{
    getEntity().getOrAddComponent<ShouldUpdateBoundingBoxRequestComponent>().update =
        ShouldUpdateBoundingBoxRequestComponent::UpdateFromDefinition();
}

bool Actor::getChainedDamageEffects() const
{
    return chained_damage_effects_;
}
