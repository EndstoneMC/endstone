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

#include "endstone/core/level/chunk_view_generate_callback.h"

#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

#include "bedrock/world/level/chunk_tick_range_manager.h"
#include "bedrock/world/level/level.h"

namespace endstone::core {

class EndstoneChunkViewGenerateCallback::Answers {
public:
    Answers(::ChunkSource &source, brstd::span<const Pos> positions) : source_(source)
    {
        min_ = {positions[0].x, positions[0].z};
        ChunkPos max = min_;
        for (const auto &pos : positions) {
            min_ = {std::min(min_.x, pos.x), std::min(min_.z, pos.z)};
            max = {std::max(max.x, pos.x), std::max(max.z, pos.z)};
        }
        min_ = {min_.x - 6, min_.z - 6};
        width_ = static_cast<std::size_t>(max.x + 6 - min_.x) + 1;
        const auto size = width_ * (static_cast<std::size_t>(max.z + 6 - min_.z) + 1);
        saved_.assign(size, Answer::Unknown);
        needs_blending_.assign(size, Answer::Unknown);
    }

    bool isChunkSaved(const ChunkPos &chunk_pos)
    {
        auto &answer = saved_[indexOf(chunk_pos)];
        if (answer == Answer::Unknown) {
            answer = source_.isChunkSaved(chunk_pos) ? Answer::Yes : Answer::No;
        }
        return answer == Answer::Yes;
    }

    bool chunkPosNeedsBlending(const ChunkPos &chunk_pos)
    {
        auto &answer = needs_blending_[indexOf(chunk_pos)];
        if (answer == Answer::Unknown) {
            answer = source_.chunkPosNeedsBlending(chunk_pos) ? Answer::Yes : Answer::No;
        }
        return answer == Answer::Yes;
    }

private:
    enum class Answer : std::uint8_t {
        Unknown,
        No,
        Yes,
    };

    [[nodiscard]] std::size_t indexOf(const ChunkPos &chunk_pos) const
    {
        return (static_cast<std::size_t>(chunk_pos.z - min_.z) * width_) +
               static_cast<std::size_t>(chunk_pos.x - min_.x);
    }

    ::ChunkSource &source_;
    ChunkPos min_;
    std::size_t width_;
    std::vector<Answer> saved_;
    std::vector<Answer> needs_blending_;
};

EndstoneChunkViewGenerateCallback::EndstoneChunkViewGenerateCallback(::ChunkSource &source,
                                                                     const float *server_build_ratio,
                                                                     ChunkSourceView::GenerateCallback generate)
    : source_(&source), server_build_ratio_(server_build_ratio ? server_build_ratio : &DEFAULT_SERVER_BUILD_RATIO),
      generate_(std::move(generate))
{
}

void EndstoneChunkViewGenerateCallback::operator()(brstd::span<const Pos> positions,
                                                   brstd::span<std::shared_ptr<LevelChunk>> chunks, int view_radius)
{
    const auto *level = source_->level_;
    if (positions.empty() || level == nullptr || level->isClientSide()) {
        generate_(positions, chunks, view_radius);
        return;
    }

    Answers answers(*source_, positions);
    const auto server_build_ratio = *server_build_ratio_;
    std::vector<Pos> loadable_positions;
    std::vector<std::size_t> loadable_indices;
    for (std::size_t i = 0; i < positions.size(); ++i) {
        if (shouldServerGeneratePos(answers, {positions[i].x, positions[i].z}, server_build_ratio, view_radius)) {
            loadable_positions.push_back(positions[i]);
            loadable_indices.push_back(i);
        }
        else {
            chunks[i].reset();
        }
    }

    std::vector<std::shared_ptr<LevelChunk>> loaded_chunks(loadable_positions.size());
    generate_(loadable_positions, loaded_chunks, view_radius);
    for (std::size_t i = 0; i < loadable_indices.size(); ++i) {
        chunks[loadable_indices[i]] = std::move(loaded_chunks[i]);
    }
}

bool EndstoneChunkViewGenerateCallback::shouldServerGeneratePos(Answers &answers, const ChunkPos &chunk_pos,
                                                                float server_build_ratio, int view_radius) const
{
    if (answers.isChunkSaved(chunk_pos) || answers.chunkPosNeedsBlending(chunk_pos)) {
        return true;
    }

    const auto &level = *source_->level_;
    const auto &tick_range_manager = level.getChunkTickRangeManager();
    const auto &dimension = *source_->dimension_;
    const auto num_active_users = level.getActiveUsersCount();
    if (tick_range_manager.isChunkInTickRange(chunk_pos, dimension, false, server_build_ratio, view_radius / 16,
                                              num_active_users)) {
        return true;
    }

    for (auto z = chunk_pos.z - 6; z <= chunk_pos.z + 6; ++z) {
        for (auto x = chunk_pos.x - 6; x <= chunk_pos.x + 6; ++x) {
            const auto dx = static_cast<float>(x) - static_cast<float>(chunk_pos.x);
            const auto dz = static_cast<float>(z) - static_cast<float>(chunk_pos.z);
            if (!(dx * dx + dz * dz < 67.76666F)) {
                continue;
            }
            const ChunkPos neighbor{x, z};
            if (neighbor == chunk_pos) {
                continue;
            }
            if (answers.isChunkSaved(neighbor) || answers.chunkPosNeedsBlending(neighbor)) {
                return true;
            }
        }
    }
    return false;
}

}  // namespace endstone::core
