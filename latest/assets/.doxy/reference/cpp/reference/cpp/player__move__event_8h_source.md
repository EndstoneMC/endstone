

# File player\_move\_event.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**event**](dir_f1d783c0ad83ee143d16e768ebca51c8.md) **>** [**player**](dir_7c05c37b25e9c9eccd9c63c2d313ba28.md) **>** [**player\_move\_event.h**](player__move__event_8h.md)

[Go to the documentation of this file](player__move__event_8h.md)


```C++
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

#include <utility>

#include "endstone/check.h"
#include "endstone/event/cancellable.h"
#include "endstone/event/player/player_event.h"
#include "endstone/level/location.h"
#include "endstone/util/result.h"

namespace endstone {

class PlayerMoveEvent : public Cancellable<PlayerEvent> {
public:
    ENDSTONE_EVENT(PlayerMoveEvent);

    explicit PlayerMoveEvent(const NotNull<Player> &player, Location from, Location to)
        : Cancellable(player), from_(std::move(from)), to_(std::move(to))
    {
    }

    [[nodiscard]] const Location &getFrom() const { return from_; }

    void setFrom(const Location &from)
    {
        Preconditions::checkArgument(from.getDimension() != nullptr, "Cannot use a location with no dimension.");
        from_ = from;
    }

    [[nodiscard]] const Location &getTo() const { return to_; }

    void setTo(const Location &to)
    {
        Preconditions::checkArgument(to.getDimension() != nullptr, "Cannot use a location with no dimension.");
        to_ = to;
    }

    Location from_;
    Location to_;
};

}  // namespace endstone
```


