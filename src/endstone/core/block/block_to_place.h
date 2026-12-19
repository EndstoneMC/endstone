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

#include "endstone/block/block.h"
#include "endstone/core/block/block_state.h"

namespace endstone::core {

class EndstoneBlockToPlace : public Block {
public:
    explicit EndstoneBlockToPlace(const NotNull<EndstoneBlockState> &state);

    [[nodiscard]] const BlockType &getType() const override;
    void setType(BlockTypeId type) override;
    void setType(BlockTypeId type, bool apply_physics) override;
    [[nodiscard]] NotNull<BlockData> getData() const override;
    void setData(const NotNull<BlockData> &data) override;
    void setData(const NotNull<BlockData> &data, bool apply_physics) override;
    NotNull<Block> getRelative(int offset_x, int offset_y, int offset_z) override;
    NotNull<Block> getRelative(BlockFace face) override;
    NotNull<Block> getRelative(BlockFace face, int distance) override;
    [[nodiscard]] NotNull<Dimension> getDimension() const override;
    [[nodiscard]] int getX() const override;
    [[nodiscard]] int getY() const override;
    [[nodiscard]] int getZ() const override;
    [[nodiscard]] Location getLocation() const override;
    [[nodiscard]] NotNull<BlockState> captureState() const override;
    [[nodiscard]] std::unique_ptr<Block> clone() const override;

private:
    NotNull<EndstoneBlockState> state_;
};

}  // namespace endstone::core
