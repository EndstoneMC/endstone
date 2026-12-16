

# File handler\_list.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**event**](dir_f1d783c0ad83ee143d16e768ebca51c8.md) **>** [**handler\_list.h**](handler__list_8h.md)

[Go to the documentation of this file](handler__list_8h.md)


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

#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

#include "endstone/event/event_handler.h"
#include "endstone/event/event_priority.h"
#include "endstone/util/pointers.h"

namespace endstone {

class HandlerList {
public:
    explicit HandlerList(std::string event) : event_(std::move(event))
    {
        for (const auto priority : {EventPriority::Lowest, EventPriority::Low, EventPriority::Normal,
                                    EventPriority::High, EventPriority::Highest, EventPriority::Monitor}) {
            handlerslots_.emplace(priority, std::vector<std::shared_ptr<EventHandler>>{});
        }
    }

    bool registerHandler(const std::shared_ptr<EventHandler> &handler)
    {
        if (handler->getEventType() != event_) {
            return false;
        }

        std::shared_ptr<const std::vector<std::shared_ptr<EventHandler>>> baked;
        std::lock_guard lock(mtx_);
        baked = std::move(handlers_);
        handlerslots_.at(handler->getPriority()).push_back(handler);
        return true;
    }

    void registerAll(const std::vector<std::shared_ptr<EventHandler>> &handlers)
    {
        for (const auto &handler : handlers) {
            registerHandler(handler);
        }
    }

    [[nodiscard]] std::vector<std::shared_ptr<EventHandler>> unregister(const EventHandler &handler)
    {
        std::vector<std::shared_ptr<EventHandler>> removed;
        std::shared_ptr<const std::vector<std::shared_ptr<EventHandler>>> baked;
        std::lock_guard lock(mtx_);
        auto &list = handlerslots_.at(handler.getPriority());
        for (auto i = list.begin(); i != list.end(); ++i) {
            if (i->get() == &handler) {
                removed.push_back(std::move(*i));
                list.erase(i);
                baked = std::move(handlers_);
                break;
            }
        }
        return removed;
    }

    [[nodiscard]] std::vector<std::shared_ptr<EventHandler>> unregister(const NotNull<Plugin> &plugin)
    {
        std::vector<std::shared_ptr<EventHandler>> removed;
        std::shared_ptr<const std::vector<std::shared_ptr<EventHandler>>> baked;
        std::lock_guard lock(mtx_);
        for (auto &[priority, list] : handlerslots_) {
            for (auto i = list.begin(); i != list.end();) {
                if ((*i)->plugin_.get() == plugin) {
                    removed.push_back(std::move(*i));
                    i = list.erase(i);
                }
                else {
                    ++i;
                }
            }
        }
        if (!removed.empty()) {
            baked = std::move(handlers_);
        }
        return removed;
    }

    void bake() const
    {
        std::lock_guard lock(mtx_);
        bakeLocked();
    }

    [[nodiscard]] NotNull<const std::vector<std::shared_ptr<EventHandler>>> getRegisteredListeners() const
    {
        std::lock_guard lock(mtx_);
        bakeLocked();
        return handlers_;
    }

    [[nodiscard]] bool hasListeners() const
    {
        std::lock_guard lock(mtx_);
        for (const auto &[priority, list] : handlerslots_) {
            if (!list.empty()) {
                return true;
            }
        }
        return false;
    }

private:
    void bakeLocked() const
    {
        if (handlers_) {
            return;
        }
        std::vector<std::shared_ptr<EventHandler>> entries;
        for (const auto &[priority, list] : handlerslots_) {
            entries.insert(entries.end(), list.begin(), list.end());
        }
        handlers_ = std::make_shared<const std::vector<std::shared_ptr<EventHandler>>>(std::move(entries));
    }

    mutable std::mutex mtx_;
    mutable std::shared_ptr<const std::vector<std::shared_ptr<EventHandler>>> handlers_;
    std::map<EventPriority, std::vector<std::shared_ptr<EventHandler>>> handlerslots_;
    std::string event_;
};

}  // namespace endstone
```


