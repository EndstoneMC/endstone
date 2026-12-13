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

#include "bedrock/server/allow_list.h"

bool AllowList::isEnabled()
{
    return is_enabled_;
}

bool AllowList::isIgnoringPlayerLimit(const mce::UUID &uuid, std::string_view xuid) const
{
    for (const auto &entry : entries_) {
        if (((uuid != mce::UUID::EMPTY && entry.uuid == uuid) || (!xuid.empty() && entry.xuid == xuid)) &&
            entry.ignores_player_limit) {
            return true;
        }
    }
    return false;
}
