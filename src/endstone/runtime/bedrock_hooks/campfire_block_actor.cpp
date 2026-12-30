#include "bedrock/world/level/block/actor/campfire_block_actor.h"

#include <algorithm>

#include "bedrock/world/events/gameevents/game_event.h"
#include "bedrock/world/item/crafting/recipes.h"
#include "bedrock/world/level/block/furnace_types.h"
#include "bedrock/world/level/block/vanilla_block_type_ids.h"
#include "bedrock/world/level/block_source.h"
#include "bedrock/world/level/level.h"
#include "endstone/core/block/block.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/inventory/item_stack.h"
#include "endstone/core/inventory/recipe.h"
#include "endstone/core/server.h"
#include "endstone/event/block/block_cook_event.h"

using endstone::core::EndstoneEventFactory;

void CampfireBlockActor::_finishCooking(::BlockSource &region, int slot)
{
    if (region.canDoBlockDrops(nullptr)) {
        const auto &block = region.getBlock(this->position_);
        auto tag = CAMPFIRE_TAG;
        if (block.getName() == VanillaBlockTypeIds::SoulCampfire) {
            tag = SOUL_CAMPFIRE_TAG;
        }

        auto source = ItemStack(cooking_item_[slot]);
        const auto &recipes = region.getLevel().getRecipes();
        auto result = ItemStack(recipes.getFurnaceRecipeResult(cooking_item_[slot], tag));
        if (result.getAuxValue() == ItemDescriptor::ANY_AUX_VALUE) {
            result.setAuxValue(0);
        }

        // Endstone start
        const auto &server = endstone::core::EndstoneServer::getInstance();
        if (server.getEndstonePluginManager().isEventRegistered<endstone::BlockCookEvent>()) {
            endstone::Nullable<endstone::CookingRecipe> cooking_recipe;
            const auto &all_tags = recipes.getRecipesAllTags();
            const auto by_tag =
                std::ranges::find_if(all_tags, [&tag](const auto &entry) { return entry.first == tag; });
            if (by_tag != all_tags.end()) {
                for (const auto &[recipe_id, recipe] : by_tag->second) {
                    const auto &ingredients = recipe->getIngredients();
                    const auto &results = recipe->getResultItems();
                    if (!ingredients.empty() && !results.empty() &&
                        ingredients.front().sameItem(source.getDescriptor(), true) &&
                        results.front().matchesItem(result)) {
                        cooking_recipe =
                            endstone::core::EndstoneRecipe::fromMinecraft(*recipe).as<endstone::CookingRecipe>();
                        break;
                    }
                }
            }

            auto event = EndstoneEventFactory::call<endstone::BlockCookEvent>(
                endstone::core::EndstoneBlock::at(region, position_),
                endstone::core::EndstoneItemStack::fromMinecraft(source),
                endstone::core::EndstoneItemStack::fromMinecraft(result), std::move(cooking_recipe));
            if (event->isCancelled()) {
                return;
            }
            result = endstone::core::EndstoneItemStack::toMinecraft(event->getResult());
        }
        // Endstone end

        region.getLevel().getSpawner().spawnItem(region, result, nullptr, Vec3(position_) + 0.5, 10);
        region.postGameEvent(nullptr, GameEventRegistry::blockChange, position_, nullptr);
        cooking_item_[slot].setNull(std::nullopt);
        cooking_time_[slot] = 0;
        setChanged();
    }
}
