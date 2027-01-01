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

#include "bedrock/world/level/level.h"

#include "bedrock/world/level/chunk/chunk_source.h"
#include "bedrock/world/level/chunk/level_chunk.h"
#include "endstone/core/entity/activation_range.h"
#include "endstone/core/level/chunk.h"
#include "endstone/core/level/chunk_build_order_policy.h"
#include "endstone/core/level/chunk_task_queue.h"
#include "endstone/core/level/poi_update_queue.h"
#include "endstone/core/scheduler/scheduler.h"
#include "endstone/core/server.h"
#include "endstone/event/chunk/chunk_load_event.h"
#include "endstone/event/chunk/chunk_unload_event.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneScheduler;
using endstone::core::EndstoneServer;
using endstone::core::PoiUpdateQueue;

void Level::tick()
{
    auto &server = EndstoneServer::getInstance();
#ifdef __linux__
    PoiUpdateQueue::getInstance().applyAll(*this);
#endif
    server.tick(getCurrentServerTick().tick_id, [&]() {
        endstone::core::ActivationRange::activateEntities(*this);
        ENDSTONE_HOOK_CALL_ORIGINAL_NAME(&Level::tick, "Level::tick", this);
    });
    endstone::core::EndstoneChunkBuildOrderPolicy::publishInfluences();
    endstone::core::ChunkTaskQueue::launchQueuedTasks();
}

// void Level::onChunkDiscarded(LevelChunk &lc)
// {
//     auto &server = EndstoneServer::getInstance();
//     auto es_chunk = endstone::core::EndstoneChunk::fromMinecraft(lc);
//     endstone::ChunkUnloadEvent e{*es_chunk};
//     server.getPluginManager().callEvent(e);
//     ENDSTONE_HOOK_CALL_ORIGINAL(&Level::onChunkDiscarded, this, lc);
// }
//
// void Level::onChunkLoaded(ChunkSource &source, LevelChunk &lc)
// {
//     auto &server = EndstoneServer::getInstance();
//     auto es_chunk = endstone::core::EndstoneChunk::fromMinecraft(lc);
//     endstone::ChunkLoadEvent e{*es_chunk};
//     server.getPluginManager().callEvent(e);
//     ENDSTONE_HOOK_CALL_ORIGINAL(&Level::onChunkLoaded, this, source, lc);
// }
