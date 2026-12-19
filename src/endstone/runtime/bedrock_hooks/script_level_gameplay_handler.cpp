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

#include "bedrock/scripting/event_handlers/script_level_gameplay_handler.h"

#include "bedrock/gameplayhandlers/gameplay_handler_result.h"
#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/events/level_events.h"
#include "endstone/core/actor/actor.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/server.h"
#include "endstone/event/actor/actor_spawn_event.h"
#include "endstone/event/weather/thunder_change_event.h"
#include "endstone/event/weather/weather_change_event.h"
#include "endstone/runtime/vtable_hook.h"

using endstone::core::EndstoneEventFactory;

namespace {
bool handleEvent(const LevelAddedActorEvent &event)
{
    if (auto *actor = WeakEntityRef(event.actor).tryUnwrap<::Actor>(); actor && !actor->isPlayer()) {
        auto e = EndstoneEventFactory::call<endstone::ActorSpawnEvent>(actor->getEndstoneActor());
        auto &component = actor->getEntity().getComponent<endstone::core::EndstoneActorComponent>();
        component.spawn_event = e;
        if (e->isCancelled()) {
            actor->despawn();
        }
        component.spawn_event = nullptr;
    }
    return true;
}

bool handleEvent(LevelWeatherChangedEvent &event)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    const auto level = server.getLevel().value();
    if (event.is_raining != event.will_be_raining) {
        auto e = EndstoneEventFactory::call<endstone::WeatherChangeEvent>(level, event.will_be_raining);
        if (e->isCancelled()) {
            event.will_be_raining = event.is_raining;
        }
    }
    if (event.is_lightning != event.will_be_lightning) {
        auto e = EndstoneEventFactory::call<endstone::ThunderChangeEvent>(level, event.will_be_lightning);
        if (e->isCancelled()) {
            event.will_be_lightning = event.is_lightning;
        }
    }
    return true;
}
}  // namespace

HandlerResult ScriptLevelGameplayHandler::handleEvent1(LevelGameplayEvent<void> const &event)
{
    auto visitor = [&](auto &&arg) -> HandlerResult {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Details::ValueOrRef<const LevelAddedActorEvent>>) {
            if (!handleEvent(arg.value())) {
                return HandlerResult::BypassListeners;
            }
        }
        return ENDSTONE_VHOOK_CALL_ORIGINAL(&ScriptLevelGameplayHandler::handleEvent1, this, event);
    };
    return event.visit(visitor);
}

GameplayHandlerResult<CoordinatorResult> ScriptLevelGameplayHandler::handleEvent2(
    MutableLevelGameplayEvent<CoordinatorResult> &event)
{
    auto visitor = [&](auto &&arg) -> GameplayHandlerResult<CoordinatorResult> {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Details::ValueOrRef<LevelWeatherChangedEvent>>) {
            if (!handleEvent(arg.value())) {
                return {HandlerResult::BypassListeners, CoordinatorResult::Cancel};
            }
        }
        return ENDSTONE_VHOOK_CALL_ORIGINAL(&ScriptLevelGameplayHandler::handleEvent2, this, event);
    };
    return event.visit(visitor);
}
