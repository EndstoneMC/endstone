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

#include "bedrock/network/network_identifier.h"

#ifndef _WIN32
#include <arpa/inet.h>
#endif

#include <cstring>
#include <functional>
#include <string>

unsigned long RakNet::RakNetGUID::ToUint32(const RakNetGUID &g)
{
    return static_cast<unsigned long>(g.g >> 32) ^ static_cast<unsigned long>(g.g & 0xFFFFFFFF);
}

std::string NetworkIdentifier::getAddress() const
{
    char buffer[INET6_ADDRSTRLEN + 1] = {};
    if (type == Type::Address) {
        if (!inet_ntop(sock.addr4.sin_family, &(sock.addr4.sin_addr), buffer, INET_ADDRSTRLEN + 1)) {
            return "0.0.0.0";
        }
    }
    else if (type == Type::Address6) {
        if (!inet_ntop(sock.addr6.sin6_family, &(sock.addr6.sin6_addr), buffer, INET6_ADDRSTRLEN + 1)) {
            return "::";
        }
    }
    return buffer;
}

std::uint16_t NetworkIdentifier::getPort() const
{
    if (type == Type::Address || type == Type::Address6) {
        return ntohs(sock.addr4.sin_port);
    }
    return 0;
}

NetworkIdentifier::Type NetworkIdentifier::getType() const
{
    return type;
}

bool NetworkIdentifier::operator==(const NetworkIdentifier &other) const
{
    return type == other.type && equalsTypeData(other);
}

bool NetworkIdentifier::operator!=(const NetworkIdentifier &other) const
{
    return !(*this == other);
}

bool NetworkIdentifier::equalsTypeData(const NetworkIdentifier &other) const
{
    switch (type) {
    case Type::RakNet:
        return guid.g == other.guid.g;
    case Type::Address:
        return sock.addr4.sin_port == other.sock.addr4.sin_port &&
               sock.addr4.sin_addr.s_addr == other.sock.addr4.sin_addr.s_addr;
    case Type::Address6:
        return sock.addr6.sin6_port == other.sock.addr6.sin6_port &&
               std::memcmp(sock.addr6.sin6_addr.s6_addr, other.sock.addr6.sin6_addr.s6_addr,
                           sizeof(sock.addr6.sin6_addr.s6_addr)) == 0;
    case Type::NetherNet:
        return nether_net_id == other.nether_net_id;
    case Type::Invalid:
        return other.type == Type::Invalid;
    default:
        return false;
    }
}

std::size_t NetworkIdentifier::getHash() const
{
    switch (type) {
    case Type::RakNet:
        return RakNet::RakNetGUID::ToUint32(guid);
    case Type::Address: {
        std::size_t seed = 0;
        seed ^= std::hash<std::uint16_t>{}(sock.addr4.sin_port) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        seed ^= std::hash<std::uint32_t>{}(sock.addr4.sin_addr.s_addr) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        return seed;
    }
    case Type::Address6: {
        std::uint32_t words[4];
        std::memcpy(words, sock.addr6.sin6_addr.s6_addr, sizeof(words));
        std::size_t seed = 0;
        seed ^= std::hash<std::uint16_t>{}(sock.addr6.sin6_port) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        for (const auto word : words) {
            seed ^= std::hash<std::uint32_t>{}(word) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
        return seed;
    }
    case Type::NetherNet:
        return std::hash<NetherNet::NetworkID>{}(nether_net_id);
    default:
        return 0;
    }
}
