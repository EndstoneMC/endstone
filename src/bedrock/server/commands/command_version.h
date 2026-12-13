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
#include <utility>

enum class CurrentCmdVersion : std::int32_t {
    ClonePartialBedBlockFix = 50,
    TeleportEntityDimensionPositionFix = 51,
    TimeOfCommandOverloads = 52,
    RedstoneCircuitStateChangeFix = 53,
    TimeCommandPreventNegativeTime = 54,
    TimeCommandClocksRelease = 55,
    GameTestRunSetMultiTag = 56,
    SameActorBlockReplacementRetainsItemsFix = 57,
    Latest = 57,
};

class CommandVersion {
public:
    inline static const int CurrentVersion = std::to_underlying(CurrentCmdVersion::Latest);

    // Endstone: private -> public
    int from;
    int to;
};
