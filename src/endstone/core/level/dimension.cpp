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

#include "endstone/core/level/dimension.h"

#include <ranges>

#include <endstone/core/actor/item.h>
#include <endstone/core/inventory/item_stack.h>

#include "bedrock/entity/components/actor_owner_component.h"
#include "bedrock/world/level/block/bedrock_block_names.h"
#include "bedrock/world/level/dimension/vanilla_dimensions.h"
#include "endstone/actor/mob.h"
#include "endstone/core/block/block.h"
#include "endstone/core/level/chunk.h"
#include "endstone/core/level/level.h"
#include "endstone/core/player.h"

namespace endstone::core {
EndstoneDimension::EndstoneDimension(WeakRef<::Dimension> dimension, EndstoneLevel &level)
    : dimension_(std::move(dimension)), level_(level)
{
}

std::string EndstoneDimension::getName() const
{
    return getHandle().getName();
}

Dimension::Type EndstoneDimension::getType() const
{
    switch (getHandle().getDimensionId().value) {
    case VanillaDimensions::Overworld.value:
        return Type::Overworld;
    case VanillaDimensions::Nether.value:
        return Type::Nether;
    case VanillaDimensions::TheEnd.value:
        return Type::TheEnd;
    default:
        return Type::Custom;
    }
}

DimensionId EndstoneDimension::getId() const
{
    return DimensionId(getHandle().getTypeId());
}

NotNull<Level> EndstoneDimension::getLevel() const
{
    return level_;
}

NotNull<Block> EndstoneDimension::getBlockAt(int x, int y, int z) const
{
    return EndstoneBlock::at(getHandle().getBlockSourceFromMainChunkSource(), BlockPos(x, y, z));
}

NotNull<Block> EndstoneDimension::getBlockAt(Location location) const
{
    return getBlockAt(location.getBlockX(), location.getBlockY(), location.getBlockZ());
}

int EndstoneDimension::getHighestBlockYAt(int x, int z) const
{
    const auto height = getHandle().getBlockSourceFromMainChunkSource().getHeight(
        [](auto &block) { return block.getName() != BedrockBlockNames::Air; }, x, z);
    return height - 1;
}

NotNull<Block> EndstoneDimension::getHighestBlockAt(int x, int z) const
{
    return getBlockAt(x, getHighestBlockYAt(x, z), z);
}

NotNull<Block> EndstoneDimension::getHighestBlockAt(Location location) const
{
    return getHighestBlockAt(location.getBlockX(), location.getBlockZ());
}

std::vector<NotNull<Chunk>> EndstoneDimension::getLoadedChunks()
{
    std::vector<NotNull<Chunk>> chunks;
    for (const auto &weak_lc : getHandle().getChunkSource().getStorage() | std::views::values) {
        if (weak_lc.expired()) {
            continue;
        }
        if (auto chunk = weak_lc.lock(); chunk && chunk->getState() >= ChunkState::Loaded) {
            chunks.emplace_back(std::make_shared<EndstoneChunk>(*chunk));
        }
    }
    return chunks;
}

NotNull<Item> EndstoneDimension::dropItem(const Location location, const ItemStack &item)
{
    auto item_stack = EndstoneItemStack::toMinecraft(item);
    auto *actor = getHandle().getLevel().getSpawner().spawnItem(
        getHandle().getBlockSourceFromMainChunkSource(), item_stack, nullptr,
        Vec3{location.getX(), location.getY(), location.getZ()}, 10);
    return actor->getEndstoneActor<EndstoneItem>();
}

Nullable<Actor> EndstoneDimension::spawnActor(Location location, Identifier<ActorType> type)
{
    auto &actor_factory = level_.getHandle().getActorFactory();
    const auto id = ActorDefinitionIdentifier(std::string(type));
    auto entity = actor_factory.createSpawnedActor(id, nullptr, {location.getX(), location.getY(), location.getZ()},
                                                   {location.getPitch(), location.getYaw()});
    const auto *actor =
        level_.getHandle().addEntity(getHandle().getBlockSourceFromMainChunkSource(), std::move(entity));
    if (!actor) {
        return nullptr;
    }
    return actor->getEndstoneActor();
}

std::vector<NotNull<Actor>> EndstoneDimension::getActors() const
{
    std::vector<NotNull<Actor>> result;
    const auto self = level_.getDimension(getHandle().getDimensionId().value);
    for (const auto &actor : level_.getActors()) {
        if (actor->getDimension() != self) {
            continue;
        }
        result.push_back(actor);
    }
    return result;
}

std::vector<NotNull<Mob>> EndstoneDimension::getMobs() const
{
    std::vector<NotNull<Mob>> result;
    for (const auto &actor : getActors()) {
        if (const auto mob = actor.as<Mob>()) {
            result.push_back(mob.value());
        }
    }
    return result;
}

std::vector<NotNull<Player>> EndstoneDimension::getPlayers() const
{
    std::vector<NotNull<Player>> result;
    getHandle().forEachPlayer([&](::Player &player) {
        result.emplace_back(player.getEndstoneActor<EndstonePlayer>());
        return true;
    });
    return result;
}

::Dimension &EndstoneDimension::getHandle() const
{
    if (!dimension_.isSet()) {
        throw std::runtime_error("Trying to access a dimension that is no longer valid.");
    }
    return *dimension_.unwrap();
}
}  // namespace endstone::core

endstone::NotNull<endstone::Dimension> Dimension::getEndstoneDimension() const
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    return server.getEndstoneLevel()->getDimension(getDimensionId().value).value();
}
