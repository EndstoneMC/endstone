import pytest

from endstone.inventory import FurnaceRecipe, ItemStack, RecipeChoice, ShapedRecipe, ShapelessRecipe
from endstone.nbt import ByteTag, CompoundTag


def test_shaped_recipe_has_its_shape_choices_and_result(server):
    [recipe] = [recipe for recipe in server.recipes if recipe.result.type.id == "minecraft:bread"]
    assert isinstance(recipe, ShapedRecipe)
    assert recipe.result.amount == 1
    [row] = recipe.shape
    assert len(set(row)) == 3
    for key in row:
        choice = recipe.choice_map[key]
        assert choice.item_types == ["minecraft:wheat"]


def test_shape_leaves_empty_slots_without_a_choice(server):
    recipe = server.get_recipe("minecraft:Bowl_recipeId")
    assert recipe.result.type.id == "minecraft:bowl"
    assert recipe.result.amount == 4
    assert recipe.shape == ["abc", "def"]
    assert [key for key, choice in sorted(recipe.choice_map.items()) if choice is None] == ["b", "d", "f"]


def test_shapeless_recipe_has_its_choices_and_result(server):
    [recipe] = [recipe for recipe in server.recipes if recipe.result.type.id == "minecraft:fermented_spider_eye"]
    assert isinstance(recipe, ShapelessRecipe)
    assert recipe.result.amount == 1
    assert len(recipe.choice_list) == 3
    for item in ["minecraft:spider_eye", "minecraft:brown_mushroom", "minecraft:sugar"]:
        assert sum(choice.test(ItemStack(item)) for choice in recipe.choice_list) == 1


def test_ingredient_count_makes_one_choice_per_slot(server):
    [recipe] = [
        recipe
        for recipe in server.recipes
        if isinstance(recipe, ShapelessRecipe)
        and recipe.result.type.id == "minecraft:netherite_ingot"
        and recipe.result.amount == 1
    ]
    assert len(recipe.choice_list) == 8
    for item in ["minecraft:netherite_scrap", "minecraft:gold_ingot"]:
        assert sum(choice.test(ItemStack(item)) for choice in recipe.choice_list) == 4


def test_recipe_is_found_by_its_id_and_lists_every_tagged_item(server):
    recipe = server.get_recipe("minecraft:WorkBench_recipeId")
    assert recipe.result.type.id == "minecraft:crafting_table"
    assert recipe.shape == ["ab", "cd"]
    for choice in recipe.choice_map.values():
        assert isinstance(choice, RecipeChoice.ItemTypeChoice)
        assert {"minecraft:oak_planks", "minecraft:spruce_planks"} <= set(map(str, choice.item_types))
    assert server.get_recipe("endstone_test:missing") is None


def test_furnace_recipe_has_its_input_and_result(server):
    recipe = server.get_recipe("minecraft:furnace_iron_ore")
    assert isinstance(recipe, FurnaceRecipe)
    assert recipe.result.type.id == "minecraft:iron_ingot"
    assert recipe.result.amount == 1
    assert recipe.input_choice.test(ItemStack("minecraft:iron_ore"))

    enchanted = ItemStack("minecraft:iron_ore")
    meta = enchanted.item_meta
    meta.add_enchant("minecraft:unbreaking", 1, True)
    enchanted.item_meta = meta
    assert recipe.input_choice.test(enchanted)


@pytest.mark.parametrize(
    "result, types",
    [
        ("minecraft:iron_ingot", {"BlastingRecipe", "FurnaceRecipe"}),
        ("minecraft:cooked_cod", {"CampfireRecipe", "FurnaceRecipe", "SmokingRecipe"}),
    ],
)
def test_each_cooking_station_lists_its_recipes_once(server, result, types):
    recipes = [recipe for recipe in server.recipes if not isinstance(recipe, (ShapedRecipe, ShapelessRecipe))]
    keys = [(type(recipe).__name__, str(recipe.id)) for recipe in recipes if recipe.result.type.id == result]
    assert len(set(keys)) == len(keys)
    assert {name for name, _ in keys} == types


def test_choice_answers_as_crafting_does(server):
    choice = server.get_recipe("minecraft:WorkBench_recipeId").choice_map["a"]

    renamed = ItemStack("minecraft:oak_planks")
    meta = renamed.item_meta
    meta.display_name = "Plank"
    renamed.item_meta = meta
    assert choice.test(renamed)

    enchanted = ItemStack("minecraft:oak_planks")
    meta = enchanted.item_meta
    meta.add_enchant("minecraft:unbreaking", 1, True)
    enchanted.item_meta = meta
    assert not choice.test(enchanted)

    locked = ItemStack("minecraft:oak_planks")
    locked.nbt = CompoundTag({"minecraft:item_lock": ByteTag(1)})
    assert not choice.test(locked)

    lored = ItemStack("minecraft:oak_planks")
    meta = lored.item_meta
    meta.lore = ["Plank"]
    lored.item_meta = meta
    assert choice.test(lored)


def test_built_shaped_recipe_reads_back():
    recipe = ShapedRecipe("endstone_test:torches", ItemStack("minecraft:torch", 4))
    recipe.shape = ["c ", "s "]
    recipe.set_ingredient("c", RecipeChoice.ItemTypeChoice(["minecraft:coal"])).set_ingredient(
        "s", RecipeChoice.ExactChoice([ItemStack("minecraft:stick")])
    )
    assert recipe.id == "endstone_test:torches"
    assert recipe.choice_map["s"].choices == [ItemStack("minecraft:stick")]


def test_built_shapeless_recipe_takes_at_most_9_ingredients():
    recipe = ShapelessRecipe("endstone_test:sticks", ItemStack("minecraft:stick"))
    for _ in range(9):
        recipe.add_ingredient(RecipeChoice.ItemTypeChoice(["minecraft:coal"]))
    with pytest.raises(ValueError):
        recipe.add_ingredient(RecipeChoice.ItemTypeChoice(["minecraft:coal"]))
    assert len(recipe.choice_list) == 9


@pytest.mark.parametrize("shape", [[], ["a"] * 4, [""], ["abcd"], ["ab", "c"]])
def test_shape_refuses_rows_that_do_not_fit_the_grid(shape):
    recipe = ShapedRecipe("endstone_test:shape", ItemStack("minecraft:stick"))
    with pytest.raises(ValueError):
        recipe.shape = shape


def test_shape_drops_choices_of_removed_keys():
    recipe = ShapedRecipe("endstone_test:dropped", ItemStack("minecraft:stick"))
    recipe.shape = ["ab"]
    assert recipe.choice_map == {"a": None, "b": None}
    recipe.set_ingredient("a", RecipeChoice.ItemTypeChoice(["minecraft:coal"]))
    recipe.set_ingredient("b", RecipeChoice.ItemTypeChoice(["minecraft:stick"]))
    recipe.shape = ["a "]
    assert list(recipe.choice_map) == ["a"]
    for key in [" ", "b"]:
        with pytest.raises(ValueError):
            recipe.set_ingredient(key, RecipeChoice.ItemTypeChoice(["minecraft:coal"]))


def test_built_choices_answer_test():
    exact = RecipeChoice.ExactChoice([ItemStack("minecraft:stick")])
    assert exact.test(ItemStack("minecraft:stick"))
    assert not exact.test(ItemStack("minecraft:coal"))
    assert RecipeChoice.ItemTypeChoice(["minecraft:coal"]).test(ItemStack("minecraft:coal"))
