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
#include <list>
#include <memory>
#include <mutex>
#include <optional>
#include <utility>
#include <variant>
#include <vector>

#include "bedrock/world/level/block_pos.h"

class Dimension;
class Level;

namespace endstone::core {

class PoiUpdateQueue {
public:
    struct Change {
        ::BlockPos pos;
        std::optional<std::uint16_t> old_type;
        std::optional<std::uint16_t> new_type;
    };

    struct Point {
        ::BlockPos pos;
        std::uint16_t type;
    };

    struct Replacement {
        ::BlockPos origin;
        bool mark_empty = false;
        std::vector<Point> points;

        template <typename Lookup>
        void scan(::BlockPos base, Lookup &&lookup)
        {
            mark_empty = true;
            // BDS visits X, Y, Z but stores Y in the low bits.
            for (int x = 0; x < 16; ++x) {
                for (int y = 0; y < 16; ++y) {
                    for (int z = 0; z < 16; ++z) {
                        const auto index = static_cast<std::uint16_t>((x << 8) | (z << 4) | y);
                        if (const auto type = lookup(index)) {
                            points.push_back({base + ::BlockPos{x, y, z}, *type});
                        }
                    }
                }
            }
        }
    };

    struct Update {
        std::weak_ptr<const ::Dimension> dimension;
        std::variant<Change, Replacement> edit;
    };

    static PoiUpdateQueue &getInstance();
    static void bindServerThread() { server_thread_ = true; }
    [[nodiscard]] static bool isServerThread() { return server_thread_; }

    bool applyAll(::Level &level);
    void submit(Update update);
    [[nodiscard]] bool isApplying() const { return applying_; }

    void add(Update update)
    {
        const std::lock_guard lock(mutex_);
        updates_.push_back(std::move(update));
    }

    // Only the server thread consumes updates.
    template <typename Apply>
    bool drain(Apply &&apply)
    {
        if (applying_) {
            return false;
        }
        std::list<Update> batch;
        {
            const std::lock_guard lock(mutex_);
            if (updates_.empty()) {
                return true;
            }
            batch.swap(updates_);
        }
        applying_ = true;
        try {
            while (!batch.empty()) {
                apply(batch.front());
                batch.pop_front();
            }
        }
        catch (...) {
            applying_ = false;
            const std::lock_guard lock(mutex_);
            updates_.splice(updates_.begin(), batch);
            throw;
        }
        applying_ = false;
        return true;
    }

private:
    inline static thread_local bool server_thread_ = false;
    bool applying_ = false;
    std::mutex mutex_;
    std::list<Update> updates_;
};

}  // namespace endstone::core
