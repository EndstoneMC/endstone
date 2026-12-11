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

#include <bitset>

namespace BedrockLog {
enum LogCategory : unsigned int {
    LogArea = 0,
    LogWorldGen = 1,
    LogLoot = 2,
    LogRender = 3,
    LogStructure = 4,
    LogUI = 5,
    LogOnline = 6,
    NumLogCategories = 7,
};

enum LogRule : unsigned int {
    DefaultRules = 0,
    ClientAndServer = 1,
};
}  // namespace BedrockLog

enum LogAreaID {
    LOG_AREA_ALL,
    LOG_AREA_PLATFORM,
    LOG_AREA_ENTITY,
    LOG_AREA_DATABASE,
    LOG_AREA_GUI,
    LOG_AREA_SYSTEM,
    LOG_AREA_NETWORK,
    LOG_AREA_RENDER,
    LOG_AREA_MEMORY,
    LOG_AREA_ANIMATION,
    LOG_AREA_INPUT,
    LOG_AREA_LEVEL,
    LOG_AREA_SERVER,
    LOG_AREA_DLC,
    LOG_AREA_PHYSICS,
    LOG_AREA_FILE,
    LOG_AREA_STORAGE,
    LOG_AREA_REALMS,
    LOG_AREA_REALMSAPI,
    LOG_AREA_XBOXLIVE,
    LOG_AREA_USERMANAGER,
    LOG_AREA_XSAPI,
    LOG_AREA_PERF,
    LOG_AREA_TELEMETRY,
    LOG_AREA_BLOCKS,
    LOG_AREA_RAKNET,
    LOG_AREA_GAMEFACE,
    LOG_AREA_SOUND,
    LOG_AREA_INTERACTIVE,
    LOG_AREA_SCRIPTING,
    LOG_AREA_PLAYFAB,
    LOG_AREA_AUTOMATION,
    LOG_AREA_PERSONA,
    LOG_AREA_TEXTURE,
    LOG_AREA_ASSETPACKAGES,
    LOG_AREA_ITEMS,
    LOG_AREA_SERVICES,
    LOG_AREA_VOLUMES,
    LOG_AREA_LOOTTABLE,
    LOG_AREA_SIDEBAR,
    LOG_AREA_LOCALIZATION,
    LOG_AREA_MOVEMENT,
    LOG_AREA_LIVEEVENTS,
    LOG_AREA_EDITOR,
    LOG_AREA_LEVELTRANSITION,
    LOG_AREA_UNKNOWN,
    LOG_AREA_STORE,
    LOG_AREA_WORLD,
    LOG_AREA_MESSAGING,
    LOG_AREA_NETHERNET,
    LOG_AREA_SERIALIZATION,
    LOG_AREA_DISCONNECTIONSCREEN,
    LOG_AREA_DIMENSIONS,
    NUM_LOG_AREAS,
};

namespace BedrockLog {
class LogAreaFilter : std::bitset<NUM_LOG_AREAS> {
public:
    using std::bitset<NUM_LOG_AREAS>::test;  // Endstone
};
}  // namespace BedrockLog
