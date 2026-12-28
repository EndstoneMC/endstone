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

#include "bedrock/world/level/player_dimension_transferer.h"

#include "bedrock/world/actor/player/player.h"
#include "bedrock/world/level/change_dimension_request.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/player.h"
#include "endstone/core/server.h"
#include "endstone/event/player/player_respawn_event.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneEventFactory;

bool PlayerDimensionTransferer::doRespawnIfReady(Player &player, ChangeDimensionRequest &change_request,
                                                 AddLimboActorHelper *add_limbo_actor_helper)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    if (change_request.change_source == DimensionChangeSource::Portal && player.isAlive() && player.isRespawnReady() &&
        server.getEndstonePluginManager().isEventRegistered<endstone::PlayerRespawnEvent>()) {
        EndstoneEventFactory::call<endstone::PlayerRespawnEvent>(
            player.getEndstoneActor<endstone::core::EndstonePlayer>(),
            endstone::PlayerRespawnEvent::RespawnReason::EndPortal);
    }
    return ENDSTONE_HOOK_CALL_ORIGINAL(&PlayerDimensionTransferer::doRespawnIfReady, this, player, change_request,
                                       add_limbo_actor_helper);
}
