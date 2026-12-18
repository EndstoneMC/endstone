

# File identifier.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**identifier.h**](identifier_8h.md)

[Go to the documentation of this file](identifier_8h.md)


```C++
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

#include <format>
#include <functional>
#include <string>
#include <string_view>

namespace endstone {
template <typename T>
class Identifier {
public:
    static constexpr std::string_view Minecraft = "minecraft";

    Identifier(const char *s) : Identifier(std::string_view{s}) {}

    Identifier(const std::string &s) : Identifier(std::string_view{s}) {}

    Identifier(const std::string_view &identifier)
    {
        if (identifier.rfind(':') == std::string_view::npos) {
            id_ = std::format("{}:{}", Minecraft, identifier);
        }
        else {
            id_ = identifier;
        }
    }

    Identifier(const std::string_view &namespace_, const std::string_view &key)
        : id_(std::format("{}:{}", namespace_, key))
    {
    }

    [[nodiscard]] std::string_view getNamespace() const noexcept
    {
        return std::string_view{id_}.substr(0, id_.rfind(':'));
    }

    [[nodiscard]] std::string_view getKey() const noexcept { return std::string_view{id_}.substr(id_.rfind(':') + 1); }

    bool operator==(const Identifier &other) const noexcept { return id_ == other.id_; }

    bool operator!=(const Identifier &other) const noexcept { return !(*this == other); }

    operator std::string() const
    {
        if (getKey().empty()) {
            return "";
        }
        return id_;
    }

    static Identifier minecraft(const std::string_view key) { return {Minecraft, key}; }

private:
    friend struct std::hash<Identifier>;
    std::string id_;
};
}  // namespace endstone

template <typename T>
struct std::hash<endstone::Identifier<T>> {
    std::size_t operator()(const endstone::Identifier<T> &id) const noexcept
    {
        return std::hash<std::string>{}(id.id_);
    }
};

template <typename T>
struct std::formatter<endstone::Identifier<T>> : std::formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const endstone::Identifier<T> &id, FormatContext &ctx) const
    {
        return std::format_to(ctx.out(), "{}:{}", id.getNamespace(), id.getKey());
    }
};
```


