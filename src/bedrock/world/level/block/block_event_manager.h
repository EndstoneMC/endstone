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
#include <memory>
#include <vector>

#include "bedrock/bedrock.h"

namespace BlockEvents {
enum class BlockEventType : std::uint8_t {
    Tick = 7,
    RandomTick = 8,
};

class IBlockEventExecutor {
public:
    virtual ~IBlockEventExecutor() = default;
    [[nodiscard]] virtual BlockEventType getType() const = 0;
};

class BlockEventManager {
    bool finalized_;
    std::vector<std::unique_ptr<IBlockEventExecutor>> event_executors_;

public:
    [[nodiscard]] bool isFinalized() const { return finalized_; }
    [[nodiscard]] const std::vector<std::unique_ptr<IBlockEventExecutor>> &getExecutors() const
    {
        return event_executors_;
    }
    void finalize();
};
}  // namespace BlockEvents
BEDROCK_STATIC_ASSERT_SIZE(BlockEvents::BlockEventManager, 32, 32);
