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

#include "bedrock/deps/nethernet/network_id.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <type_traits>
#include <variant>

namespace NetherNet {

std::string NetworkID::toString() const
{
    using Base = std::variant<std::monostate, P2P::NetworkID, Realms::NetworkID>;
    const auto &id = static_cast<const Base &>(*this);
    if (const auto *p2p = std::get_if<P2P::NetworkID>(&id)) {
        return std::to_string(p2p->value);
    }
    if (const auto *realms = std::get_if<Realms::NetworkID>(&id)) {
        return realms->value.asString();
    }
    return "";
}

std::size_t NetworkID::getHash() const
{
    using Base = std::variant<std::monostate, P2P::NetworkID, Realms::NetworkID>;
    return std::visit(
        []<typename T>(const T &id) -> std::size_t {
            if constexpr (std::is_same_v<T, P2P::NetworkID>) {
                return std::hash<std::uint64_t>{}(id.value);
            }
            else if constexpr (std::is_same_v<T, Realms::NetworkID>) {
                return std::hash<mce::UUID>{}(id.value);
            }
            else {
                return 0;
            }
        },
        static_cast<const Base &>(*this));
}

}  // namespace NetherNet
