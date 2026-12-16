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

#include "bedrock/bedrock.h"
#include "bedrock/forward.h"
#include "bedrock/network/network_identifier.h"

namespace ClientBlobCache::Server {
class ActiveTransfer {
public:  // Endstone: private -> public
    ActiveTransfersManager *cache_;
    NetworkIdentifier owner_;
    std::unordered_map<std::uint64_t, std::shared_ptr<Blob>> ids_waiting_for_ack_;
};
BEDROCK_STATIC_ASSERT_SIZE(ActiveTransfer, 248, 224);
}  // namespace ClientBlobCache::Server
