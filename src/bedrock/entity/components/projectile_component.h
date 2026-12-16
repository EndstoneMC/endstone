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

#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/common_types.h"
#include "bedrock/core/math/vec3.h"
#include "bedrock/shared_types/comprehensive/particle_type.h"
#include "bedrock/world/actor/actor_unique_id.h"
#include "bedrock/world/level/block_pos.h"
#include "bedrock/world/phys/hit_result.h"

class ProjectileComponent {
public:
    ENDSTONE_HOOK void initFromDefinition(Actor &owner);

private:
    bool was_on_ground_;
    bool no_physics_;
    ActorUniqueID owner_id_;
    Vec3 thrown_pos_;
    Vec3 apex_pos_;
    bool found_apex_;
    int despawn_timer_;
    int lifetime_;
    int flight_time_;
    int on_ground_time_;
    int shake_time_;
    BlockPos block_;
    BlockPos stuck_to_block_pos_;
    Vec3 collision_pos_;
    int enchant_power_;
    int enchant_impaler_;
    HitResult hit_result_;
    FacingID hit_facing_;
    bool reflect_;
    int reflect_immunity_ticks_;
    float power_;
    float damage_;
    Vec3 offset_;
    ParticleType hit_particle_;
    float gravity_;
    float upwards_angle_offset_;
    std::vector<OnHitSubcomponent *> on_hit_commands_;
    // ...
};
