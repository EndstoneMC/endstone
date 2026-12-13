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

#include <utility>

#include "bedrock/network/packet.h"
#include "bedrock/network/packet/cerealize/core/serialization_mode.h"
#include "bedrock/world/actor/actor_runtime_id.h"

struct EmotePacketPayload {
    enum class Flags : uint8_t {
        SERVER_SIDE = 1,
        MUTE_EMOTE_CHAT = 2,
    };

    ActorRuntimeID runtime_id;  // +0
    std::string piece_id;       // +8
    uint32_t emote_ticks;       // +40
    std::string xuid;           // +48
    std::string platform_id;    // +80
    uint8_t flags;              // +112
};
BEDROCK_STATIC_ASSERT_SIZE(EmotePacketPayload, 120, 96);

class EmotePacket : public Packet {
public:
    using Flags = EmotePacketPayload::Flags;

    EmotePacket();
    EmotePacket(ActorRuntimeID, const std::string &, uint32_t, const std::string &, const std::string &);
    void setServerSide();
    [[nodiscard]] bool isServerSide() const { return (payload.flags & std::to_underlying(Flags::SERVER_SIDE)) != 0; }
    void setEmoteChatMute();
    [[nodiscard]] bool isEmoteChatMuted() const
    {
        return (payload.flags & std::to_underlying(Flags::MUTE_EMOTE_CHAT)) != 0;
    }

    EmotePacketPayload payload;                                                        // +48
    SerializationMode serialization_mode{SerializationMode::SideBySide_LogOnMismatch};  // +168
};
BEDROCK_STATIC_ASSERT_SIZE(EmotePacket, 176, 152);
