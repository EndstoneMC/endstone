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

#include "bedrock/server/blob_cache/active_transfers_manager.h"

namespace ClientBlobCache::Server {
bool ActiveTransfersManager::isCacheEnabledFor(const NetworkIdentifier &client) const
{
    return transfer_tracker_map_.find(client) != transfer_tracker_map_.end();
}

ActiveTransfersManager::TransferTracker *ActiveTransfersManager::getTrackerFor(const NetworkIdentifier &client) const
{
    const auto it = transfer_tracker_map_.find(client);
    if (it == transfer_tracker_map_.end()) {
        return nullptr;
    }
    return it->second.get();
}
}  // namespace ClientBlobCache::Server
