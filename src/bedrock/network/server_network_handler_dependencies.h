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
#include <memory>
#include <string>

#include "bedrock/bedrock.h"
#include "bedrock/core/utility/non_owner_pointer.h"
#include "bedrock/events/server_telemetry_data.h"
#include "bedrock/forward.h"
#include "bedrock/server/server_graphics_settings.h"
#include "bedrock/server/server_text_settings.h"

struct ServerNetworkAllowLists {
    ServerNetworkAllowLists(AllowList &, EditorAllowList &);
    AllowList &allow_list;
    EditorAllowList &editor_allow_list;
};

class IServerNetworkHandlerImpl {
public:
    virtual ~IServerNetworkHandlerImpl() = 0;
    virtual void addClientBlobCacheStats(const ClientBlobCacheStats &) const = 0;
    virtual void collectTransferData(const ClientBlobCache::Server::ActiveTransfersManager &) const = 0;
    virtual void collectServerDataCachingOff(const std::string &, const SubChunkPos &) = 0;
    virtual void signAllMultiplayerServicesIntoSignalingService(ServerNetworkSystem &) const = 0;
    virtual void onInternetUpdate() = 0;
    virtual void onNetworkMaxPlayersChanged(std::uint32_t) = 0;
    // ...
};

struct ServerNetworkHandlerDependencies {
    std::unique_ptr<IServerNetworkHandlerImpl> interface;
    std::unique_ptr<ServerTextSettings> text_settings;
    Bedrock::NonOwnerPointer<CDNConfig> cdn_config;
    ServerGraphicsSettings graphics_settings;
    Social::Events::ServerTelemetryData server_telemetry_data;
    ServerNetworkAllowLists allow_lists;
};
BEDROCK_STATIC_ASSERT_SIZE(ServerNetworkHandlerDependencies, 192, 160);
