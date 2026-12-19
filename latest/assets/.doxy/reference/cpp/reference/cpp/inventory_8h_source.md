

# File inventory.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**inventory**](dir_d1e84b530b14f41e8b6f5ec1b5dee76c.md) **>** [**inventory.h**](inventory_8h.md)

[Go to the documentation of this file](inventory_8h.md)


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

#include <optional>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "endstone/identifier.h"
#include "endstone/util/result.h"

namespace endstone {
class ItemStack;
class ItemType;
class Inventory {
public:
    virtual ~Inventory() = default;
    [[nodiscard]] virtual int getSize() const = 0;

    [[nodiscard]] virtual int getMaxStackSize() const = 0;

    [[nodiscard]] virtual std::optional<ItemStack> getItem(int index) const = 0;

    virtual void setItem(int index, std::optional<ItemStack> item) = 0;

    virtual std::unordered_map<int, ItemStack> addItem(std::vector<ItemStack> items) = 0;

    virtual std::unordered_map<int, ItemStack> removeItem(std::vector<ItemStack> items) = 0;

    template <typename... Args, typename T = ItemStack,
              typename = std::enable_if_t<(std::is_convertible_v<Args, T> && ...)>>
    auto addItem(Args &&...items)
    {
        return addItem(std::vector<T>{std::forward<Args>(items)...});
    }

    template <typename... Args, typename T = ItemStack,
              typename = std::enable_if_t<(std::is_convertible_v<Args, T> && ...)>>
    auto removeItem(Args &&...items)
    {
        return removeItem(std::vector<T>{std::forward<Args>(items)...});
    }

    [[nodiscard]] virtual std::vector<std::optional<ItemStack>> getContents() const = 0;

    virtual void setContents(std::vector<std::optional<ItemStack>> items) = 0;

    [[nodiscard]] virtual bool contains(Identifier<ItemType> type) const = 0;

    [[nodiscard]] virtual bool contains(const ItemStack &item) const = 0;

    [[nodiscard]] virtual bool contains(const ItemStack &item, int amount) const = 0;

    [[nodiscard]] virtual bool containsAtLeast(Identifier<ItemType> type, int amount) const = 0;

    [[nodiscard]] virtual bool containsAtLeast(const ItemStack &item, int amount) const = 0;

    [[nodiscard]] virtual std::unordered_map<int, ItemStack> all(Identifier<ItemType> type) const = 0;

    [[nodiscard]] virtual std::unordered_map<int, ItemStack> all(const ItemStack &item) const = 0;

    [[nodiscard]] virtual int first(Identifier<ItemType> type) const = 0;

    [[nodiscard]] virtual int first(const ItemStack &item) const = 0;

    [[nodiscard]] virtual int firstEmpty() const = 0;

    [[nodiscard]] virtual bool isEmpty() const = 0;

    virtual void remove(Identifier<ItemType> type) = 0;

    virtual void remove(const ItemStack &item) = 0;

    virtual void clear(int index) = 0;

    virtual void clear() = 0;
};
}  // namespace endstone
```


