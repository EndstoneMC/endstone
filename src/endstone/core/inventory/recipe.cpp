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

#include "endstone/core/inventory/recipe.h"

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "bedrock/world/item/item.h"
#include "bedrock/world/item/item_lock_helper.h"
#include "bedrock/world/item/item_stack.h"
#include "bedrock/world/level/block/crafting_tags.h"
#include "bedrock/world/level/block/furnace_types.h"
#include "endstone/core/inventory/item_stack.h"
#include "endstone/inventory/blasting_recipe.h"
#include "endstone/inventory/campfire_recipe.h"
#include "endstone/inventory/furnace_recipe.h"
#include "endstone/inventory/smoking_recipe.h"

namespace endstone::core {

namespace {
template <typename Choice>
class EndstoneCookingChoice : public Choice {
public:
    template <typename... Args>
    explicit EndstoneCookingChoice(const ::ItemDescriptor &descriptor, Args &&...args)
        : Choice(std::forward<Args>(args)...), descriptor_(descriptor)
    {
    }

    [[nodiscard]] bool test(const ItemStack &item) const override
    {
        return descriptor_.sameItem(EndstoneItemStack::toMinecraft(item).getDescriptor(), true);
    }

private:
    ::ItemDescriptor descriptor_;
};
}  // namespace

NotNull<RecipeChoice> EndstoneRecipeChoice::fromMinecraft(const ::RecipeIngredient &ingredient, bool is_cooking)
{
    std::vector<ItemTypeId> item_types;
    std::optional<ItemStack> exact_item;
    ingredient.forEachItemUntil([&](const ::Item &item, std::int16_t aux_value) {
        if (aux_value != ::ItemDescriptor::ANY_AUX_VALUE) {
            exact_item = EndstoneItemStack::fromMinecraft(::ItemStack(item, 1, aux_value));
        }
        else {
            item_types.emplace_back(item.getFullNameHash().getStringView());
        }
        return false;
    });

    if (exact_item) {
        std::vector choices{std::move(*exact_item)};
        if (is_cooking) {
            return std::make_shared<EndstoneCookingChoice<RecipeChoice::ExactChoice>>(ingredient, std::move(choices));
        }
        return std::make_shared<RecipeChoice::ExactChoice>(std::move(choices));
    }
    if (!item_types.empty()) {
        if (is_cooking) {
            return std::make_shared<EndstoneCookingChoice<RecipeChoice::ItemTypeChoice>>(ingredient,
                                                                                         std::move(item_types));
        }
        return std::make_shared<RecipeChoice::ItemTypeChoice>(std::move(item_types));
    }
    if (is_cooking) {
        return std::make_shared<EndstoneCookingChoice<RecipeChoice::PredicateChoice>>(ingredient);
    }
    return std::make_shared<EndstonePredicateChoice>(ingredient);
}

bool EndstoneRecipeChoice::test(const ::ItemStackBase &item, std::span<const ::ItemDescriptor> alternatives)
{
    const auto *tag = item.getUserData();
    if (tag && tag->contains(::ItemStackBase::TAG_ENCHANTS, ::Tag::Type::List)) {
        return false;
    }
    if (::ItemLockHelper::isItemLocked(item)) {
        return false;
    }

    const auto descriptor = item.getDescriptor();
    return std::ranges::any_of(
        alternatives, [&descriptor](const auto &alternative) { return alternative.sameItem(descriptor, true); });
}

EndstonePredicateChoice::EndstonePredicateChoice(const ::ItemDescriptor &descriptor) : descriptor_(descriptor) {}

bool EndstonePredicateChoice::test(const ItemStack &item) const
{
    return EndstoneRecipeChoice::test(EndstoneItemStack::toMinecraft(item), std::span(&descriptor_, 1));
}

Nullable<Recipe> EndstoneRecipe::fromMinecraft(const ::Recipe &recipe)
{
    if (recipe.isMultiRecipe() || recipe.getResultItems().empty() || recipe.getResultItems().front().isNull()) {
        return nullptr;
    }

    const RecipeId id(recipe.getRecipeId());
    auto result = EndstoneItemStack::fromMinecraft(recipe.getResultItems().front());

    const auto &tag = recipe.getTag();
    if (tag != CraftingTag::CRAFTING_TABLE) {
        if (recipe.getIngredients().size() != 1) {
            return nullptr;
        }
        auto input = EndstoneRecipeChoice::fromMinecraft(recipe.getIngredients().front(), true);
        if (tag == FURNACE_TAG) {
            return std::make_shared<FurnaceRecipe>(id, std::move(result), std::move(input));
        }
        if (tag == BLAST_FURNACE_TAG) {
            return std::make_shared<BlastingRecipe>(id, std::move(result), std::move(input));
        }
        if (tag == SMOKER_TAG) {
            return std::make_shared<SmokingRecipe>(id, std::move(result), std::move(input));
        }
        if (tag == CAMPFIRE_TAG || tag == SOUL_CAMPFIRE_TAG) {
            return std::make_shared<CampfireRecipe>(id, std::move(result), std::move(input));
        }
        return nullptr;
    }

    if (recipe.isShapeless()) {
        if (recipe.getIngredients().size() > 9) {
            return nullptr;
        }
        auto shapeless = std::make_shared<ShapelessRecipe>(id, std::move(result));
        for (const auto &ingredient : recipe.getIngredients()) {
            if (ingredient.isValid(true)) {
                shapeless->addIngredient(EndstoneRecipeChoice::fromMinecraft(ingredient));
            }
        }
        return shapeless;
    }

    std::vector<std::string> shape(recipe.getHeight());
    char key = 'a';
    for (auto &row : shape) {
        for (int x = 0; x < recipe.getWidth(); ++x) {
            row.push_back(key++);
        }
    }

    auto shaped = std::make_shared<ShapedRecipe>(id, std::move(result));
    shaped->shape(shape);
    for (int y = 0; y < recipe.getHeight(); ++y) {
        for (int x = 0; x < recipe.getWidth(); ++x) {
            if (const auto &ingredient = recipe.getIngredient(x, y); ingredient.isValid(true)) {
                shaped->setIngredient(shape[y][x], EndstoneRecipeChoice::fromMinecraft(ingredient));
            }
        }
    }
    return shaped;
}

}  // namespace endstone::core
