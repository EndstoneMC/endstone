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

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <unordered_set>
#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/forward.h"
#include "bedrock/platform/brstd/span.h"
#include "bedrock/platform/threading/mutex_details.h"
#include "bedrock/platform/threading/spin_lock.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/chunk/chunk_state.h"
#include "bedrock/world/level/chunk/level_chunk_block_actor_storage.h"
#include "bedrock/world/level/chunk/neighbor_changed_queue.h"
#include "bedrock/world/level/chunk/sub_chunk.h"
#include "bedrock/world/level/chunk_pos.h"
#include "bedrock/world/level/notifications/level_chunk_environment_attribute_notifications.h"
#include "bedrock/world/level/tick.h"

class BlockSource;
class ILevel;
class Dimension;
class ChunkSource;
class BlockNamedTickEventManager;

enum class SubChunkInitMode : int {
    All = 0,
    AllButLast = 1,
    None = 2,
    ClientRequestSystemBlock = 3,
    ReplaceWithAllAir = 4,
};

namespace LevelChunkTicking {
enum class Entity : uint32_t;
}  // namespace LevelChunkTicking

class LevelChunk {
public:
    LevelChunk(Dimension &, const ChunkPos &, bool, SubChunkInitMode, bool, LevelChunkBlockActorStorage::TrackingMode);

    [[nodiscard]] ChunkState getState() const;
    [[nodiscard]] const Tick &getLastTick() const;
    [[nodiscard]] const BlockPos &getMin() const;
    [[nodiscard]] const BlockPos &getMax() const;
    [[nodiscard]] const ChunkPos &getPosition() const;
    [[nodiscard]] ChunkSource *getGenerator() const;
    [[nodiscard]] Dimension &getDimension() const;
    [[nodiscard]] ILevel &getLevel() const;
    [[nodiscard]] brstd::span<const SubChunk> getAllSubChunks() const;

    // Endstone begins
    struct RandomTickSample {
        const SubChunk *sub_chunk;
        std::uint16_t index;
    };
    static std::uint32_t nextRandomTickValue(std::uint32_t value);
    static ChunkBlockPos getRandomTickPos(std::uint32_t value, std::int16_t height);
    std::uint32_t predictRandomTickSamples(std::uint32_t value, int speed, const Block &air,
                                           std::span<RandomTickSample> out) const;
    // Endstone ends

private:
    ENDSTONE_HOOK void tickImpl(BlockSource &tick_region, const Tick &tick, std::function<void()> spawner_callback);

    Bedrock::Threading::Mutex block_entity_access_lock_;
    ILevel &level_;
    Dimension &dimension_;
    BlockPos min_;
    BlockPos max_;
    ChunkPos position_;
    bool lighting_fixup_done_;
    std::atomic<bool> lighting_task_active_;
    bool read_only_;
    ChunkSource *generator_;
    LevelChunkTicking::Entity tmp_ticking_entity_;
    std::optional<LevelChunkFormat> loaded_format_;
    bool had_serialized_entities_;
    std::string serialized_entities_buffer_;
    std::string failed_serialized_entities_buffer_;
    std::vector<ActorLink> unresolved_actor_links_;
    std::atomic<ChunkState> load_state_;
    std::atomic<bool> is_current_load_state_indeterminate_;
    ChunkTerrainDataState terrain_data_state_;
    ChunkDebugDisplaySavedState debug_display_saved_state_;
    ChunkCachedDataState cached_data_state_;
    SpinLock cached_data_state_spin_lock_;
    SpinLock client_request_heightmap_adjust_spin_lock_;
    Tick last_tick_;
    std::unique_ptr<BlockTickingQueue> tick_queue_;
    std::unique_ptr<BlockTickingQueue> random_tick_queue_;
    std::unique_ptr<BlockNamedTickEventManager> block_named_tick_event_manager_;
    EnvironmentAttributeBlockNotifications::LevelChunkEnvironmentAttributeNotifications
        environment_attribute_notifications_;
    NeighborChangedQueue neighbor_changed_queue_;
    std::vector<SubChunk> sub_chunks_;
    // ...
};
