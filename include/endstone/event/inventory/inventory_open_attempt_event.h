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

namespace endstone {

/**
 * Called after PlayerInteractEvent when a player tries to use a supported block container.
 * Cancellation blocks the interaction before vanilla handles it. Even an allowed attempt
 * may fail, for example when a chest is obstructed. Listen to InventoryOpenEvent for success.
 * Sneaking while holding an item, entity containers and opens outside the block interaction
 * path do not trigger this event.
 */
class InventoryOpenAttemptEvent : public Cancellable<InventoryEvent> {
public:
    ENDSTONE_EVENT(InventoryOpenAttemptEvent);
    using Cancellable::Cancellable;
};

}  // namespace endstone
