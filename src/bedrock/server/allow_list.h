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

#include <functional>
#include <string_view>
#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/deps/json/value.h"
#include "bedrock/platform/uuid.h"
#include "bedrock/server/allow_list_entry.h"
#include "bedrock/server/json_serializable.h"

class AllowList : public IJsonSerializable {
public:
    bool isEnabled();
    [[nodiscard]] Json::Value serialize() const override = 0;
    void deserialize(const Json::Value &root) override = 0;
    [[nodiscard]] bool isIgnoringPlayerLimit(const mce::UUID &uuid, std::string_view xuid) const;

private:
    std::vector<AllowListEntry> entries_;
    std::function<void()> sync_callback_;
    bool is_enabled_;
};
BEDROCK_STATIC_ASSERT_SIZE(AllowList, 104, 96);
