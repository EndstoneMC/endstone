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

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <netinet/in.h>
#include <sys/socket.h>
#endif

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

#include "bedrock/bedrock.h"
#include "bedrock/common_types.h"
#include "bedrock/deps/nethernet/network_id.h"

namespace RakNet {
struct RakNetGUID {
    static unsigned long ToUint32(const RakNetGUID &g);
    std::uint64_t g;
    std::uint16_t system_index;
};
}  // namespace RakNet

class NetworkIdentifier {
public:
    // Endstone: private -> public
    enum class Type {
        RakNet = 0,
        Address = 1,
        Address6 = 2,
        NetherNet = 3,
        Invalid = 4,
    };

    NetherNet::NetworkID nether_net_id;  //
    RakNet::RakNetGUID guid;             //
    union {                              //
        sockaddr_storage sa_stor;        //
        sockaddr_in6 addr6;              //
        sockaddr_in addr4;               //
    } sock;                              //
    Type type;                           // +176

    [[nodiscard]] std::string getAddress() const;
    [[nodiscard]] std::uint16_t getPort() const;
    [[nodiscard]] Type getType() const;
    bool operator==(const NetworkIdentifier &other) const;
    bool operator!=(const NetworkIdentifier &other) const;
    [[nodiscard]] bool equalsTypeData(const NetworkIdentifier &other) const;
    [[nodiscard]] std::size_t getHash() const;
};
static_assert(sizeof(NetworkIdentifier) == 176);

template <>
struct std::hash<NetworkIdentifier> {
    std::size_t operator()(const NetworkIdentifier &id) const noexcept { return id.getHash(); }
};

struct NetworkIdentifierWithSubId {
    NetworkIdentifier id;
    SubClientId sub_client_id;
};
