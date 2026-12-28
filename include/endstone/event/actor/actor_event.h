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

#include "endstone/actor/actor.h"
#include "endstone/event/event.h"
#include "endstone/util/pointers.h"

namespace endstone {
/**
 * @brief Represents an Actor-related event
 */
template <typename T>
class ActorEvent : public Event {
public:
    explicit ActorEvent(const NotNull<T> &actor) : actor_(actor) {};
    ~ActorEvent() override = default;

    /**
     * @brief Returns the Actor involved in this event
     *
     * @return Actor which is involved in this event
     */
    [[nodiscard]] const NotNull<T> &getActor() const { return actor_; }

    /**
     * Gets the ActorType of the Actor involved in this event.
     *
     * @return ActorType of the Actor involved in this event
     */
    [[nodiscard]] const ActorType &getActorType() const { return actor_->getType(); }

private:
    NotNull<T> actor_;
};
}  // namespace endstone
