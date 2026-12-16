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

#include <unordered_map>

#include "bedrock/core/math/vec3.h"
#include "bedrock/platform/threading/mutex_details.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/chunk_pos.h"

class FeatureTerrainAdjustments {
public:
    struct Descriptions;

    FeatureTerrainAdjustments();

private:
    std::unordered_map<ChunkPos, Descriptions> descriptions_to_process_;
    Bedrock::Threading::SharedMutex mutex_;
};
