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

#include <memory>
#include <utility>

#include "endstone/core/server.h"
#include "endstone/util/pointers.h"

namespace endstone::core {
class EndstoneEventFactory {
public:
    template <typename EventType, typename... Args>
    static NotNull<EventType> call(Args &&...args)
    {
        auto event = std::make_shared<EventType>(std::forward<Args>(args)...);
        EndstoneServer::getInstance().getPluginManager().callEvent(*event);
        return event;
    }
};
}  // namespace endstone::core
