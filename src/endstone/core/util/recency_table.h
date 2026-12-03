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

#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <utility>
#include <vector>

namespace endstone::core {

// Approximate last-use times for the keys of a map that keeps none, so it can be trimmed least recently used first.
template <std::size_t Bits>
class RecencyTable {
public:
    void touch(std::size_t hash) noexcept
    {
        stamps_[index(hash)].store(epoch_.load(std::memory_order_relaxed), std::memory_order_relaxed);
    }

    // Keeps only the count least recently touched of keys.
    template <typename Key, typename Hash = std::hash<Key>>
    void keepOldest(std::vector<Key> &keys, std::size_t count, Hash hasher = {})
    {
        count = std::min(count, keys.size());
        const auto now = epoch_.fetch_add(1, std::memory_order_relaxed);
        std::vector<std::pair<std::uint32_t, std::size_t>> ages;
        ages.reserve(keys.size());
        for (std::size_t i = 0; i < keys.size(); ++i) {
            const auto stamp = stamps_[index(hasher(keys[i]))].load(std::memory_order_relaxed);
            ages.emplace_back(stamp > now ? 0 : now - stamp, i);
        }
        if (count > 0) {
            std::nth_element(ages.begin(), ages.begin() + static_cast<std::ptrdiff_t>(count) - 1, ages.end(),
                             [](const auto &a, const auto &b) { return a.first > b.first; });
        }
        std::vector<Key> oldest;
        oldest.reserve(count);
        for (std::size_t i = 0; i < count; ++i) {
            oldest.push_back(std::move(keys[ages[i].second]));
        }
        keys = std::move(oldest);
    }

private:
    static std::size_t index(std::size_t hash) noexcept
    {
        return static_cast<std::size_t>((static_cast<std::uint64_t>(hash) * 0x9e3779b97f4a7c15ULL) >> (64 - Bits));
    }

    std::atomic<std::uint32_t> epoch_{1};
    std::array<std::atomic<std::uint32_t>, std::size_t{1} << Bits> stamps_{};
};

}  // namespace endstone::core
