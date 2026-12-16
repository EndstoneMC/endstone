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

#include "bedrock/world/level/dimension/dimension.h"

#include "bedrock/world/level/level.h"

bool Dimension::isBrightOutside() const
{
    return isNaturalDimension() && sky_darken_.value < 4;
}

Level &Dimension::getLevel() const
{
    return static_cast<Level &>(level_);
}

ChunkSource &Dimension::getChunkSource() const
{
    return *chunk_source_;
}

ChunkBuildOrderPolicyBase &Dimension::getChunkBuildOrderPolicy()
{
    return *chunk_build_order_policy_;
}

LevelChunkBuilderData *Dimension::getLevelChunkBuilderData()
{
    return level_chunk_builder_data_.get();
}

// BlockSource &Dimension::getBlockSourceFromMainChunkSource() const
// {
//     return *block_source_;
// }

Weather &Dimension::getWeather() const
{
    return *weather_;
}

CircuitSystem &Dimension::getCircuitSystem()
{
    return *circuit_system_;
}

bool Dimension::isRedstoneTick()
{
    return circuit_system_tick_rate_ >= CIRCUIT_TICK_RATE;
}

const std::string &Dimension::getName() const
{
    return name_;
}

WeakRef<Dimension> Dimension::getWeakRef()
{
    return WeakRef<Dimension>(weak_from_this());
}
