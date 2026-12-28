

# File crafting\_recipe.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**inventory**](dir_d1e84b530b14f41e8b6f5ec1b5dee76c.md) **>** [**crafting\_recipe.h**](crafting__recipe_8h.md)

[Go to the documentation of this file](crafting__recipe_8h.md)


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

#include "endstone/check.h"
#include "endstone/inventory/recipe.h"

namespace endstone {
class CraftingRecipe : public Recipe {
public:
    [[nodiscard]] RecipeId getId() const { return id_; }

    [[nodiscard]] ItemStack getResult() const override { return result_; }

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(CraftingRecipe); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(CraftingRecipe) || Recipe::isInstanceOf(target);
    }

protected:
    CraftingRecipe(RecipeId id, ItemStack result) : id_(std::move(id)), result_(std::move(result))
    {
        Preconditions::checkArgument(result_.getType() != ItemType::Air, "Recipe cannot have an empty result.");
    }

private:
    RecipeId id_;
    ItemStack result_;
};
}  // namespace endstone
```


