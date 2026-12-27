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

#include "endstone/core/entity/activation_range.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <optional>
#include <unordered_map>

#include "bedrock/entity/components/actor_tick_needed_component.h"
#include "bedrock/entity/components/ageable_component.h"
#include "bedrock/entity/components/mob_effects_component.h"
#include "bedrock/entity/components/mob_hurt_time_component.h"
#include "bedrock/entity/components/no_action_time_component.h"
#include "bedrock/entity/components/portal_cooldown_duration_component.h"
#include "bedrock/entity/components_json_legacy/despawn_component.h"
#include "bedrock/world/actor/actor.h"
#include "bedrock/world/actor/actor_data_ids.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/level/block_source.h"
#include "bedrock/world/level/chunk/level_chunk.h"
#include "bedrock/world/level/chunk_pos.h"
#include "bedrock/world/level/dimension/dimension.h"
#include "bedrock/world/level/level.h"
#include "endstone/core/server.h"

namespace endstone::core {
namespace {

enum class ActivationType : std::uint8_t {
    Water,
    FlyingMonster,
    Villager,
    Monster,
    Animal,
    Raider,
    Misc,
};

struct ActivationRangeComponent {
    ActivationType activation_type;
    bool default_activation_state;
    std::int64_t activated_tick = std::numeric_limits<std::int32_t>::min();
    std::int64_t checked_tick = -1;
    bool is_active = true;
};

struct ActivationWorld {
    int wakeup_inactive_remaining_animals = 0;
    int wakeup_inactive_remaining_flying = 0;
    int wakeup_inactive_remaining_monsters = 0;
    int wakeup_inactive_remaining_villagers = 0;
    std::array<AABB, 7> bounding_box;
    std::vector<ChunkPos> player_chunks;
};

std::unordered_map<DimensionType, ActivationWorld> worlds;
std::int64_t current_tick = 0;
int simulation_distance = 0;

const ActivationRangeConfig &config()
{
    return EndstoneServer::getInstance().getActivationRangeConfig();
}

bool isEnabled()
{
    const auto &c = config();
    return c.animal_activation_range > 0 || c.monster_activation_range > 0 || c.raider_activation_range > 0 ||
           c.flying_monster_activation_range > 0 || c.water_activation_range > 0 || c.villager_activation_range > 0;
}

ActivationType activationTypeFor(const ::Actor &entity)
{
    if (entity.hasType(::ActorType::WaterAnimal)) {
        return ActivationType::Water;
    }
    if (entity.isType(::ActorType::Villager) || entity.isType(::ActorType::VillagerV2)) {
        return ActivationType::Villager;
    }
    if (entity.isType(::ActorType::Ghast) || entity.isType(::ActorType::Phantom)) {
        return ActivationType::FlyingMonster;
    }
    if (entity.isType(::ActorType::Pillager) || entity.isType(::ActorType::Vindicator) ||
        entity.isType(::ActorType::EvocationIllager) || entity.isType(::ActorType::IllagerBeast) ||
        entity.isType(::ActorType::Witch)) {
        return ActivationType::Raider;
    }
    if (entity.hasType(::ActorType::Monster) || entity.isType(::ActorType::Hoglin) ||
        entity.isType(::ActorType::Piglin) || entity.isType(::ActorType::PiglinBrute)) {
        return ActivationType::Monster;
    }
    if (entity.hasType(::ActorType::PathfinderMob) || entity.hasType(::ActorType::Ambient) ||
        entity.isType(::ActorType::Bee) || entity.isType(::ActorType::Allay)) {
        return ActivationType::Animal;
    }
    return ActivationType::Misc;
}

int checkInactiveWakeup(const ActivationRangeComponent &entity, ActivationWorld &world)
{
    const auto &c = config();
    const std::int64_t inactive_for = current_tick - entity.activated_tick;
    if (entity.activation_type == ActivationType::Villager) {
        if (inactive_for > c.wake_up_inactive_villagers_every && world.wakeup_inactive_remaining_villagers > 0) {
            world.wakeup_inactive_remaining_villagers--;
            return c.wake_up_inactive_villagers_for;
        }
    }
    else if (entity.activation_type == ActivationType::Animal) {
        if (inactive_for > c.wake_up_inactive_animals_every && world.wakeup_inactive_remaining_animals > 0) {
            world.wakeup_inactive_remaining_animals--;
            return c.wake_up_inactive_animals_for;
        }
    }
    else if (entity.activation_type == ActivationType::FlyingMonster) {
        if (inactive_for > c.wake_up_inactive_flying_every && world.wakeup_inactive_remaining_flying > 0) {
            world.wakeup_inactive_remaining_flying--;
            return c.wake_up_inactive_flying_for;
        }
    }
    else if (entity.activation_type == ActivationType::Monster || entity.activation_type == ActivationType::Raider) {
        if (inactive_for > c.wake_up_inactive_monsters_every && world.wakeup_inactive_remaining_monsters > 0) {
            world.wakeup_inactive_remaining_monsters--;
            return c.wake_up_inactive_monsters_for;
        }
    }
    return -1;
}

bool initializeEntityActivationState(const ::Actor &entity, ActivationType type)
{
    const auto &c = config();
    return type == ActivationType::Misc || (type == ActivationType::Raider && c.raider_activation_range <= 0) ||
           (type == ActivationType::Animal && c.animal_activation_range <= 0) ||
           (type == ActivationType::Monster && c.monster_activation_range <= 0) ||
           (type == ActivationType::Villager && c.villager_activation_range <= 0) ||
           (type == ActivationType::Water && c.water_activation_range <= 0) ||
           (type == ActivationType::FlyingMonster && c.flying_monster_activation_range <= 0) ||
           entity.hasType(::ActorType::Player) || entity.hasType(::ActorType::EyeOfEnder) ||
           entity.hasType(::ActorType::Projectile) || entity.hasType(::ActorType::Dragon) ||
           entity.hasType(::ActorType::WitherBoss) || entity.hasType(::ActorType::LightningBolt) ||
           entity.hasType(::ActorType::PrimedTnt) || entity.hasType(::ActorType::FallingBlock) ||
           entity.hasType(::ActorType::Minecart) || entity.hasType(::ActorType::BoatRideable) ||
           entity.hasType(::ActorType::EnderCrystal) || entity.hasType(::ActorType::FireworksRocket);
}

ActivationRangeComponent &activationState(::Actor &entity)
{
    auto &context = entity.getEntity();
    if (auto *state = context.tryGetComponent<ActivationRangeComponent>()) {
        return *state;
    }
    const auto type = activationTypeFor(entity);
    return context.getOrAddComponent<ActivationRangeComponent>(type, initializeEntityActivationState(entity, type));
}

AABB inflate(const AABB &bb, float x, float y, float z)
{
    return {bb.min.x - x, bb.min.y - y, bb.min.z - z, bb.max.x + x, bb.max.y + y, bb.max.z + z};
}

bool intersects(const AABB &a, const AABB &b)
{
    return a.min.x < b.max.x && a.max.x > b.min.x && a.min.y < b.max.y && a.max.y > b.min.y && a.min.z < b.max.z &&
           a.max.z > b.min.z;
}

void activateEntity(::Actor &entity, const ActivationWorld &world)
{
    auto &state = activationState(entity);
    if (current_tick > state.activated_tick) {
        if (state.default_activation_state) {
            state.activated_tick = current_tick;
            return;
        }
        if (intersects(world.bounding_box[static_cast<std::size_t>(state.activation_type)], entity.getAABB())) {
            state.activated_tick = current_tick;
        }
    }
}

void activateEntities(::Dimension &dimension, ActivationWorld &world)
{
    const auto &c = config();
    world.wakeup_inactive_remaining_animals =
        std::min(world.wakeup_inactive_remaining_animals + 1, c.wake_up_inactive_animals);
    world.wakeup_inactive_remaining_villagers =
        std::min(world.wakeup_inactive_remaining_villagers + 1, c.wake_up_inactive_villagers);
    world.wakeup_inactive_remaining_monsters =
        std::min(world.wakeup_inactive_remaining_monsters + 1, c.wake_up_inactive_monsters);
    world.wakeup_inactive_remaining_flying =
        std::min(world.wakeup_inactive_remaining_flying + 1, c.wake_up_inactive_flying);

    int max_range =
        std::max({c.monster_activation_range, c.animal_activation_range, c.raider_activation_range,
                  c.flying_monster_activation_range, c.water_activation_range, c.villager_activation_range});
    max_range = std::min((simulation_distance << 4) - 8, max_range);

    auto &region = dimension.getBlockSourceFromMainChunkSource();
    const auto world_height = static_cast<float>(region.getMaxHeight() - region.getMinHeight());
    world.player_chunks.clear();
    dimension.forEachPlayer([&](::Player &player) {
        world.player_chunks.emplace_back(player.getPosition());
        if (c.ignore_spectator_activation && player.isSpectator()) {
            return true;
        }
        const auto &bb = player.getAABB();
        const auto range = [&](int r) {
            return inflate(bb, static_cast<float>(r), world_height, static_cast<float>(r));
        };
        auto &bounding_box = world.bounding_box;
        bounding_box[static_cast<std::size_t>(ActivationType::Raider)] = range(c.raider_activation_range);
        bounding_box[static_cast<std::size_t>(ActivationType::Animal)] = range(c.animal_activation_range);
        bounding_box[static_cast<std::size_t>(ActivationType::Monster)] = range(c.monster_activation_range);
        bounding_box[static_cast<std::size_t>(ActivationType::Water)] = range(c.water_activation_range);
        bounding_box[static_cast<std::size_t>(ActivationType::FlyingMonster)] =
            range(c.flying_monster_activation_range);
        bounding_box[static_cast<std::size_t>(ActivationType::Villager)] = range(c.villager_activation_range);
        for (::Actor *entity : region.fetchEntities(nullptr, range(max_range), false, false)) {
            activateEntity(*entity, world);
        }
        return true;
    });
}

bool hasActiveEffects(const ::Actor &entity)
{
    const auto *effects = entity.getEntity().tryGetComponent<MobEffectsComponent>();
    return effects && std::ranges::any_of(effects->mob_effects, [](const MobEffectInstance &effect) {
               return effect.getId() != MobEffectInstance::NO_EFFECT;
           });
}

int checkEntityImmunities(const ::Actor &entity, const ActivationRangeComponent &state, ActivationWorld &world)
{
    const int inactive_wake_up_immunity = checkInactiveWakeup(state, world);
    if (inactive_wake_up_immunity > -1) {
        return inactive_wake_up_immunity;
    }
    if (entity.isOnFire()) {
        return 2;
    }
    if (state.activation_type != ActivationType::Water && entity.isInWater()) {
        return 100;
    }
    const auto &delta = entity.getPosDelta();
    if (!entity.isOnGround() || (delta.x * delta.x) + (delta.z * delta.z) > 9.999999747378752E-6) {
        return 100;
    }
    const auto *hurt_time = entity.getEntity().tryGetComponent<MobHurtTimeComponent>();
    if (entity.isJumping() || (hurt_time && hurt_time->value > 0) || hasActiveEffects(entity)) {
        return 1;
    }
    if (entity.hasType(::ActorType::Mob) && entity.getTargetId().isValid()) {
        return 20;
    }
    if (entity.isType(::ActorType::Bee) && entity.getStatusFlag(ActorFlags::ANGRY)) {
        return 20;
    }
    if (entity.hasType(::ActorType::Animal)) {
        if (entity.getStatusFlag(ActorFlags::BABY) || entity.getStatusFlag(ActorFlags::INLOVE)) {
            return 5;
        }
        if (entity.isType(::ActorType::Sheep) && entity.getStatusFlag(ActorFlags::SHEARED)) {
            return 1;
        }
    }
    if (entity.isType(::ActorType::Creeper) && entity.getStatusFlag(ActorFlags::IGNITED)) {
        return 20;
    }
    return -1;
}

bool isLeashedToPlayer(const ::Actor &entity)
{
    if (!entity.hasType(::ActorType::Mob)) {
        return false;
    }
    const ActorUniqueID holder{
        entity.entity_data.getInt64(static_cast<SynchedActorData::ID>(ActorDataIDs::LEASH_HOLDER))};
    return holder.isValid() && entity.getLevel().getPlayer(holder) != nullptr;
}

bool isOnPortalCooldown(const ::Actor &entity)
{
    const auto *portal = entity.getEntity().tryGetComponent<PortalCooldownDurationComponent>();
    return portal && (portal->inside_portal_time_ticks > 0 || portal->current_portal_cooldown_ticks > 0);
}

bool checkIfActive(::Actor &entity, ActivationRangeComponent &state, ActivationWorld &world)
{
    if (state.default_activation_state || entity.tick_count < 20 * 10 || !entity.isAlive() ||
        isOnPortalCooldown(entity)) {
        return true;
    }
    if (isLeashedToPlayer(entity)) {
        return true;
    }

    bool is_active = state.activated_tick >= current_tick;
    if (!is_active) {
        if ((current_tick - state.activated_tick - 1) % 20 == 0) {
            const int immunity = checkEntityImmunities(entity, state, world);
            if (immunity >= 0) {
                state.activated_tick = current_tick + immunity;
            }
            is_active = true;
        }
    }
    return is_active;
}

bool isActive(::Actor &entity, ActivationWorld &world)
{
    auto &state = activationState(entity);
    if (state.checked_tick != current_tick) {
        state.checked_tick = current_tick;
        if (auto *vehicle = entity.getVehicle()) {
            state.is_active = isActive(*vehicle, world);
        }
        else {
            state.is_active = checkIfActive(entity, state, world) ||
                              (state.activation_type == ActivationType::Villager && config().tick_inactive_villagers);
        }
    }
    return state.is_active;
}

bool isInPlayerTickRange(const ChunkPos &pos, const ActivationWorld &world)
{
    return std::ranges::any_of(world.player_chunks, [&](const ChunkPos &player_chunk) {
        return std::abs(pos.x - player_chunk.x) <= simulation_distance &&
               std::abs(pos.z - player_chunk.z) <= simulation_distance;
    });
}

void inactiveTick(::Actor &entity)
{
    auto &context = entity.getEntity();
    if (!entity.isRemoved() && context.hasComponent<DespawnComponent>()) {
        DespawnComponent{}.tick(entity);
    }
    if (auto *no_action_time = context.tryGetComponent<NoActionTimeComponent>()) {
        ++no_action_time->value;
    }
    if (auto *ageable = context.tryGetComponent<AgeableComponent>()) {
        if (entity.isAlive() && !ageable->growth_paused && ageable->age < -1) {
            ++ageable->age;
        }
    }
}

}  // namespace

void ActivationRange::activateEntities(::Level &level)
{
    if (!isEnabled()) {
        return;
    }
    current_tick = static_cast<std::int64_t>(level.getCurrentServerTick().tick_id);
    simulation_distance = static_cast<int>(level.getChunkTickRange());
    level.forEachDimension([](::Dimension &dimension) {
        core::activateEntities(dimension, worlds[dimension.getDimensionId()]);
        return true;
    });
}

void ActivationRange::tickChunkEntities(const LevelChunk &chunk, const std::vector<WeakEntityRef> &entities)
{
    if (!isEnabled()) {
        return;
    }
    const auto it = worlds.find(chunk.getDimension().getDimensionId());
    if (it == worlds.end()) {
        return;
    }
    auto &world = it->second;
    std::optional<bool> in_player_tick_range;
    for (const auto &ref : entities) {
        auto *entity = ref.tryUnwrap<::Actor>();
        if (!entity || !entity->getEntity().hasComponent<ActorTickNeededComponent>() || isActive(*entity, world)) {
            continue;
        }
        if (!in_player_tick_range) {
            in_player_tick_range = isInPlayerTickRange(chunk.getPosition(), world);
        }
        if (!*in_player_tick_range) {
            return;
        }
        entity->getEntity().removeComponent<ActorTickNeededComponent>();
        inactiveTick(*entity);
    }
}

}  // namespace endstone::core
