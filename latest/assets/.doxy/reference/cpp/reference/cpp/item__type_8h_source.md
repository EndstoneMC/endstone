

# File item\_type.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**inventory**](dir_d1e84b530b14f41e8b6f5ec1b5dee76c.md) **>** [**item\_type.h**](item__type_8h.md)

[Go to the documentation of this file](item__type_8h.md)


```C++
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

#include "endstone/registry.h"

namespace endstone {
class ItemStack;
using ItemTypeId = Identifier<ItemType>;
class ItemType : public Registry<ItemType>::Type {
public:
    static inline const auto Air = ItemTypeId::minecraft("air");

    ENDSTONE_REGISTRY_TYPE(ItemType)

    
    [[nodiscard]] std::string getTranslationKey() const override = 0;

    [[nodiscard]] virtual std::string getTranslationKey(int data) const = 0;

    [[nodiscard]] virtual int getMaxStackSize() const = 0;

    [[nodiscard]] virtual int getMaxDurability() const = 0;

    [[nodiscard]] virtual ItemStack createItemStack() const = 0;

    [[nodiscard]] virtual ItemStack createItemStack(int amount) const = 0;
};
}  // namespace endstone
```


