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

#include "bedrock/core/math/vec3.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/level/chunk_pos.h"

class ChunkBuildOrderPolicyBase {
public:
    static const std::uint32_t INVALID_HANDLE = 4294967295;
    ChunkBuildOrderPolicyBase() = default;           // Endstone: defined inline
    virtual ~ChunkBuildOrderPolicyBase() = default;  // Endstone: defined inline
    [[nodiscard]] virtual std::int32_t getChunkRebuildPriority(const ChunkPos &) const = 0;
    virtual std::uint32_t registerForUpdates() = 0;  // Endstone: pure
    virtual void unregisterForUpdates(std::uint32_t) = 0;
    virtual void setPlayerInfluence(std::uint32_t, const ChunkPos &, const Vec3 &) = 0;
    virtual void setTickingAreaInfluence(std::uint32_t, const ChunkPos &, int, int, bool, bool) = 0;
    virtual void updateInfluences() = 0;
};
