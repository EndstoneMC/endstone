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

#include <optional>
#include <utility>

#include "endstone/event/cancellable.h"
#include "endstone/event/player/player_event.h"
#include "endstone/level/location.h"

namespace endstone {

/**
 * Called when a player's spawn is set, either by themselves or otherwise.
 *
 * Cancelling this event will prevent the spawn from being set.
 *
 * @note Only the block coordinates and the dimension of the location are written back, since Bedrock does not keep a
 * yaw or pitch for a respawn point. Bedrock still reports success for a cancelled `/spawnpoint`, and still plays the
 * sound and shows the message of a cancelled respawn anchor, while the spawn stays unchanged. Bedrock sends its own
 * message when a spawn is set, so the event carries no notification. It is not called when Bedrock clears a respawn
 * point as a player respawns, through `/clearspawnpoint`, through `/spawnpoint` below y 0 in command version 12 or
 * earlier, when a player breaks their own bed, or while a player first spawns after joining.
 */
class PlayerSetSpawnEvent final : public Cancellable<PlayerEvent> {
public:
    ENDSTONE_EVENT(PlayerSetSpawnEvent);

    /**
     * Represents the cause of the spawn change.
     */
    enum class Cause {
        /** When a player interacts successfully with a bed. */
        Bed,
        /** When a player interacts successfully with a respawn anchor. */
        RespawnAnchor,
        /** When the `/spawnpoint` command is used on a player. */
        Command,
        /** When a plugin uses Player::setRespawnLocation(). */
        Plugin,
        /** Fallback cause. */
        Unknown,
    };

    PlayerSetSpawnEvent(const NotNull<Player> &player, Cause cause, std::optional<Location> location, bool forced)
        : Cancellable(player), cause_(cause), location_(std::move(location)), forced_(forced)
    {
    }

    /**
     * Gets the cause of this event.
     *
     * @return the cause
     */
    [[nodiscard]] Cause getCause() const { return cause_; }

    /**
     * Gets the location that the spawn is set to.
     *
     * @return the spawn location, or std::nullopt if removing the location
     */
    [[nodiscard]] const std::optional<Location> &getLocation() const { return location_; }

    /**
     * Sets the location to be set as the spawn location.
     *
     * A location whose dimension is unloaded is ignored, and the spawn is set to the location the event was called
     * with.
     *
     * @param location the spawn location, or std::nullopt to remove the spawn location
     */
    void setLocation(std::optional<Location> location) { location_ = std::move(location); }

    /**
     * Gets if this is a force spawn location.
     *
     * @return `true` if forced
     */
    [[nodiscard]] bool isForced() const { return forced_; }

    /**
     * Sets if this is a forced spawn location.
     *
     * @param forced `true` to force
     */
    void setForced(bool forced) { forced_ = forced; }

private:
    Cause cause_;
    std::optional<Location> location_;
    bool forced_;
};

}  // namespace endstone
