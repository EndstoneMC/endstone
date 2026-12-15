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

#include <cstddef>
#include <memory>

#include "bedrock/chunk_source_view.h"
#include "bedrock/platform/brstd/span.h"
#include "bedrock/shared_types/versionless/world/pos.h"
#include "bedrock/world/level/chunk/chunk_source.h"
#include "bedrock/world/level/chunk_pos.h"

namespace endstone::core {

class EndstoneChunkViewGenerateCallback {
public:
    EndstoneChunkViewGenerateCallback(::ChunkSource &source, const float *server_build_ratio,
                                      ChunkSourceView::GenerateCallback generate);

    void operator()(brstd::span<const Pos> positions, brstd::span<std::shared_ptr<LevelChunk>> chunks, int view_radius);

private:
    class Answers;

    bool shouldServerGeneratePos(Answers &answers, const ChunkPos &chunk_pos, float server_build_ratio,
                                 int view_radius) const;

    static constexpr float DEFAULT_SERVER_BUILD_RATIO = 0.0F;

    ::ChunkSource *source_;
    const float *server_build_ratio_;
    ChunkSourceView::GenerateCallback generate_;
};

}  // namespace endstone::core
