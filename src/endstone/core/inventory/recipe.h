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

#include <span>

#include "bedrock/world/item/crafting/recipe.h"
#include "endstone/inventory/shaped_recipe.h"
#include "endstone/inventory/shapeless_recipe.h"
#include "endstone/util/pointers.h"

namespace endstone::core {

class EndstoneRecipeChoice {
public:
    static NotNull<RecipeChoice> fromMinecraft(const ::RecipeIngredient &ingredient, bool is_cooking = false);
    static bool test(const ::ItemStackBase &item, std::span<const ::ItemDescriptor> alternatives);
};

class EndstonePredicateChoice : public RecipeChoice::PredicateChoice {
public:
    explicit EndstonePredicateChoice(const ::ItemDescriptor &descriptor);
    [[nodiscard]] bool test(const ItemStack &item) const override;

private:
    ::ItemDescriptor descriptor_;
};

class EndstoneRecipe {
public:
    static Nullable<Recipe> fromMinecraft(const ::Recipe &recipe);
};

}  // namespace endstone::core
