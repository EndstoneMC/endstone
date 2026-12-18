#include "bedrock/world/level/map_data_manager.h"

#include "endstone/core/event/event_factory.h"
#include "endstone/core/map/map_view.h"
#include "endstone/core/server.h"
#include "endstone/event/server/map_initialize_event.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneEventFactory;

MapItemSavedData *MapDataManager::_publishMapData(const ActorUniqueID &uuid,
                                                  std::unique_ptr<MapItemSavedData> loaded_map)
{
    auto *map_data = ENDSTONE_HOOK_CALL_ORIGINAL(&MapDataManager::_publishMapData, this, uuid, std::move(loaded_map));
    if (map_data) {
        auto &server = endstone::core::EndstoneServer::getInstance();
        server.getProcessQueue().enqueue([&server, id = uuid.raw_id]() {
            if (const auto map = server.getMap(id)) {
                EndstoneEventFactory::call<endstone::MapInitializeEvent>(map.value());
            }
        });
    }
    return map_data;
}
