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
#include "endstone/event/inventory/inventory_event.h"
#include "endstone/player.h"
#include "endstone/util/pointers.h"

namespace endstone {

/**
 * An abstract base class for events that describe an interaction between a Player and the contents of an Inventory.
 */
class InventoryInteractEvent : public Cancellable<InventoryEvent> {
public:
    InventoryInteractEvent(const NotNull<Inventory> &inventory, const NotNull<Player> &who_clicked)
        : Cancellable(inventory), who_clicked_(who_clicked) {};

    /**
     * Gets the player who performed the click.
     *
     * @return The clicking player.
     */
    [[nodiscard]] const NotNull<Player> &getWhoClicked() const { return who_clicked_; }

    /**
     * Sets the result of this event. This will change whether this event is considered cancelled.
     *
     * @param result the new result for this event
     * @see isCancelled()
     */
    void setResult(EventResult result) { result_ = result; }

    /**
     * Gets the result of this event. The result describes the behavior that will be applied to the inventory in
     * relation to this event.
     *
     * @return the result of this event.
     */
    [[nodiscard]] EventResult getResult() const { return result_; }

    /**
     * Gets whether this event is cancelled. This is based off of the value returned by getResult().
     * `EventResult::Allow` and `EventResult::Default` will result in a returned value of `false`, but
     * `EventResult::Deny` will result in a returned value of `true`.
     *
     * @return whether the event is cancelled
     */
    [[nodiscard]] bool isCancelled() const override { return result_ == EventResult::Deny; }

    /**
     * Proxy method to setResult() for the Cancellable interface. setResult() is preferred, as it allows you to specify
     * the result beyond `EventResult::Deny` and `EventResult::Allow`.
     *
     * @param cancel result becomes `EventResult::Deny` if `true`, `EventResult::Allow` if `false`
     */
    void setCancelled(bool cancel) override { setResult(cancel ? EventResult::Deny : EventResult::Allow); }

private:
    NotNull<Player> who_clicked_;
    EventResult result_{EventResult::Default};
};

}  // namespace endstone
