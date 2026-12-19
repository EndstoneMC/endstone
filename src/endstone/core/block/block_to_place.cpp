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

#include "endstone/core/block/block_to_place.h"

#include "endstone/core/block/block_data.h"
#include "endstone/core/block/block_face.h"

namespace endstone::core {

EndstoneBlockToPlace::EndstoneBlockToPlace(const NotNull<EndstoneBlockState> &state) : state_(state) {}

const BlockType &EndstoneBlockToPlace::getType() const
{
    return state_->getType();
}

void EndstoneBlockToPlace::setType(BlockTypeId type)
{
    state_->setType(std::move(type));
}

void EndstoneBlockToPlace::setType(BlockTypeId type, bool /*apply_physics*/)
{
    state_->setType(std::move(type));
}

NotNull<BlockData> EndstoneBlockToPlace::getData() const
{
    return state_->getData();
}

void EndstoneBlockToPlace::setData(const NotNull<BlockData> &data)
{
    state_->setData(data);
}

void EndstoneBlockToPlace::setData(const NotNull<BlockData> &data, bool /*apply_physics*/)
{
    state_->setData(data);
}

NotNull<Block> EndstoneBlockToPlace::getRelative(int offset_x, int offset_y, int offset_z)
{
    return getDimension()->getBlockAt(getX() + offset_x, getY() + offset_y, getZ() + offset_z);
}

NotNull<Block> EndstoneBlockToPlace::getRelative(BlockFace face)
{
    return getRelative(face, 1);
}

NotNull<Block> EndstoneBlockToPlace::getRelative(BlockFace face, int distance)
{
    return getRelative(EndstoneBlockFace::getOffsetX(face) * distance, EndstoneBlockFace::getOffsetY(face) * distance,
                       EndstoneBlockFace::getOffsetZ(face) * distance);
}

NotNull<Dimension> EndstoneBlockToPlace::getDimension() const
{
    return state_->getDimension();
}

int EndstoneBlockToPlace::getX() const
{
    return state_->getX();
}

int EndstoneBlockToPlace::getY() const
{
    return state_->getY();
}

int EndstoneBlockToPlace::getZ() const
{
    return state_->getZ();
}

Location EndstoneBlockToPlace::getLocation() const
{
    return state_->getLocation();
}

NotNull<BlockState> EndstoneBlockToPlace::captureState() const
{
    const ::Block &block = state_->getData().cast<EndstoneBlockData>()->getHandle();
    return std::make_shared<EndstoneBlockState>(state_->getDimension(), BlockPos(getX(), getY(), getZ()), block);
}

std::unique_ptr<Block> EndstoneBlockToPlace::clone() const
{
    const ::Block &block = state_->getData().cast<EndstoneBlockData>()->getHandle();
    const NotNull<EndstoneBlockState> cloned_state =
        std::make_shared<EndstoneBlockState>(state_->getDimension(), BlockPos(getX(), getY(), getZ()), block);
    return std::make_unique<EndstoneBlockToPlace>(cloned_state);
}

}  // namespace endstone::core
