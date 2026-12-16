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

#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <variant>

#include "bedrock/platform/uuid.h"

namespace NetherNet {
namespace P2P {
struct NetworkID {
    explicit NetworkID(std::uint64_t value) : value(value) {}
    std::uint64_t value;
    std::strong_ordering operator<=>(const NetworkID &) const = default;
};
static_assert(sizeof(NetworkID) == 8);
}  // namespace P2P

namespace Realms {
struct NetworkID {
    mce::UUID value;
    std::strong_ordering operator<=>(const NetworkID &other) const = default;
};
static_assert(sizeof(NetworkID) == 16);

}  // namespace Realms

using RAWNETWORKID = unsigned long long;

struct NetworkID : private std::variant<std::monostate, P2P::NetworkID, Realms::NetworkID> {
    NetworkID() = default;
    NetworkID(const P2P::NetworkID &id) : variant(id) {}
    std::strong_ordering operator<=>(const NetworkID &) const = default;
    [[nodiscard]] std::string toString() const;
    [[nodiscard]] std::size_t getHash() const;
};
static_assert(sizeof(NetworkID) == 24);
}  // namespace NetherNet

template <>
struct std::hash<NetherNet::NetworkID> {
    std::size_t operator()(const NetherNet::NetworkID &k) const noexcept { return k.getHash(); }
};
