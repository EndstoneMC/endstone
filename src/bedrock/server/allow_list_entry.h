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

#include <string>

#include "bedrock/bedrock.h"
#include "bedrock/deps/json/value.h"
#include "bedrock/platform/uuid.h"
#include "bedrock/server/json_serializable.h"

class AllowListEntry : public IJsonSerializable {
public:
    [[nodiscard]] Json::Value serialize() const override = 0;
    void deserialize(const Json::Value &root) override = 0;

    std::string name;
    mce::UUID uuid;
    std::string xuid;
    std::string psn_id;
    std::string nsa_id;
    bool ignores_player_limit;
};
BEDROCK_STATIC_ASSERT_SIZE(AllowListEntry, 160, 128);
