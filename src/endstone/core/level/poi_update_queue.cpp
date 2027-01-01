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

#include "endstone/core/level/poi_update_queue.h"

#ifdef __linux__
#include "bedrock/world/level/dimension/dimension.h"
#include "bedrock/world/level/level.h"
#include "bedrock/world/level/poi/poi_manager.h"
#include "endstone/core/logger_factory.h"

namespace endstone::core {

PoiUpdateQueue &PoiUpdateQueue::getInstance()
{
    static PoiUpdateQueue queue;
    return queue;
}

void PoiUpdateQueue::submit(Update update)
{
    try {
        add(std::move(update));
    }
    catch (...) {
        LoggerFactory::getLogger("Endstone").error("Could not queue a POI update.");
    }
}

bool PoiUpdateQueue::applyAll(::Level &level)
{
    if (!isServerThread()) {
        return false;
    }
    try {
        return drain([&level](Update &update) {
            const auto owner = update.dimension.lock();
            if (!owner) {
                return;
            }
            const auto current = level.getDimension(owner->getDimensionId()).unwrap();
            if (!current || &*current != owner.get()) {
                return;
            }
            auto *manager = current->getPoiManager();
            if (!manager) {
                return;
            }
            if (const auto *change = std::get_if<Change>(&update.edit)) {
                if (change->old_type) {
                    manager->remove(change->pos);
                }
                if (change->new_type) {
                    manager->add(change->pos, *change->new_type);
                }
                return;
            }
            auto &column = std::get<Replacement>(update.edit);
            auto &storage = manager->getStorage();
            if (auto *section = storage.find(column.origin)) {
                try {
                    section->clear();
                }
                catch (...) {
                    // The dirty callback can throw after the section is empty.
                    column.mark_empty = true;
                    throw;
                }
            }
            // An empty scan still creates the section and marks its region dirty.
            if (column.mark_empty && column.points.empty()) {
                manager->remove(column.origin);
            }
            for (const auto &point : column.points) {
                manager->add(point.pos, point.type);
            }
        });
    }
    catch (...) {
        LoggerFactory::getLogger("Endstone").error("Could not apply POI updates. Pending updates will be retried.");
        return false;
    }
}

}  // namespace endstone::core
#endif
