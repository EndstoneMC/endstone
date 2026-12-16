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
#include <memory>
#include <unordered_map>
#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/core/utility/enable_non_owner_references.h"
#include "bedrock/forward.h"
#include "bedrock/network/network_identifier.h"
#include "bedrock/server/blob_cache/active_transfer.h"

namespace ClientBlobCache::Server {
class ActiveTransfersManager : public Bedrock::EnableNonOwnerReferences {
public:
    class TransferTracker {
    public:
        TransferTracker(const NetworkIdentifier &client, ActiveTransfersManager &cache);

    public:  // Endstone: private -> public
        ActiveTransfersManager &cache_;
        const NetworkIdentifier owner_;
        std::vector<ActiveTransfer> transfers_;
        std::uint32_t max_concurrent_transfers_;
    };
    BEDROCK_STATIC_ASSERT_SIZE(TransferTracker, 216, 216);

    ~ActiveTransfersManager() override;
    [[nodiscard]] bool isCacheEnabledFor(const NetworkIdentifier &client) const;
    [[nodiscard]] TransferTracker *getTrackerFor(const NetworkIdentifier &client) const;

private:
    std::unordered_map<NetworkIdentifier, std::unique_ptr<TransferTracker>> transfer_tracker_map_;
    // ...
};
}  // namespace ClientBlobCache::Server
