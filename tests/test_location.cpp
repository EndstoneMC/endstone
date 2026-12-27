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

#include <format>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "endstone/level/dimension.h"
#include "endstone/level/location.h"
#include "endstone/player.h"

using endstone::Location;
using endstone::NotNull;
using testing::Return;

namespace {
class TestDimension : public endstone::Dimension {
public:
    MOCK_METHOD(std::string, getName, (), (const, override));
    MOCK_METHOD(Type, getType, (), (const, override));
    MOCK_METHOD(endstone::DimensionId, getId, (), (const, override));
    MOCK_METHOD(endstone::NotNull<endstone::Level>, getLevel, (), (const, override));
    MOCK_METHOD(endstone::NotNull<endstone::Block>, getBlockAt, (int, int, int), (const, override));
    MOCK_METHOD(endstone::NotNull<endstone::Block>, getBlockAt, (Location), (const, override));
    MOCK_METHOD(int, getHighestBlockYAt, (int, int), (const, override));
    MOCK_METHOD(endstone::NotNull<endstone::Block>, getHighestBlockAt, (int, int), (const, override));
    MOCK_METHOD(endstone::NotNull<endstone::Block>, getHighestBlockAt, (Location), (const, override));
    MOCK_METHOD(std::vector<endstone::NotNull<endstone::Chunk>>, getLoadedChunks, (), (override));
    MOCK_METHOD(endstone::NotNull<endstone::Item>, dropItem, (Location, const endstone::ItemStack &), (override));
    MOCK_METHOD(endstone::Nullable<endstone::Actor>, spawnActor, (Location, endstone::Identifier<endstone::ActorType>),
                (override));
    MOCK_METHOD(std::vector<endstone::NotNull<endstone::Actor>>, getActors, (), (const, override));
    MOCK_METHOD(std::vector<endstone::NotNull<endstone::Mob>>, getMobs, (), (const, override));
    MOCK_METHOD(std::vector<endstone::NotNull<endstone::Player>>, getPlayers, (), (const, override));
};

std::shared_ptr<TestDimension> makeDimension(const std::string &name)
{
    auto dimension = std::make_shared<TestDimension>();
    ON_CALL(*dimension, getName()).WillByDefault(Return(name));
    return dimension;
}
}  // namespace

TEST(LocationTest, UnsetDimensionIsEmpty)
{
    const Location location{nullptr, 1.0F, 2.0F, 3.0F};
    EXPECT_EQ(location.getDimension(), nullptr);
    EXPECT_FALSE(location.isDimensionLoaded());
}

TEST(LocationTest, SetDimensionIsReturnedWhileItLives)
{
    const auto dimension = makeDimension("overworld");
    const Location location{dimension, 1.0F, 2.0F, 3.0F};
    EXPECT_EQ(location.getDimension(), NotNull<endstone::Dimension>(dimension));
    EXPECT_TRUE(location.isDimensionLoaded());
}

TEST(LocationTest, GoneDimensionThrows)
{
    auto dimension = makeDimension("overworld");
    const Location location{dimension, 1.0F, 2.0F, 3.0F};
    dimension.reset();
    EXPECT_THROW(static_cast<void>(location.getDimension()), std::invalid_argument);
    EXPECT_FALSE(location.isDimensionLoaded());
    EXPECT_EQ(std::format("{}", location), "Location(dimension=null,x=1,y=2,z=3,pitch=0,yaw=0)");
}

TEST(LocationTest, LocationsWithGoneDimensionsAreEqual)
{
    auto first = makeDimension("overworld");
    auto second = makeDimension("nether");
    const Location a{first, 1.0F, 2.0F, 3.0F};
    const Location b{second, 1.0F, 2.0F, 3.0F};
    EXPECT_NE(a, b);
    first.reset();
    second.reset();
    EXPECT_EQ(a, b);
    const Location unset{nullptr, 1.0F, 2.0F, 3.0F};
    EXPECT_EQ(a, unset);
}

TEST(LocationTest, DistanceInTheSameDimensionIsMeasured)
{
    const auto dimension = makeDimension("overworld");
    const Location a{dimension, 1.0F, 2.0F, 3.0F};
    const Location b{dimension, 4.0F, 6.0F, 3.0F};
    EXPECT_FLOAT_EQ(a.distance(b), 5.0F);
}

TEST(LocationTest, DistanceThrowsWhenADimensionIsUnsetOrDiffers)
{
    const auto overworld = makeDimension("overworld");
    const auto nether = makeDimension("nether");
    const Location set{overworld, 1.0F, 2.0F, 3.0F};
    const Location unset{nullptr, 4.0F, 6.0F, 3.0F};
    EXPECT_THROW(static_cast<void>(set.distanceSquared(unset)), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(unset.distanceSquared(unset)), std::invalid_argument);
    const Location other{nether, 0.0F, 0.0F, 0.0F};
    EXPECT_THROW(static_cast<void>(set.distanceSquared(other)), std::invalid_argument);
}

TEST(LocationTest, DistanceThrowsWhenADimensionIsGone)
{
    auto gone = makeDimension("overworld");
    const auto live = makeDimension("nether");
    const Location a{gone, 1.0F, 2.0F, 3.0F};
    const Location b{live, 4.0F, 6.0F, 3.0F};
    gone.reset();
    EXPECT_THROW(static_cast<void>(a.distanceSquared(b)), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(b.distanceSquared(a)), std::invalid_argument);
}

TEST(LocationTest, AddAndSubtractRejectOnlyDifferentDimensions)
{
    const auto overworld = makeDimension("overworld");
    const auto nether = makeDimension("nether");
    Location a{overworld, 1.0F, 2.0F, 3.0F};
    a += Location{overworld, 1.0F, 1.0F, 1.0F};
    EXPECT_FLOAT_EQ(a.getX(), 2.0F);
    const Location other{nether, 1.0F, 1.0F, 1.0F};
    EXPECT_THROW(a += other, std::invalid_argument);
    EXPECT_THROW(a -= other, std::invalid_argument);
    Location unset{nullptr, 1.0F, 2.0F, 3.0F};
    unset += Location{nullptr, 1.0F, 1.0F, 1.0F};
    EXPECT_FLOAT_EQ(unset.getY(), 3.0F);
}
