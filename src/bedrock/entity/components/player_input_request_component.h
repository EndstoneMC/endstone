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
#include "bedrock/core/math/vec2.h"
#include "bedrock/core/math/vec3.h"

struct CanSprintResult {
    bool is_allowed_to_sprint;
    bool is_limited_by_hunger;
};

struct PlayerInputRequestComponent {
    Vec2 move;
    bool is_sprinting;
    bool sprint_canceled;
    bool stop_sprinting;
    bool is_player_riding;
    bool unblocked_to_stand;
    bool unblocked_to_sneak;
    bool unblocked_to_crawl;
    CanSprintResult can_sprint;
    Vec3 breathing_point;
    bool breathing_in_air;
    bool breathing_in_liquid;
    bool has_fly_intent;
    bool has_glide_intent;
    bool instabuild;
    bool may_fly;
};
BEDROCK_STATIC_ASSERT_SIZE(PlayerInputRequestComponent, 40, 40);
