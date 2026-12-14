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

#include <unordered_map>

#include "endstone/registry.h"
#include "endstone/server.h"
#include "endstone/util/pointers.h"

namespace endstone::core {
template <typename E, typename M>
class EndstoneRegistry final : public Registry<E> {
public:
    using MinecraftToEndstoneFunc = std::function<NotNull<E>(const std::string &, const M &)>;

    explicit EndstoneRegistry(MinecraftToEndstoneFunc minecraft_to_endstone)
        : minecraft_to_endstone_(minecraft_to_endstone)
    {
    }

    Nullable<E> get(Identifier<E> id) const noexcept override
    {
        auto it = cache_.find(id);
        if (it != cache_.end()) {
            return it->second;
        }

        const auto *minecraft = getMinecraft(id);
        if (minecraft == nullptr) {
            return nullptr;
        }
        return cache_.emplace(id, minecraft_to_endstone_(id, *minecraft)).first->second;
    }

    void forEach(std::function<bool(const E &)> func) const override
    {
        for (const auto &identifier : identifiers()) {
            if (!func(*this->getOrThrow(identifier))) {
                break;
            }
        }
    }

    [[nodiscard]] std::vector<Identifier<E>> identifiers() const;
    static NotNull<Registry<E>> create();

private:
    [[nodiscard]] const M *getMinecraft(Identifier<E> id) const;

    mutable std::unordered_map<std::string, NotNull<E>> cache_;
    MinecraftToEndstoneFunc minecraft_to_endstone_;
};

}  // namespace endstone::core
