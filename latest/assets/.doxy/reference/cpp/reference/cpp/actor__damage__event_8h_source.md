

# File actor\_damage\_event.h

[**File List**](files.md) **>** [**actor**](dir_621c26b5fd4198aba66e7e31570ce44a.md) **>** [**actor\_damage\_event.h**](actor__damage__event_8h.md)

[Go to the documentation of this file](actor__damage__event_8h.md)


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

#include <memory>
#include <utility>

#include "endstone/actor/mob.h"
#include "endstone/damage/damage_source.h"
#include "endstone/event/actor/actor_event.h"
#include "endstone/event/cancellable.h"
#include "endstone/util/pointers.h"

namespace endstone {

class ActorDamageEvent : public Cancellable<ActorEvent<Mob>> {
public:
    ENDSTONE_EVENT(ActorDamageEvent);
    ActorDamageEvent(const NotNull<Mob> &actor, const NotNull<DamageSource> &damage_source, const float damage)
        : Cancellable(actor), damage_source_(damage_source), damage_(damage)
    {
    }

    [[nodiscard]] float getDamage() const { return damage_; }

    void setDamage(const float damage) { damage_ = damage; }

    [[nodiscard]] const NotNull<DamageSource> &getDamageSource() const { return damage_source_; }

private:
    NotNull<DamageSource> damage_source_;
    float damage_;
};

}  // namespace endstone
```


