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

#include "endstone/core/level/poi_update_queue.h"

#include "bedrock/world/level/dimension/dimension.h"
#include "bedrock/world/level/level.h"

namespace endstone::core {

std::mutex PoiUpdateQueue::mutex_;
std::vector<PoiUpdateQueue::Update> PoiUpdateQueue::updates_;

void PoiUpdateQueue::add(const ::Dimension &dimension, const ::BlockPos &pos, const ::Block &old_block,
                         const ::Block &new_block)
{
    const std::lock_guard lock(mutex_);
    updates_.push_back({&dimension, pos, &old_block, &new_block});
}

void PoiUpdateQueue::applyAll(::Level &level)
{
    std::vector<Update> updates;
    {
        const std::lock_guard lock(mutex_);
        updates.swap(updates_);
    }
    if (updates.empty()) {
        return;
    }
    level.forEachDimension([&updates](::Dimension &dimension) {
        for (const auto &update : updates) {
            if (update.dimension == &dimension) {
                dimension.updatePoiBlockStateChange(update.pos, *update.old_block, *update.new_block);
            }
        }
        return true;
    });
}

}  // namespace endstone::core
