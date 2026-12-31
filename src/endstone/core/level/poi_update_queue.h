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

#include <mutex>
#include <vector>

#include "bedrock/world/level/block_pos.h"

class Block;
class Dimension;
class Level;

namespace endstone::core {

class PoiUpdateQueue {
public:
    static void add(const ::Dimension &dimension, const ::BlockPos &pos, const ::Block &old_block,
                    const ::Block &new_block);
    static void applyAll(::Level &level);

private:
    struct Update {
        const ::Dimension *dimension;
        ::BlockPos pos;
        const ::Block *old_block;
        const ::Block *new_block;
    };

    static std::mutex mutex_;
    static std::vector<Update> updates_;
};

}  // namespace endstone::core
