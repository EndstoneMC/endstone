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
/**
 * Represents a shaped (ie normal) crafting recipe.
 */
class ShapedRecipe : public CraftingRecipe {
public:
    /**
     * Create a shaped recipe to craft the specified ItemStack. The constructor merely determines the result and type;
     * to set the actual recipe, you'll need to call the appropriate methods.
     *
     * @param id the unique recipe identifier
     * @param result The item you want the recipe to create.
     * @throws std::invalid_argument if the result is an empty item (air)
     */
    ShapedRecipe(RecipeId id, ItemStack result) : CraftingRecipe(std::move(id), std::move(result)) {}

    /**
     * Set the shape of this recipe to the specified rows. Each character represents a different ingredient; excluding
     * space characters, which must be empty, exactly what each character represents is set separately. The first row
     * supplied corresponds with the upper most part of the recipe on the workbench.
     *
     * @param rows The rows of the recipe (up to 3 rows).
     * @return The changed recipe, so you can chain calls.
     * @throws std::invalid_argument if the rows are not 1 to 3 rows of 1 to 3 characters, all of the same length
     */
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

    /**
     * Sets the RecipeChoice that a character in the recipe shape refers to.
     *
     * Note that before an ingredient can be set, the recipe's shape must be defined with shape().
     *
     * @param key The character that represents the ingredient in the shape.
     * @param ingredient The ingredient.
     * @return The changed recipe, so you can chain calls.
     * @throws std::invalid_argument if the key is a space character or does not appear in the shape
     */
    ShapedRecipe &setIngredient(char key, NotNull<RecipeChoice> ingredient)
    {
        Preconditions::checkArgument(key != ' ', "Space in recipe shape must represent no ingredient");
        Preconditions::checkArgument(choice_map_.contains(key), "Symbol does not appear in the shape: {}", key);
        choice_map_[key] = std::move(ingredient);
        return *this;
    }

    /**
     * Get the shape.
     *
     * @return The recipe's shape.
     */
    [[nodiscard]] std::vector<std::string> getShape() const { return shape_; }

    /**
     * Get a copy of the choice map.
     *
     * @return The mapping of character to ingredients, null for a character with no ingredient set.
     */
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
