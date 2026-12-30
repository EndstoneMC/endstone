import contextlib

import pytest
from endstone_test import listen, run_command

from endstone.event import BlockCookEvent
from endstone.inventory import CampfireRecipe, ItemStack

CAMPFIRE = (8, 1, 8)
COOKING_TICKS = 600


@contextlib.contextmanager
def _bot_holding_raw_cod(env, bot):
    run_command(f"clear {bot.name}")
    try:
        assert run_command(f"give {bot.name} minecraft:cod 1")
        env.set_block_type("minecraft:campfire", CAMPFIRE)
        yield
    finally:
        run_command(f"clear {bot.name}")


async def _ready_to_click(env, bot):
    await env.until(lambda: bot.held_item is not None and bot.held_item.id != 0)
    await env.until(lambda: bot.block_runtime_id(CAMPFIRE) is not None)
    bot.selected_slot_index = 0


@pytest.mark.max_ticks(COOKING_TICKS + 200)
async def test_cooking_fires_the_event_and_drops_an_item(env, server, bot):
    cooked = []
    recipes = []

    def record(event):
        cooked.append((event.block.type, event.source.type, event.result.type))
        recipes.append(event.recipe)

    with _bot_holding_raw_cod(env, bot):
        await _ready_to_click(env, bot)
        with listen(BlockCookEvent, record):
            bot.use_item_on_block(CAMPFIRE, direction=1)
            await env.until(lambda: cooked)
        env.assert_entity_present("item", CAMPFIRE, search_distance=2)
    assert cooked == [("minecraft:campfire", "minecraft:cod", "minecraft:cooked_cod")]
    [recipe] = recipes
    assert isinstance(recipe, CampfireRecipe)
    assert recipe.result.type.id == "minecraft:cooked_cod"
    assert recipe.input_choice.test(ItemStack("minecraft:cod"))


@pytest.mark.max_ticks(COOKING_TICKS + 200)
async def test_cancelled_cooking_drops_no_item(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with _bot_holding_raw_cod(env, bot):
        await _ready_to_click(env, bot)
        with listen(BlockCookEvent, cancel):
            bot.use_item_on_block(CAMPFIRE, direction=1)
            await env.until(lambda: attempts)
            await env.idle(40)
        env.assert_entity_present("item", CAMPFIRE, search_distance=2, is_present=False)
