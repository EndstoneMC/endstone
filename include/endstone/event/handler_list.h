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

/**
 * @brief A list of event handlers. Should be instantiated on a per-event basis.
 */
class HandlerList {
public:
    /**
     * Create a new handler list and initialize using EventPriority.
     *
     * @param event the event this list handles
     */
    explicit HandlerList(std::string event) : event_(std::move(event))
    {
        for (const auto priority : {EventPriority::Lowest, EventPriority::Low, EventPriority::Normal,
                                    EventPriority::High, EventPriority::Highest, EventPriority::Monitor}) {
            handlerslots_.emplace(priority, std::vector<std::shared_ptr<EventHandler>>{});
        }
    }

    /**
     * Register a new handler in this handler list
     *
     * @param handler handler to register
     * @return whether the handler was registered, false if it handles a different event
     */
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

    /**
     * Register a collection of new handlers in this handler list
     *
     * @param handlers handlers to register
     */
    void registerAll(const std::vector<std::shared_ptr<EventHandler>> &handlers)
    {
        for (const auto &handler : handlers) {
            registerHandler(handler);
        }
    }

    /**
     * Remove a handler from a specific order slot
     *
     * @param handler handler to remove
     * @return the handlers this list no longer holds, for the caller to release once it holds no lock
     */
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

    /**
     * Remove a specific plugin's handlers from this handler list
     *
     * @param plugin plugin to remove
     * @return the handlers this list no longer holds, for the caller to release once it holds no lock
     */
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

    /**
     * Bake the handler slots to the handler array - does nothing if not necessary
     */
    void bake() const
    {
        std::lock_guard lock(mtx_);
        bakeLocked();
    }

    /**
     * Get the baked registered handlers associated with this handler list
     *
     * @return the array of registered handlers
     */
    [[nodiscard]] NotNull<const std::vector<std::shared_ptr<EventHandler>>> getRegisteredListeners() const
    {
        std::lock_guard lock(mtx_);
        bakeLocked();
        return handlers_;
    }

    /**
     * Check whether this handler list has any handlers
     *
     * @return whether this handler list has any handlers
     */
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
