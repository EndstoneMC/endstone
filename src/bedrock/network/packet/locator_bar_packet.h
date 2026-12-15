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
#include "bedrock/network/packet.h"
#include "bedrock/world/server_waypoint.h"
#include "bedrock/world/server_waypoint_group.h"
#include "bedrock/world/waypoint_group.h"

struct LocatorBarWaypointPayload {
    ServerWaypoint::Payload payload;
    WaypointGroup::WaypointHandle handle;
    ServerWaypointGroup::Action action;
};

struct LocatorBarPacketPayload {
    std::vector<LocatorBarWaypointPayload> waypoints;
};

class LocatorBarPacket : public Packet {
public:
    static constexpr bool SHARE_WITH_HANDLER = false;
    LocatorBarPacketPayload payload;
    SerializationMode serialization_mode;
};
BEDROCK_STATIC_ASSERT_SIZE(LocatorBarWaypointPayload, 152, 144);
BEDROCK_STATIC_ASSERT_SIZE(LocatorBarPacket, 80, 80);
