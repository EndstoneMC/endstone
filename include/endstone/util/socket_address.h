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
#include <cstddef>
#include <cstdint>
#include <format>
#include <functional>
#include <string>
#include <utility>

namespace endstone {

/**
 * @brief Represents an IP Socket Address (hostname + port number).
 */
class SocketAddress {
public:
    SocketAddress() = default;
    SocketAddress(std::string hostname, std::uint32_t port) : hostname_(std::move(hostname)), port_(port) {}

    /**
     * Gets the hostname.
     *
     * @return The hostname of this socket address
     */
    [[nodiscard]] const std::string &getHostname() const { return hostname_; }

    /**
     * Gets the port number.
     *
     * @return The port number of this socket address
     */
    [[nodiscard]] std::uint32_t getPort() const { return port_; }

    bool operator==(const SocketAddress &other) const = default;

private:
    std::string hostname_;
    std::uint32_t port_ = 0;
};

}  // namespace endstone

template <>
struct std::hash<endstone::SocketAddress> {
    std::size_t operator()(const endstone::SocketAddress &address) const noexcept
    {
        std::size_t seed = std::hash<std::string>{}(address.getHostname());
        seed ^= std::hash<std::uint32_t>{}(address.getPort()) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        return seed;
    }
};

template <>
struct std::formatter<endstone::SocketAddress> : std::formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const endstone::SocketAddress &address, FormatContext &ctx) const
    {
        return std::format_to(ctx.out(), "{}:{}", address.getHostname(), address.getPort());
    }
};
