// Copyright (c) 2026, The Endstone Project. (https://endstone.dev) All Rights Reserved.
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

#include <algorithm>
#include <stdexcept>
#include <typeinfo>
#include <utility>
#include <vector>

#include "endstone/event/event.h"
#include "endstone/object.h"
#include "endstone/util/pointers.h"

namespace endstone::python {
template <typename PacketEvent, typename Executor>
auto filterPacketIds(std::vector<int> packet_ids, Executor executor)
{
    if (std::ranges::any_of(packet_ids, [](int id) { return id < 0; })) {
        throw std::invalid_argument("packet_ids must contain non-negative integers");
    }
    std::ranges::sort(packet_ids);
    return [ids = std::move(packet_ids), executor = std::move(executor)](const NotNull<Event> &event) {
        const auto &e = *event;
        if (ClassInfo(typeid(e)) == typeid(PacketEvent) &&
            std::ranges::binary_search(ids, static_cast<const PacketEvent &>(e).getPacketId())) {
            executor(event);
        }
    };
}
}  // namespace endstone::python
