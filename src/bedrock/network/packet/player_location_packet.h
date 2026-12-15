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

#include <cstdint>
#include <variant>

#include "bedrock/bedrock.h"
#include "bedrock/core/math/vec3.h"
#include "bedrock/network/packet.h"
#include "bedrock/world/actor/actor_unique_id.h"

struct PlayerLocationPacketPayload {
    enum class Type : std::int32_t {
        PLAYER_LOCATION_COORDINATES = 0,
        PLAYER_LOCATION_HIDE = 1,
    };
    struct CoordinatesLocation {
        Type type;
        Vec3 pos;
    };
    struct HiddenLocation {
        Type type;
    };
    ActorUniqueID id;
    std::variant<CoordinatesLocation, HiddenLocation> location;
};

class PlayerLocationPacket : public Packet {
public:
    static constexpr bool SHARE_WITH_HANDLER = false;
    PlayerLocationPacketPayload payload;
    SerializationMode serialization_mode;
};
BEDROCK_STATIC_ASSERT_SIZE(PlayerLocationPacket, 88, 88);
