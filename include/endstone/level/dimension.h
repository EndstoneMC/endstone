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

#include <format>
#include <memory>
#include <string>
#include <vector>

#include "endstone/actor/actor.h"
#include "endstone/actor/item.h"
#include "endstone/block/block.h"
#include "endstone/identifier.h"
#include "endstone/inventory/item_stack.h"
#include "endstone/level/chunk.h"
#include "endstone/util/pointers.h"
#include "endstone/util/result.h"

namespace endstone {

class ActorType;
class Mob;
class Player;

using DimensionId = Identifier<class Dimension>;

/**
 * @brief Represents a dimension within a Level.
 */
class Dimension {
public:
    /**
     * @brief Represents various dimension types.
     *
     * @deprecated Use getId() instead. Will be removed in 0.13.0.
     */
    enum class Type {
        Overworld = 0,
        Nether = 1,
        TheEnd = 2,
        Custom = 999
    };

    /**
     * @brief The overworld dimension.
     */
    static inline const auto Overworld = DimensionId::minecraft("overworld");

    /**
     * @brief The nether dimension.
     */
    static inline const auto Nether = DimensionId::minecraft("nether");

    /**
     * @brief The end dimension.
     */
    static inline const auto TheEnd = DimensionId::minecraft("the_end");

    virtual ~Dimension() = default;

    /**
     * @brief Gets the name of this dimension
     *
     * @return Name of this dimension
     */
    [[nodiscard]] virtual std::string getName() const = 0;

    /**
     * @brief Gets the type of this dimension
     *
     * @deprecated Use getId() instead. Will be removed in 0.13.0.
     *
     * @return Type of this dimension
     */
    [[nodiscard]] virtual Type getType() const = 0;

    /**
     * @brief Gets the identifier of this dimension
     *
     * @return Identifier of this dimension
     */
    [[nodiscard]] virtual DimensionId getId() const = 0;

    /**
     * @brief Gets the level to which this dimension belongs
     *
     * @return Level containing this dimension.
     */
    [[nodiscard]] virtual NotNull<Level> getLevel() const = 0;

    /**
     * @brief Gets the Block at the given coordinates
     *
     * @param x X-coordinate of the block
     * @param y Y-coordinate of the block
     * @param z Z-coordinate of the block
     * @return Block at the given coordinates
     */
    [[nodiscard]] virtual NotNull<Block> getBlockAt(int x, int y, int z) const = 0;

    /**
     * @brief Gets the Block at the given Location.
     *
     * @param location Location of the block
     * @return Block at the given coordinates
     */
    [[nodiscard]] virtual NotNull<Block> getBlockAt(Location location) const = 0;

    /**
     * @brief Gets the highest non-empty (impassable) coordinate at the given coordinates.
     *
     * @param x X-coordinate of the blocks
     * @param z Z-coordinate of the blocks
     * @return Y-coordinate of the highest non-empty block
     */
    [[nodiscard]] virtual int getHighestBlockYAt(int x, int z) const = 0;

    /**
     * @brief Gets the highest non-empty (impassable) block at the given coordinates.
     *
     * @param x X-coordinate of the block
     * @param z Z-coordinate of the block
     * @return Highest non-empty block
     */
    [[nodiscard]] virtual NotNull<Block> getHighestBlockAt(int x, int z) const = 0;

    /**
     * @brief Gets the highest non-empty (impassable) block at the given Location.
     *
     * @param location Coordinates to get the highest block
     * @return Highest non-empty block
     */
    [[nodiscard]] virtual NotNull<Block> getHighestBlockAt(Location location) const = 0;

    /**
     * @brief Gets a list of all loaded Chunks
     *
     * @return All loaded chunks
     */
    [[nodiscard]] virtual std::vector<NotNull<Chunk>> getLoadedChunks() = 0;

    /**
     * @brief Drops an item at the specified Location
     *
     * @param location Location to drop the item
     * @param item ItemStack to drop
     *
     * @return Item entity created as a result of this method
     */
    [[nodiscard]] virtual NotNull<Item> dropItem(Location location, const ItemStack &item) = 0;

    /**
     * @brief Creates an actor at the given Location
     *
     * @param location The location to spawn the actor
     * @param type The actor to spawn
     * @return Resulting Actor of this method, or an empty handle if it could not be spawned
     */
    [[nodiscard]] virtual Nullable<Actor> spawnActor(Location location, Identifier<ActorType> type) = 0;

    /**
     * @brief Get a list of all actors in this dimension
     *
     * @return A List of all actors currently residing in this dimension
     */
    [[nodiscard]] virtual std::vector<NotNull<Actor>> getActors() const = 0;

    /**
     * Get a list of all mobs in this dimension.
     *
     * @return A list of all mobs currently residing in this dimension
     */
    [[nodiscard]] virtual std::vector<NotNull<Mob>> getMobs() const = 0;

    /**
     * Get a list of all players in this dimension.
     *
     * @return A list of all players currently residing in this dimension
     */
    [[nodiscard]] virtual std::vector<NotNull<Player>> getPlayers() const = 0;
};

inline NotNull<Block> Location::getBlock() const
{
    return getDimension().value()->getBlockAt(*this);
}

inline float Location::distanceSquared(const Location &other) const
{
    const auto dimension = getDimension();
    const auto other_dimension = other.getDimension();
    Preconditions::checkArgument(dimension && other_dimension, "Cannot measure distance to a null dimension.");
    Preconditions::checkArgument(dimension == other_dimension, "Cannot measure distance between {} and {}.",
                                 dimension->getName(), other_dimension->getName());
    return ((x_ - other.x_) * (x_ - other.x_)) + ((y_ - other.y_) * (y_ - other.y_)) +
           ((z_ - other.z_) * (z_ - other.z_));
}

inline Location &Location::operator+=(const Location &other)
{
    Preconditions::checkArgument(getDimension() == other.getDimension(),
                                 "Cannot add Locations of differing dimensions.");
    x_ += other.x_;
    y_ += other.y_;
    z_ += other.z_;
    return *this;
}

inline Location &Location::operator-=(const Location &other)
{
    Preconditions::checkArgument(getDimension() == other.getDimension(),
                                 "Cannot subtract Locations of differing dimensions.");
    x_ -= other.x_;
    y_ -= other.y_;
    z_ -= other.z_;
    return *this;
}
}  // namespace endstone

template <>
struct std::formatter<endstone::Dimension> : std::formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const endstone::Dimension &self, FormatContext &ctx) const
    {
        return std::format_to(ctx.out(), "Dimension(name={})", self.getName());
    }
};
