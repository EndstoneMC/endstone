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
#include "endstone/inventory/recipe_choice.h"
#include "endstone/util/pointers.h"

namespace endstone {
/**
 * Represents a cooking recipe.
 */
class CookingRecipe : public Recipe {
public:
    /**
     * Get the identifier of this recipe.
     *
     * @return the identifier of this recipe
     */
    [[nodiscard]] RecipeId getId() const { return id_; }

    /**
     * Get the result of this recipe.
     *
     * @return The result stack
     */
    [[nodiscard]] ItemStack getResult() const override { return result_; }

    /**
     * Get the input choice.
     *
     * @return the input choice
     */
    [[nodiscard]] NotNull<RecipeChoice> getInputChoice() const { return input_; }

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(CookingRecipe); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(CookingRecipe) || Recipe::isInstanceOf(target);
    }

protected:
    CookingRecipe(RecipeId id, ItemStack result, NotNull<RecipeChoice> input)
        : id_(std::move(id)), result_(std::move(result)), input_(std::move(input))
    {
        Preconditions::checkArgument(result_.getType() != ItemType::Air, "Recipe cannot have an empty result.");
    }

private:
    RecipeId id_;
    ItemStack result_;
    NotNull<RecipeChoice> input_;
};
}  // namespace endstone
