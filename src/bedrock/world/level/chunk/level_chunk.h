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

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/forward.h"
#include "bedrock/platform/brstd/ext/small_vector.h"
#include "bedrock/platform/brstd/span.h"
#include "bedrock/platform/threading/mutex_details.h"
#include "bedrock/platform/threading/spin_lock.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/chunk/chunk_state.h"
#include "bedrock/world/level/chunk/dirty_ticks_counter.h"
#include "bedrock/world/level/chunk/level_chunk_biomes.h"
#include "bedrock/world/level/chunk/level_chunk_block_actor_storage.h"
#include "bedrock/world/level/chunk/neighbor_changed_queue.h"
#include "bedrock/world/level/chunk/sub_chunk.h"
#include "bedrock/world/level/chunk_local_height.h"
#include "bedrock/world/level/chunk_pos.h"
#include "bedrock/world/level/levelgen/chunk_gen_context.h"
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

struct ColumnCachedData {
    int grass_color;
    int water_color;
};
BEDROCK_STATIC_ASSERT_SIZE(ColumnCachedData, 8, 8);

struct BiomeChunkState {
    std::uint8_t snow_level;
};
BEDROCK_STATIC_ASSERT_SIZE(BiomeChunkState, 1, 1);

namespace LevelChunkTicking {
enum class Entity : uint32_t;
}  // namespace LevelChunkTicking

class LevelChunk {
    enum class Finalization : int {
        NeedsInstaticking = 0,
        NeedsPopulation = 1,
        Done = 2,
    };

public:
    struct Telemetry {
        bool was_stored;
        bool was_generated;
        bool was_requested_inside_tick_range;
        bool was_loaded_inside_tick_range;
    };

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

private:
#ifdef __linux__
    // TODO(fixme): check the name
    ENDSTONE_HOOK void rebuildAfterLoad();
#endif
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
    LevelChunkBiomes biomes_;
    std::array<ColumnCachedData, 256> cached_data_;
    std::array<ChunkLocalHeight, 256> heightmap_;
    std::array<ChunkLocalHeight, 256> render_heightmap_;
    std::unique_ptr<std::array<short, 256>> pre_world_gen_heightmap_;
    Bedrock::small_vector<short, 16> preliminary_surface_levels_;
    ChunkLocalHeight non_air_max_height_;
    std::unordered_map<BiomeIdType, BiomeChunkState> biome_states_;
    bool has_cached_temperature_noise_;
    std::array<bool, 256> border_block_map_;
    bool is_redstone_loaded_;
    bool owned_by_ticking_thread_;
    bool use_3d_biome_maps_;
    bool level_chunk_has_3d_biome_tag_;
    int current_instatick_;
    Finalization finalized_;
    Telemetry telemetry_;
    ChunkGenContext chunk_gen_context_;
    DirtyTicksCounter full_chunk_dirty_ticks_counters_[8];
    DirtyTicksCounter chunk_actors_dirty_ticks_counter_;
    std::array<ChunkLocalHeight, 256> rain_heights_;
    std::vector<WeakEntityRef> entities_;
    // ...
};
