

# File recipe\_choice.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**inventory**](dir_d1e84b530b14f41e8b6f5ec1b5dee76c.md) **>** [**recipe\_choice.h**](recipe__choice_8h.md)

[Go to the documentation of this file](recipe__choice_8h.md)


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

#include <utility>
#include <vector>

#include "endstone/check.h"
#include "endstone/inventory/item_stack.h"
#include "endstone/object.h"

namespace endstone {
class RecipeChoice : public Object {
public:
    class ItemTypeChoice;
    class ExactChoice;
    class PredicateChoice;

    [[nodiscard]] virtual bool test(const ItemStack &item) const = 0;

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(RecipeChoice); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(RecipeChoice) || target == typeid(Object);
    }
};

class RecipeChoice::ItemTypeChoice : public RecipeChoice {
public:
    explicit ItemTypeChoice(std::vector<ItemTypeId> item_types) : item_types_(std::move(item_types))
    {
        Preconditions::checkArgument(!item_types_.empty(), "Must have at least one choice");
        for (const auto &item_type : item_types_) {
            Preconditions::checkArgument(item_type != ItemType::Air, "Cannot have empty/air choice");
        }
    }

    [[nodiscard]] std::vector<ItemTypeId> getItemTypes() const { return item_types_; }

    [[nodiscard]] bool test(const ItemStack &item) const override { return item.impl_->matchesItemType(item_types_); }

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(ItemTypeChoice); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(ItemTypeChoice) || RecipeChoice::isInstanceOf(target);
    }

private:
    std::vector<ItemTypeId> item_types_;
};

class RecipeChoice::ExactChoice : public RecipeChoice {
public:
    explicit ExactChoice(std::vector<ItemStack> choices) : choices_(std::move(choices))
    {
        Preconditions::checkArgument(!choices_.empty(), "Must have at least one choice");
        for (const auto &choice : choices_) {
            Preconditions::checkArgument(choice.getType() != ItemType::Air, "Cannot have empty/air choice");
        }
    }

    [[nodiscard]] std::vector<ItemStack> getChoices() const { return choices_; }

    [[nodiscard]] bool test(const ItemStack &item) const override { return item.impl_->matchesItem(choices_); }

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(ExactChoice); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(ExactChoice) || RecipeChoice::isInstanceOf(target);
    }

private:
    std::vector<ItemStack> choices_;
};

class RecipeChoice::PredicateChoice : public RecipeChoice {
public:
    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(PredicateChoice); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(PredicateChoice) || RecipeChoice::isInstanceOf(target);
    }
};
}  // namespace endstone
```


