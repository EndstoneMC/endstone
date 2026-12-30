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
/**
 * Represents a potential item match within a recipe.
 *
 * All choices within a recipe must be satisfied for it to be craftable.
 */
class RecipeChoice : public Object {
public:
    class ItemTypeChoice;
    class ExactChoice;
    class PredicateChoice;

    /**
     * Checks whether an item satisfies this choice, ignoring its name and lore.
     *
     * A choice read from one of the server's cooking recipes accepts a stack with enchantments or an item lock; every
     * other choice rejects it.
     *
     * @param item the item to check
     * @return true if the item satisfies this choice
     */
    [[nodiscard]] virtual bool test(const ItemStack &item) const = 0;

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(RecipeChoice); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(RecipeChoice) || target == typeid(Object);
    }
};

/**
 * Represents a choice that will be valid if the item type matches any of the item types in the set.
 */
class RecipeChoice::ItemTypeChoice : public RecipeChoice {
public:
    /**
     * Creates a choice of item types.
     *
     * @param item_types the item types to match
     * @throws std::invalid_argument if there are no item types or one of them is air
     */
    explicit ItemTypeChoice(std::vector<ItemTypeId> item_types) : item_types_(std::move(item_types))
    {
        Preconditions::checkArgument(!item_types_.empty(), "Must have at least one choice");
        for (const auto &item_type : item_types_) {
            Preconditions::checkArgument(item_type != ItemType::Air, "Cannot have empty/air choice");
        }
    }

    /**
     * Gets the item types which satisfy this choice.
     *
     * @return the item types
     */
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

/**
 * Represents a choice that will be valid only if one of the stacks is matched by item type and data.
 *
 * The NBT of these stacks is ignored.
 */
class RecipeChoice::ExactChoice : public RecipeChoice {
public:
    /**
     * Creates a choice of exact items.
     *
     * @param choices the items to match against
     * @throws std::invalid_argument if there are no items or one of them is air
     */
    explicit ExactChoice(std::vector<ItemStack> choices) : choices_(std::move(choices))
    {
        Preconditions::checkArgument(!choices_.empty(), "Must have at least one choice");
        for (const auto &choice : choices_) {
            Preconditions::checkArgument(choice.getType() != ItemType::Air, "Cannot have empty/air choice");
        }
    }

    /**
     * Gets the items which satisfy this choice.
     *
     * @return the items
     */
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

/**
 * Represents a choice that will be valid only if an item matches the predicate of a server recipe, such as a Molang
 * expression.
 */
class RecipeChoice::PredicateChoice : public RecipeChoice {
public:
    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(PredicateChoice); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(PredicateChoice) || RecipeChoice::isInstanceOf(target);
    }
};
}  // namespace endstone
