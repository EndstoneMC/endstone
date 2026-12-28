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

#include "bedrock/bedrock.h"
#include "bedrock/forward.h"

namespace ValidateClientPlayerActionSystem {
ENDSTONE_HOOK void comparePlayerActionComponent(
    const StrictEntityContext &entity, const PlayerActionComponent &server_player_action,
    const ServerPlayerCurrentMovementComponent &server_player_current_movement,
    ActorDataDirtyFlagsComponent &actor_data_dirty_flags, AttributesComponent &attributes,
    const Optional<const ActorUniqueIDComponent> &actor_unique_id, const Optional<const AbilitiesComponent> &abilities,
    const EntityModifier<SendPacketsComponent> &send_packets);
}  // namespace ValidateClientPlayerActionSystem
