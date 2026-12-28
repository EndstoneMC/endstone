

# File shaped\_recipe.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**inventory**](dir_d1e84b530b14f41e8b6f5ec1b5dee76c.md) **>** [**shaped\_recipe.h**](shaped__recipe_8h.md)

[Go to the documentation of this file](shaped__recipe_8h.md)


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

#include <map>
#include <string>
#include <utility>
#include <vector>

#include "endstone/check.h"
#include "endstone/inventory/crafting_recipe.h"
#include "endstone/inventory/recipe_choice.h"
#include "endstone/util/pointers.h"

namespace endstone {
class ShapedRecipe : public CraftingRecipe {
public:
    ShapedRecipe(RecipeId id, ItemStack result) : CraftingRecipe(std::move(id), std::move(result)) {}

    ShapedRecipe &shape(std::vector<std::string> rows)
    {
        Preconditions::checkArgument(!rows.empty() && rows.size() <= 3,
                                     "Crafting recipes should be 1, 2 or 3 rows, not {}", rows.size());
        for (const auto &row : rows) {
            Preconditions::checkArgument(!row.empty() && row.size() <= 3,
                                         "Crafting rows should be 1, 2, or 3 characters, not {}", row.size());
            Preconditions::checkArgument(row.size() == rows.front().size(), "Crafting recipes must be rectangular");
        }
        shape_ = std::move(rows);

        std::map<char, Nullable<RecipeChoice>> choice_map;
        for (const auto &row : shape_) {
            for (const auto key : row) {
                if (key != ' ') {
                    choice_map[key] = choice_map_[key];
                }
            }
        }
        choice_map_ = std::move(choice_map);
        return *this;
    }

    ShapedRecipe &setIngredient(char key, NotNull<RecipeChoice> ingredient)
    {
        Preconditions::checkArgument(key != ' ', "Space in recipe shape must represent no ingredient");
        Preconditions::checkArgument(choice_map_.contains(key), "Symbol does not appear in the shape: {}", key);
        choice_map_[key] = std::move(ingredient);
        return *this;
    }

    [[nodiscard]] std::vector<std::string> getShape() const { return shape_; }

    [[nodiscard]] std::map<char, Nullable<RecipeChoice>> getChoiceMap() const { return choice_map_; }

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(ShapedRecipe); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(ShapedRecipe) || CraftingRecipe::isInstanceOf(target);
    }

private:
    std::vector<std::string> shape_;
    std::map<char, Nullable<RecipeChoice>> choice_map_;
};
}  // namespace endstone
```


