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

#include <gtest/gtest.h>

#include "endstone/block/block_face.h"
#include "endstone/core/block/block_face.h"

using endstone::BlockFace;
using endstone::core::EndstoneBlockFace;

TEST(BlockFaceTest, FromMinecraftNamesKnownFacings)
{
    EXPECT_EQ(EndstoneBlockFace::fromMinecraft(0), BlockFace::Down);
    EXPECT_EQ(EndstoneBlockFace::fromMinecraft(1), BlockFace::Up);
    EXPECT_EQ(EndstoneBlockFace::fromMinecraft(2), BlockFace::North);
    EXPECT_EQ(EndstoneBlockFace::fromMinecraft(3), BlockFace::South);
    EXPECT_EQ(EndstoneBlockFace::fromMinecraft(4), BlockFace::West);
    EXPECT_EQ(EndstoneBlockFace::fromMinecraft(5), BlockFace::East);
}

TEST(BlockFaceTest, FromMinecraftMapsUnknownFacingToSelf)
{
    for (int facing = 6; facing <= 255; ++facing) {
        EXPECT_EQ(EndstoneBlockFace::fromMinecraft(static_cast<FacingID>(facing)), BlockFace::Self);
    }
}
