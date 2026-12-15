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

#include "bedrock/bedrock.h"
#include "bedrock/chunk_source_view.h"
#include "bedrock/util/bounds.h"
#include "bedrock/world/level/chunk/chunk_source.h"
#include "bedrock/world/level/chunk/chunk_source_view_generate_mode.h"

class ChunkViewSource : public ChunkSource {
public:
    ChunkViewSource(ChunkSource &main_source, ChunkSource::LoadMode parent_load_mode);
    ~ChunkViewSource() override;

    ENDSTONE_HOOK void move(const Bounds &bounds, bool circle, ChunkSourceViewGenerateMode chunk_view_generate_mode,
                            ChunkSourceView::AddCallback add, const float *server_build_ratio);

private:
    ChunkSource::LoadMode parent_load_mode_;
    ChunkSourceView area_;
    ChunkSource &main_source_;
};
BEDROCK_STATIC_ASSERT_SIZE(ChunkViewSource, 432, 544);
