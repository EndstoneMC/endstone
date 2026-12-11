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
#include <unordered_map>

#include "bedrock/bedrock.h"
#include "bedrock/world/eas/attribute_registry.h"

namespace EnvironmentAttributeBlockNotifications {
class LevelChunkEnvironmentAttributeNotifications {
public:
    LevelChunkEnvironmentAttributeNotifications();

private:
    alignas(8) std::byte queue_[24];  // Endstone
    std::unordered_map<EAS::AttributeHandle, std::uint32_t> scheduled_versions_;
    std::uint32_t version_;
    std::uint32_t resync_version_;
};
BEDROCK_STATIC_ASSERT_SIZE(LevelChunkEnvironmentAttributeNotifications, 96, 72);
}  // namespace EnvironmentAttributeBlockNotifications
