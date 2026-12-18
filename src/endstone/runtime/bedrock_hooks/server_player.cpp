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

#include "bedrock/server/server_player.h"

#include "bedrock/entity/components/dimension_transition_component.h"
#include "bedrock/world/level/dimension/vanilla_dimensions.h"
#include "bedrock/world/level/portal_forcer.h"
#include "endstone/core/actor/actor.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/level/dimension.h"
#include "endstone/core/level/location.h"
#include "endstone/core/player.h"
#include "endstone/core/server.h"
#include "endstone/event/player/player_portal_event.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneEventFactory;

void ServerPlayer::changeDimension(DimensionType to_id)
{
    auto to_dimension = getLevel().getOrCreateDimension(to_id);
    if (!to_dimension.isSet()) {
        return;
    }

    const auto player = getEndstoneActor<endstone::core::EndstonePlayer>();
    ChangeDimensionRequest request(getDimensionId(), to_id, getPosition(), Vec3::ZERO, true, false,
                                   DimensionChangeSource::Portal);
    static_cast<IPlayerDimensionTransferer &>(
        getLevel().getPlayerDimensionTransferManager()->getPlayerDimensionTransferConnector())
        .setTransitionLocation(*this, request, *to_dimension.unwrap());

    const auto finds_exit_portal =
        request.from_dimension_id != VanillaDimensions::TheEnd && request.to_dimension_id != VanillaDimensions::TheEnd;
    const auto search_start =
        finds_exit_portal
            ? to_dimension.unwrap()->translatePosAcrossDimension(request.from_location, request.from_dimension_id)
            : request.to_location;
    const auto from_location =
        endstone::core::EndstoneLocation::toEndstone(request.from_location, request.from_dimension_id);
    const auto to_location = endstone::core::EndstoneLocation::toEndstone(search_start, request.to_dimension_id);
    auto e = EndstoneEventFactory::call<endstone::PlayerPortalEvent>(player, from_location, to_location);
    if (e->isCancelled() || !e->getTo().isDimensionLoaded() || !isAlive()) {
        return;
    }

    const auto &to = e->getTo();
    if (to == to_location) {
        ENDSTONE_HOOK_CALL_ORIGINAL(&ServerPlayer::changeDimension, this, to_id);
        return;
    }

    const auto target_id = to.getDimension().cast<endstone::core::EndstoneDimension>()->getHandle().getDimensionId();
    const Vec3 target{to.getX(), to.getY(), to.getZ()};
    if (!finds_exit_portal) {
        if (target_id == request.from_dimension_id) {
            getEntity().getComponent<endstone::core::EndstoneServerPlayerComponent>().internal_teleport = true;
        }
        player->teleport(to);
        return;
    }

    _setDimensionTransitionComponent(request.from_dimension_id, target_id, 300);
    auto &transition = getEntity().getOrAddComponent<DimensionTransitionComponent>();
    auto entrance = target;
    const auto &portal_forcer = getLevel().getPortalForcer();
    BlockPos exit_block_pos;
    if (const auto exit_record = portal_forcer._findPortal(target_id, BlockPos(target),
                                                           PortalForcer::PORTAL_SEARCH_RADIUS, exit_block_pos)) {
        BlockPos source_block_pos;
        const auto source_record = portal_forcer._findPortal(transition.portal_entrance_dimension,
                                                             BlockPos(transition.portal_entrance_position),
                                                             PortalForcer::PORTAL_SEARCH_RADIUS, source_block_pos);
        Vec3 position = exit_block_pos;
        if (source_record) {
            auto axis = PortalAxis::Unknown;
            PortalForcer::_applyNormalizedPortalPosition(
                position, axis,
                PortalForcer::_getNormalizedPortalPosition(transition.portal_entrance_position, *source_record),
                *exit_record);
        }
        BlockPos found_block_pos;
        if (portal_forcer._findPortal(target_id, BlockPos(position), PortalForcer::PORTAL_SEARCH_RADIUS,
                                      found_block_pos) == exit_record) {
            entrance = position;
        }
    }
    transition.portal_entrance_position = entrance;
    transition.portal_entrance_dimension = target_id;
    if (target_id == request.from_dimension_id) {
        getEntity().getComponent<endstone::core::EndstoneServerPlayerComponent>().internal_teleport = true;
        teleportTo(entrance, true, 3, 1, false);
        return;
    }
    getLevel().requestPlayerChangeDimension(*this, ChangeDimensionRequest(request.from_dimension_id, target_id,
                                                                          request.from_location, entrance, false, false,
                                                                          DimensionChangeSource::Portal));
}
