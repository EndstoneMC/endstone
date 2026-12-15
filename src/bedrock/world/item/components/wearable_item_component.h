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

#include "bedrock/core/string/string_hash.h"
#include "bedrock/core/utility/pub_sub/subscription.h"

class ComponentItem;

class ItemComponent {
public:
    virtual ~ItemComponent() = 0;

protected:
    ComponentItem *owner_;
};

class WearableItemComponent : public ItemComponent {
public:
    [[nodiscard]] bool hidesPlayerLocation() const;
    static const HashedString &getIdentifier();

private:
    std::int32_t equipment_slot_;
    int protection_;
    bool hides_player_location_;
    Bedrock::PubSub::Subscription on_use_subscription_;
};
