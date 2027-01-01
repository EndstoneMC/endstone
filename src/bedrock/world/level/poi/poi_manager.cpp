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

#include "bedrock/world/level/poi/poi_manager.h"

#ifdef __linux__
#include "bedrock/symbol.h"

void PoiSection::clear()
{
    BEDROCK_CALL(&PoiSection::clear, this);
}

void PoiManager::add(BlockPos pos, std::uint16_t type)
{
    BEDROCK_CALL(&PoiManager::add, this, pos, type);
}

void PoiManager::remove(BlockPos pos)
{
    BEDROCK_CALL(&PoiManager::remove, this, pos);
}
#endif
