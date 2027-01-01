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
#include <optional>

#include <entt/entt.hpp>

#include "bedrock/bedrock.h"
#include "bedrock/forward.h"
#include "bedrock/world/level/block_pos.h"

class Block;

// TODO(fixme): check the name
class PoiBlockRegistry {
public:
    [[nodiscard]] std::optional<std::uint16_t> getType(const Block &block) const
    {
        const auto it = types_by_block_.find(&block);
        if (it == types_by_block_.end() || it->second == 0xffff) {
            return std::nullopt;
        }
        return it->second;
    }

private:
    // TODO(fixme): find out the members before the map
    alignas(std::max_align_t) std::byte unknown_[56];
    entt::dense_map<const Block *, std::uint16_t> types_by_block_;
};

#ifdef __linux__
// TODO(fixme): check the name
class PoiSection {
public:
    void clear();
    // ...
};

// TODO(fixme): check the name
class PoiStorage {
public:
    ENDSTONE_HOOK PoiSection *find(BlockPos pos);
    ENDSTONE_HOOK PoiSection *getOrCreate(BlockPos pos);
    // ...
};

extern "C" ENDSTONE_HOOK void endstone_poi_scan(PoiSection *section, BlockPos pos, const SubChunk &sub_chunk);
#endif

// TODO(fixme): check the name
class PoiManager {
public:
    [[nodiscard]] const PoiBlockRegistry &getBlockRegistry() const { return *block_registry_; }

#ifdef __linux__
    PoiStorage &getStorage() { return storage_; }  // Endstone
    void add(BlockPos pos, std::uint16_t type);
    void remove(BlockPos pos);
#endif

private:
    const PoiBlockRegistry *block_registry_;
#ifdef __linux__
    LevelStorage *level_storage_;
    PoiStorage storage_;
#endif
    // ...
};
