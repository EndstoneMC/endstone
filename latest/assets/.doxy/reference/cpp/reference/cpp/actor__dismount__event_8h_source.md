

# File actor\_dismount\_event.h

[**File List**](files.md) **>** [**actor**](dir_621c26b5fd4198aba66e7e31570ce44a.md) **>** [**actor\_dismount\_event.h**](actor__dismount__event_8h.md)

[Go to the documentation of this file](actor__dismount__event_8h.md)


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

#include "endstone/event/actor/actor_event.h"
#include "endstone/event/cancellable.h"

namespace endstone {

class ActorDismountEvent : public Cancellable<ActorEvent<Actor>> {
public:
    ENDSTONE_EVENT(ActorDismountEvent);

    explicit ActorDismountEvent(const NotNull<Actor> &actor, const NotNull<Actor> &dismounted, bool cancellable = true)
        : Cancellable(actor), dismounted_(dismounted), cancellable_(cancellable)
    {
    }

    void setCancelled(bool cancel) override
    {
        if (cancel && !cancellable_) {
            return;
        }
        Cancellable::setCancelled(cancel);
    }

    [[nodiscard]] bool isCancellable() const { return cancellable_; }

    [[nodiscard]] const NotNull<Actor> &getDismounted() const { return dismounted_; }

private:
    NotNull<Actor> dismounted_;
    bool cancellable_;
};

}  // namespace endstone
```


