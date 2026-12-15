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

#include <functional>
#include <memory>
#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/core/threading/lockbox.h"
#include "bedrock/platform/brstd/span.h"
#include "bedrock/shared_types/height.h"
#include "bedrock/shared_types/versionless/world/pos.h"
#include "bedrock/util/bounds.h"

class LevelChunk;

template <typename Elem, template <typename...> class LockBoxT = Bedrock::Threading::SharedLockbox>
class GridArea;

template <>
class GridArea<std::shared_ptr<LevelChunk>, Bedrock::Threading::SharedLockbox> {
public:
    using ChunkList = std::vector<std::shared_ptr<LevelChunk>>;
    using DestroyCallback = std::function<void(brstd::span<std::shared_ptr<LevelChunk>>)>;
    using AddCallback = std::function<void(brstd::span<std::shared_ptr<LevelChunk>>)>;
    using GenerateCallback = std::function<void(brstd::span<const Pos>, brstd::span<std::shared_ptr<LevelChunk>>, int)>;

public:  // Endstone: protected -> public
    struct GridAreaChunkData {
        Bounds bounds;
        ChunkList chunks;
        ChunkList new_chunks;
    };

    DestroyCallback destroy_callback_;
    GenerateCallback generate_callback_;
    AddCallback add_callback_;
    Bedrock::Threading::SharedLockbox<GridAreaChunkData> chunk_data_box_;
    bool circle_;
    Height min_height_;
    Height max_height_;
};
BEDROCK_STATIC_ASSERT_SIZE(GridArea<std::shared_ptr<LevelChunk>>::GridAreaChunkData, 96, 96);
BEDROCK_STATIC_ASSERT_SIZE(GridArea<std::shared_ptr<LevelChunk>>, 304, 400);
