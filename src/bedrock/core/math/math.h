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

#include <cmath>
#include <cstddef>
#include <functional>

namespace mce {
class Math {
public:
    static float wrapDegrees(float x)
    {
        x = std::fmod(x + 180.0F, 360.0F);
        if (x < 0.0F) {
            x += 360.0F;
        }
        return x - 180.0F;
    }

    template <typename T>
    static std::size_t hash_accumulate(std::size_t hash, const T &to_hash)
    {
        return hash ^ (std::hash<T>{}(to_hash) + 0x9e3779b9 + (hash << 6) + (hash >> 2));
    }

    template <typename... Ts>
    static std::size_t hash_combine(const Ts &...objects)
    {
        std::size_t hash = 0;
        ((hash = hash_accumulate(hash, objects)), ...);
        return hash;
    }
};
}  // namespace mce
