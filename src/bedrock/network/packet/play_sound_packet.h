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
#include <optional>
#include <string>

#include "bedrock/audio/server_sound_handle.h"
#include "bedrock/core/math/vec3.h"
#include "bedrock/network/network_block_position.h"
#include "bedrock/network/packet.h"
#include "bedrock/world/actor/actor_runtime_id.h"

struct SoundAttachOptions {
    ActorRuntimeID attach_to_id;
};
BEDROCK_STATIC_ASSERT_SIZE(SoundAttachOptions, 8, 8);

struct PlaySoundPacketPayload {
    PlaySoundPacketPayload();
    PlaySoundPacketPayload(std::string name, const Vec3 &pos, float volume, float pitch, std::int32_t loop_count,
                           std::optional<ServerSoundHandle> server_sound_handle, bool bypass_listener_range_check,
                           std::optional<float> playback_position_seconds,
                           std::optional<SoundAttachOptions> attach_options);

    std::string name;
    NetworkBlockPosition pos;
    float volume;
    float pitch;
    std::int32_t loop_count;
    std::optional<ServerSoundHandle> server_sound_handle;
    bool bypass_listener_range_check;
    std::optional<float> playback_position_seconds;
    std::optional<float> start_delay_seconds;
    std::optional<SoundAttachOptions> attach_options;
};
BEDROCK_STATIC_ASSERT_SIZE(PlaySoundPacketPayload, 112, 104);

class PlaySoundPacket : public Packet {
public:
    static constexpr bool SHARE_WITH_HANDLER = false;

    PlaySoundPacket();
    PlaySoundPacket(PlaySoundPacketPayload payload);

    PlaySoundPacketPayload payload;
    SerializationMode serialization_mode;
};
BEDROCK_STATIC_ASSERT_SIZE(PlaySoundPacket, 168, 160);
