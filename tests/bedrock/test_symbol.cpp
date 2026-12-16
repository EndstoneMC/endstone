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

#include "bedrock/symbol.h"

using endstone::runtime::mangling::itanium_fragment;
using endstone::runtime::mangling::itanium_matches;
using endstone::runtime::mangling::msvc_fragment;
using endstone::runtime::mangling::msvc_matches;
using endstone::runtime::mangling::split_qualified_name;

static_assert(split_qualified_name("tick").size() == 1);
static_assert(split_qualified_name("Level::tick").size() == 2);
static_assert(split_qualified_name("BlockState::StateListNode::mHead")[1] == "StateListNode");

static_assert(itanium_fragment("Level::tick") == "N5Level4tickE");
static_assert(itanium_fragment("getI18n") == "7getI18n");
static_assert(itanium_fragment("LevelChunkBuilderData::enqueueChunkForProcessing") ==
              "N21LevelChunkBuilderData25enqueueChunkForProcessingE");

static_assert(msvc_fragment("Level::tick") == "?tick@Level@@");
static_assert(msvc_fragment("getI18n") == "?getI18n@@");
static_assert(msvc_fragment("A::B::c") == "?c@B@A@@");

static_assert(itanium_matches("_ZN5Level4tickEv", itanium_fragment("Level::tick")));
static_assert(itanium_matches("_ZNK5Level4tickEv", itanium_fragment("Level::tick")));
static_assert(itanium_matches("_Z7getI18nv", itanium_fragment("getI18n")));
static_assert(!itanium_matches("_ZN5Level8tickTestEv", itanium_fragment("Level::tick")));
static_assert(!itanium_matches("_ZN5Outer5Level4tickEv", itanium_fragment("Level::tick")));

static_assert(msvc_matches("?tick@Level@@UEAAXXZ", msvc_fragment("Level::tick")));
static_assert(!msvc_matches("?tick@Level@Outer@@UEAAXXZ", msvc_fragment("Level::tick")));
static_assert(!msvc_matches("?tickTest@Level@@UEAAXXZ", msvc_fragment("Level::tick")));

#ifdef _WIN32
static_assert(endstone::runtime::find_symbol("Level::tick") == "?tick@Level@@UEAAXXZ");
#else
static_assert(endstone::runtime::find_symbol("Level::tick") == "_ZN5Level4tickEv");
#endif
static_assert(endstone::runtime::find_symbol("BlockState::StateListNode::mHead") == "BlockState::StateListNode::mHead");
