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

#include <optional>
#include <string>

#include "bedrock/network/packet.h"
#include "bedrock/network/packet/serialize/serialized_packet.h"
#include "bedrock/server/config/gathering/gatherings_configuration_join_info.h"

struct TransferPacketInfo {
    static constexpr auto PACKET_NAME = "TransferPacket";
    static constexpr auto PACKET_ID = MinecraftPacketIds::Transfer;
    static constexpr auto DEFAULT_PACKET_SERIALIZATION_MODE = SerializationMode::SideBySide_LogOnMismatch;
    static constexpr auto COMPRESSIBILITY = Compressibility::Compressible;
};

struct TransferPlayerUIOptions {
    std::optional<std::string> title_text;
    std::optional<std::string> body_text;
    std::optional<bool> title_visible;
    std::optional<bool> body_visible;
    std::optional<std::string> cancel_button_text;
    std::optional<bool> cancel_button_visible;
    std::optional<float> cancel_button_delay_seconds;
};
BEDROCK_STATIC_ASSERT_SIZE(TransferPlayerUIOptions, 144, 120);

struct TransferPacketPayload {
    TransferPacketPayload();
    TransferPacketPayload(const std::string &, int);
    TransferPacketPayload(const NetherNet::NetworkID &);
    TransferPacketPayload(bool);

    std::string destination;                                                                       // +0
    uint16_t destination_port;                                                                     // +32
    bool reload_world;                                                                             // +34
    std::optional<ServerConfiguration::GatheringsConfigurationJoinInfo> gatherings_configuration;  // +40
    std::optional<TransferPlayerUIOptions> server_transfer_settings;
};
BEDROCK_STATIC_ASSERT_SIZE(TransferPacketPayload, 448, 376);

class TransferPacket : public SerializedPayloadPacket<TransferPacketInfo, TransferPacketPayload> {
public:
    static constexpr bool SHARE_WITH_HANDLER = false;
};
BEDROCK_STATIC_ASSERT_SIZE(TransferPacket, 504, 432);
