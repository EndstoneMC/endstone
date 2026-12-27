

# File dimension.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**level**](dir_8e239ca1e5fd0d936d66a30330d3a329.md) **>** [**dimension.h**](dimension_8h.md)

[Go to the documentation of this file](dimension_8h.md)


```C++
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

class Dimension {
public:
    enum class Type {
        Overworld = 0,
        Nether = 1,
        TheEnd = 2,
        Custom = 999
    };

    static inline const auto Overworld = DimensionId::minecraft("overworld");

    static inline const auto Nether = DimensionId::minecraft("nether");

    static inline const auto TheEnd = DimensionId::minecraft("the_end");

    virtual ~Dimension() = default;

    [[nodiscard]] virtual std::string getName() const = 0;

    [[nodiscard]] virtual Type getType() const = 0;

    [[nodiscard]] virtual DimensionId getId() const = 0;

    [[nodiscard]] virtual NotNull<Level> getLevel() const = 0;

    [[nodiscard]] virtual NotNull<Block> getBlockAt(int x, int y, int z) const = 0;

    [[nodiscard]] virtual NotNull<Block> getBlockAt(Location location) const = 0;

    [[nodiscard]] virtual int getHighestBlockYAt(int x, int z) const = 0;

    [[nodiscard]] virtual NotNull<Block> getHighestBlockAt(int x, int z) const = 0;

    [[nodiscard]] virtual NotNull<Block> getHighestBlockAt(Location location) const = 0;

    [[nodiscard]] virtual std::vector<NotNull<Chunk>> getLoadedChunks() = 0;

    [[nodiscard]] virtual NotNull<Item> dropItem(Location location, const ItemStack &item) = 0;

    [[nodiscard]] virtual Nullable<Actor> spawnActor(Location location, Identifier<ActorType> type) = 0;

    [[nodiscard]] virtual std::vector<NotNull<Actor>> getActors() const = 0;

    [[nodiscard]] virtual std::vector<NotNull<Mob>> getMobs() const = 0;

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
```


