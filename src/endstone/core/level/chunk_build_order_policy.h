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
#include <memory>
#include <mutex>
#include <span>
#include <unordered_map>
#include <vector>

#include "bedrock/core/math/vec3.h"
#include "bedrock/platform/threading/mutex_details.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/chunk_pos.h"
#include "bedrock/world/level/dimension/chunk_build_order_policy_base.h"
#include "endstone/core/level/chunk_task_scheduler.h"

namespace endstone::core {

class EndstoneChunkBuildOrderPolicy : public ::ChunkBuildOrderPolicyBase {
public:
    explicit EndstoneChunkBuildOrderPolicy(::Dimension &dimension);
    EndstoneChunkBuildOrderPolicy(const EndstoneChunkBuildOrderPolicy &) = delete;
    EndstoneChunkBuildOrderPolicy &operator=(const EndstoneChunkBuildOrderPolicy &) = delete;
    ~EndstoneChunkBuildOrderPolicy() override;

    [[nodiscard]] std::int32_t getChunkRebuildPriority(const ChunkPos &cp) const override;
    std::uint32_t registerForUpdates() override;
    void unregisterForUpdates(std::uint32_t handle) override;
    void setPlayerInfluence(std::uint32_t handle, const ChunkPos &player_position,
                            const Vec3 &player_movement_direction) override;
    void setTickingAreaInfluence(std::uint32_t handle, const ChunkPos &ticking_area_position, int size_x, int size_z,
                                 bool is_circle, bool preload) override;
    void updateInfluences() override;

    [[nodiscard]] ChunkTaskScheduler *getScheduler() const;

    static void publishInfluences();

private:
    enum class HintType : int {
        Player = 0,
        TickingAreaBox = 1,
        TickingAreaCircle = 2,
    };

    struct Influence {
        ChunkPos position;
        Vec3 parameter;
        HintType type;
        [[nodiscard]] std::int32_t getPriority(const ChunkPos &cp) const;
    };

    struct PlayerInfluence {
        explicit PlayerInfluence(const Influence &influence);

        ChunkPos position;
        bool has_look;
        float look_x;
        float look_z;
        float look_y_abs;
    };

    class InfluenceGrid {
    public:
        explicit InfluenceGrid(const std::unordered_map<std::uint32_t, Influence> &position_map);
        [[nodiscard]] std::int32_t getPriority(const ChunkPos &cp) const;

    private:
        [[nodiscard]] bool isIndexed(const ChunkPos &cp) const;
        [[nodiscard]] std::int32_t getIndexedPriority(const ChunkPos &cp, std::int32_t priority) const;

        std::vector<Influence> ticking_areas_;
        std::vector<PlayerInfluence> players_;
        std::vector<std::uint32_t> cell_starts_;
        int min_x_ = 0;
        int max_x_ = 0;
        int min_z_ = 0;
        int max_z_ = 0;
        int min_cell_x_ = 0;
        int min_cell_z_ = 0;
        int cells_x_ = 0;
        int cells_z_ = 0;
    };

    [[nodiscard]] static std::int32_t getPlayersPriority(std::span<const PlayerInfluence> players, const ChunkPos &cp);
    void publish();

    std::mutex position_map_mutex_;
    std::unordered_map<std::uint32_t, Influence> position_map_;
    std::uint32_t last_handle_ = 0;
    bool influences_updated_ = false;
    mutable SpinLock influences_lock_;
    std::unique_ptr<const InfluenceGrid> influences_;
    std::unique_ptr<ChunkTaskScheduler> scheduler_;
};

}  // namespace endstone::core
