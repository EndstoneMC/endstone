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

#include <cstddef>
#include <cstdint>

#include <entt/entt.hpp>

#include "bedrock/bedrock.h"

class Block;

// TODO(fixme): check the name
class PoiBlockRegistry {
public:
    [[nodiscard]] bool contains(const Block &block) const { return types_by_block_.contains(&block); }

private:
    // TODO(fixme): find out the members before the map
    alignas(std::max_align_t) std::byte unknown_[56];
    entt::dense_map<const Block *, std::uint16_t> types_by_block_;
};

// TODO(fixme): check the name
class PoiManager {
public:
    [[nodiscard]] const PoiBlockRegistry &getBlockRegistry() const { return *block_registry_; }

private:
    const PoiBlockRegistry *block_registry_;
    // ...
};
