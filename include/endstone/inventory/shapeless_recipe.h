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
/**
 * Represents a shapeless recipe, where the arrangement of the ingredients on the crafting grid does not matter.
 */
class ShapelessRecipe : public CraftingRecipe {
public:
    /**
     * Create a shapeless recipe to craft the specified ItemStack. The constructor merely determines the result and
     * type; to set the actual recipe, you'll need to call the appropriate methods.
     *
     * @param id the unique recipe identifier
     * @param result The item you want the recipe to create.
     * @throws std::invalid_argument if the result is an empty item (air)
     */
    ShapelessRecipe(RecipeId id, ItemStack result) : CraftingRecipe(std::move(id), std::move(result)) {}

    /**
     * Adds the specified ingredient.
     *
     * @param ingredient The ingredient to add.
     * @return The changed recipe, so you can chain calls.
     * @throws std::invalid_argument if the recipe already has 9 ingredients
     */
    ShapelessRecipe &addIngredient(NotNull<RecipeChoice> ingredient)
    {
        Preconditions::checkArgument(choice_list_.size() < 9, "Shapeless recipes cannot have more than 9 ingredients");
        choice_list_.push_back(std::move(ingredient));
        return *this;
    }

    /**
     * Get the list of ingredient choices.
     *
     * @return the ingredient choices
     */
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
