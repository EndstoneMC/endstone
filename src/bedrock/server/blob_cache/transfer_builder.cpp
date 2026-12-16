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

#include "bedrock/server/blob_cache/transfer_builder.h"

#include <utility>

#include "bedrock/server/blob_cache/active_transfers_manager.h"

namespace ClientBlobCache::Server {
TransferBuilder::TransferBuilder(ActiveTransfersManager &cache, const NetworkIdentifier &client)
    : transfer_{&cache, client, {}}
{
}

TransferBuilder::~TransferBuilder()
{
    if (!transfer_.cache_ || transfer_.ids_waiting_for_ack_.empty()) {
        return;
    }
    if (auto *tracker = transfer_.cache_->getTrackerFor(transfer_.owner_)) {
        tracker->transfers_.emplace_back(std::move(transfer_));
    }
}
}  // namespace ClientBlobCache::Server
