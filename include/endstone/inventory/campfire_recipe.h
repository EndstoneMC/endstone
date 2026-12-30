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

#include "endstone/inventory/cooking_recipe.h"

namespace endstone {
/**
 * Represents a campfire recipe.
 */
class CampfireRecipe : public CookingRecipe {
public:
    /**
     * Create a campfire recipe to cook the specified ItemStack.
     *
     * @param id the unique recipe identifier
     * @param result The item you want the recipe to create.
     * @param input The input choice.
     * @throws std::invalid_argument if the result is an empty item (air)
     */
    CampfireRecipe(RecipeId id, ItemStack result, NotNull<RecipeChoice> input)
        : CookingRecipe(std::move(id), std::move(result), std::move(input))
    {
    }

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(CampfireRecipe); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(CampfireRecipe) || CookingRecipe::isInstanceOf(target);
    }
};
}  // namespace endstone
