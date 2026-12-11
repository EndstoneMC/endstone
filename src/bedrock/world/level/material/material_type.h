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

namespace SharedTypes::v1_26_20 {
enum class MaterialType : std::uint8_t {
    Air = 0,
    Dirt = 1,
    Wood = 2,
    Metal = 3,
    Grate = 4,
    Water = 5,
    Lava = 6,
    Leaves = 7,
    Plant = 8,
    SolidPlant = 9,
    Fire = 10,
    Glass = 11,
    Explosive = 12,
    Ice = 13,
    PowderSnow = 14,
    Cactus = 15,
    Portal = 16,
    StoneDecoration = 17,
    Bubble = 18,
    Barrier = 19,
    DecorationSolid = 20,
    ClientRequestPlaceholder = 21,
    StructureVoid = 22,
    Solid = 23,
    NonSolid = 24,
    Any = 25,
    _Size = 26,
};
}  // namespace SharedTypes::v1_26_20

namespace SharedTypes::Comprehensive {
using MaterialType = v1_26_20::MaterialType;
}  // namespace SharedTypes::Comprehensive

using MaterialType = SharedTypes::Comprehensive::MaterialType;  // Endstone
