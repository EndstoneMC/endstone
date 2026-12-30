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
#include <vector>

#include "endstone/actor/actor.h"
#include "endstone/potion/effect.h"

namespace endstone {
/**
 * @brief Represents a mobile entity (i.e. living entity), such as a monster or player.
 */
class Mob : public Actor {
public:
    /**
     * @brief Checks to see if an actor is gliding, such as using an Elytra.
     * @return True if this actor is gliding.
     */
    [[nodiscard]] virtual bool isGliding() const = 0;

    /**
     * @brief Checks to see if an actor is swimming.
     *
     * @return True if this actor is swimming.
     */
    [[nodiscard]] virtual bool isSwimming() const = 0;

    /**
     * @brief Gets the entity's health from 0 to its max possible value, where 0 is dead.
     *
     * @return Health represented from 0 to max
     */
    [[nodiscard]] virtual int getHealth() const = 0;

    /**
     * Sets the entity's health from 0 to its possible value, where 0 is dead.
     *
     * @param health New health represented from 0 to max
     */
    virtual void setHealth(int health) const = 0;

    /**
     * @brief Gets the maximum health this entity has.
     *
     * @return Maximum health
     */
    [[nodiscard]] virtual int getMaxHealth() const = 0;

    /**
     * @brief Sets the maximum health this entity can have.
     *
     * If the health of the entity is above the value provided, it will be set to that value.
     *
     * @note An entity with a health bar e.g., Player, EnderDragon, Wither, etc. will have their bar scaled accordingly.
     *
     * @param health amount of health to set the maximum to
     */
    virtual void setMaxHealth(int health) const = 0;

    /**
     * Adds the given Effect to this mob.
     *
     * @param effect Effect to be added
     * @return Whether the effect could be added
     * @throws std::runtime_error if called from a thread other than the server thread
     */
    virtual bool addEffect(const Effect &effect) = 0;

    /**
     * Attempts to add all of the given Effects to this mob.
     *
     * @param effects The effects to add
     * @return Whether all of the effects could be added
     * @throws std::runtime_error if called from a thread other than the server thread
     * @see addEffect()
     */
    virtual bool addEffects(const std::vector<Effect> &effects) = 0;

    /**
     * Removes any effects of the given type that are present on this mob.
     *
     * @param type The effect type to remove
     */
    virtual void removeEffect(EffectId type) = 0;

    /**
     * Removes all effects that are currently active on this mob.
     *
     * @return Whether any effect was removed
     */
    virtual bool clearActiveEffects() = 0;

    /**
     * Checks whether this mob has an effect of the given type.
     *
     * @param type The effect type to check
     * @return Whether the mob has the given effect active
     */
    [[nodiscard]] virtual bool hasEffect(EffectId type) const = 0;

    /**
     * Returns the active Effect of the specified type.
     *
     * @param type The effect type to check
     * @return The active effect, or `std::nullopt` if not present
     */
    [[nodiscard]] virtual std::optional<Effect> getEffect(EffectId type) const = 0;

    /**
     * Returns all currently active Effects on this mob.
     *
     * @return A vector of Effects
     */
    [[nodiscard]] virtual std::vector<Effect> getActiveEffects() const = 0;
};
}  // namespace endstone
