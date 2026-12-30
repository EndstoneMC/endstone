

# File inventory\_interact\_event.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**event**](dir_f1d783c0ad83ee143d16e768ebca51c8.md) **>** [**inventory**](dir_d762bdddaaf949e56af1361197bdc822.md) **>** [**inventory\_interact\_event.h**](inventory__interact__event_8h.md)

[Go to the documentation of this file](inventory__interact__event_8h.md)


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

#include "endstone/event/cancellable.h"
#include "endstone/event/inventory/inventory_event.h"
#include "endstone/player.h"
#include "endstone/util/pointers.h"

namespace endstone {

class InventoryInteractEvent : public Cancellable<InventoryEvent> {
public:
    InventoryInteractEvent(const NotNull<Inventory> &inventory, const NotNull<Player> &who_clicked)
        : Cancellable(inventory), who_clicked_(who_clicked) {};

    [[nodiscard]] const NotNull<Player> &getWhoClicked() const { return who_clicked_; }

    void setResult(EventResult result) { result_ = result; }

    [[nodiscard]] EventResult getResult() const { return result_; }

    [[nodiscard]] bool isCancelled() const override { return result_ == EventResult::Deny; }

    void setCancelled(bool cancel) override { setResult(cancel ? EventResult::Deny : EventResult::Allow); }

private:
    NotNull<Player> who_clicked_;
    EventResult result_{EventResult::Default};
};

}  // namespace endstone
```


