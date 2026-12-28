

# File shapeless\_recipe.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**inventory**](dir_d1e84b530b14f41e8b6f5ec1b5dee76c.md) **>** [**shapeless\_recipe.h**](shapeless__recipe_8h.md)

[Go to the documentation of this file](shapeless__recipe_8h.md)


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
#include "endstone/inventory/crafting_recipe.h"
#include "endstone/inventory/recipe_choice.h"
#include "endstone/util/pointers.h"

namespace endstone {
class ShapelessRecipe : public CraftingRecipe {
public:
    ShapelessRecipe(RecipeId id, ItemStack result) : CraftingRecipe(std::move(id), std::move(result)) {}

    ShapelessRecipe &addIngredient(NotNull<RecipeChoice> ingredient)
    {
        Preconditions::checkArgument(choice_list_.size() < 9, "Shapeless recipes cannot have more than 9 ingredients");
        choice_list_.push_back(std::move(ingredient));
        return *this;
    }

    [[nodiscard]] std::vector<NotNull<RecipeChoice>> getChoiceList() const { return choice_list_; }

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(ShapelessRecipe); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(ShapelessRecipe) || CraftingRecipe::isInstanceOf(target);
    }

private:
    std::vector<NotNull<RecipeChoice>> choice_list_;
};
}  // namespace endstone
```


