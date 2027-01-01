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

#include "bedrock/world/level/poi/poi_manager.h"

#include <cstdint>
#include <utility>

#include <entt/locator/locator.hpp>
#include <gsl/util>

#include "bedrock/world/level/chunk/level_chunk.h"
#include "bedrock/world/level/chunk/sub_chunk.h"
#include "bedrock/world/level/dimension/dimension.h"
#include "endstone/core/level/level.h"
#include "endstone/core/level/poi_update_queue.h"
#include "endstone/core/logger_factory.h"
#include "endstone/core/server.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneServer;
using endstone::core::PoiUpdateQueue;

namespace {
struct Capture {
    PoiManager *manager;
    PoiUpdateQueue::Replacement column{};
    bool cleared = false;
    bool failed = false;
};

thread_local Capture *capture = nullptr;
}  // namespace

void LevelChunk::rebuildAfterLoad()
{
    auto &dimension = getDimension();
    auto &queue = PoiUpdateQueue::getInstance();
    const bool immediate = PoiUpdateQueue::isServerThread() && queue.applyAll(dimension.getLevel());
    const auto &pos = getPosition();
    Capture pending{immediate ? nullptr : dimension.getPoiManager()};
    pending.column.origin = {pos.x << 4, 0, pos.z << 4};
    auto *previous = std::exchange(capture, &pending);
    const auto restore = gsl::finally([previous] { capture = previous; });
    ENDSTONE_HOOK_CALL_ORIGINAL(&LevelChunk::rebuildAfterLoad, this);
    if (pending.failed) {
        endstone::core::LoggerFactory::getLogger("Endstone").error("Could not record a POI column.");
    }
    else if (pending.cleared) {
        queue.submit({dimension.weak_from_this(), std::move(pending.column)});
    }
}

PoiSection *PoiStorage::find(BlockPos pos)
{
    if (capture && capture->manager && &capture->manager->getStorage() == this && !capture->cleared &&
        capture->column.origin == pos) {
        capture->cleared = true;
        return nullptr;
    }
    // Claims and releases also look up the section before changing it.
    if (!capture && PoiUpdateQueue::isServerThread() && !PoiUpdateQueue::getInstance().isApplying() &&
        entt::locator<EndstoneServer>::has_value()) {
        if (auto *level = EndstoneServer::getInstance().getEndstoneLevel()) {
            PoiUpdateQueue::getInstance().applyAll(level->getHandle());
        }
    }
    return ENDSTONE_HOOK_CALL_ORIGINAL(&PoiStorage::find, this, pos);
}

PoiSection *PoiStorage::getOrCreate(BlockPos pos)
{
    if (capture && capture->cleared && &capture->manager->getStorage() == this && capture->column.origin.x == pos.x &&
        capture->column.origin.z == pos.z) {
        // The palette check passes this result straight to the scan.
        return nullptr;
    }
    return ENDSTONE_HOOK_CALL_ORIGINAL(&PoiStorage::getOrCreate, this, pos);
}

extern "C" void endstone_poi_scan(PoiSection *section, BlockPos pos, const SubChunk &sub_chunk)
{
    if (section) {
        ENDSTONE_HOOK_CALL_ORIGINAL_NAME(&endstone_poi_scan, "endstone_poi_scan", section, pos, sub_chunk);
        return;
    }
    if (!capture || !capture->cleared || capture->failed) {
        return;
    }
    const auto &registry = capture->manager->getBlockRegistry();
    try {
        capture->column.scan(pos, [&](std::uint16_t index) { return registry.getType(sub_chunk.getBlock(index)); });
    }
    catch (...) {
        capture->failed = true;
    }
}
