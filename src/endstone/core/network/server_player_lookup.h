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

#include <array>
#include <unordered_map>

#include "bedrock/common_types.h"
#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/network/network_identifier.h"
#include "bedrock/shared_constants.h"

class ServerPlayer;

namespace endstone::core {

class ServerPlayerLookup {
public:
    [[nodiscard]] ServerPlayer *find(const NetworkIdentifier &id, SubClientId sub_id) const;
    void store(const NetworkIdentifier &id, SubClientId sub_id, ServerPlayer &player);

private:
    std::unordered_map<NetworkIdentifier, std::array<WeakEntityRef, SharedConstants::NetworkMaxSubClients>> players_;
};

}  // namespace endstone::core
