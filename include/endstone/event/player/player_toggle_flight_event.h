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

#include "endstone/event/cancellable.h"
#include "endstone/event/player/player_event.h"

namespace endstone {

/**
 * @brief Called when a player toggles their flying state.
 */
class PlayerToggleFlightEvent : public Cancellable<PlayerEvent> {
public:
    ENDSTONE_EVENT(PlayerToggleFlightEvent);

    explicit PlayerToggleFlightEvent(const NotNull<Player> &player, bool flying) : Cancellable(player), flying_(flying)
    {
    }

    /**
     * @brief Returns whether the player is trying to start or stop flying.
     *
     * @return Flying state
     */
    [[nodiscard]] bool isFlying() const { return flying_; }

private:
    bool flying_;
};

}  // namespace endstone
