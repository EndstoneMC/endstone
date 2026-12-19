import contextlib

import pytest
from endstone_test import listen, run_command

from endstone.event import PlayerPickupItemEvent

SPAWN = (0, 1, 0)
SOURCE = (3, 1, 3)


@contextlib.contextmanager
def _survival_bot_with_dirt_on_the_ground(env, bot):
    run_command(f"clear {bot.name}")
    assert run_command(f"gamemode survival {bot.name}")
    env.set_block_type("minecraft:dirt", SOURCE)
    try:
        x, y, z = env.world_block_location(SPAWN)
        sx, sy, sz = env.world_block_location(SOURCE)
        assert run_command(f"loot spawn {x + 0.5} {y} {z + 0.5} mine {sx} {sy} {sz}")
        yield
    finally:
        env.set_block_type("minecraft:air", SOURCE)
        assert run_command(f"gamemode creative {bot.name}")
        run_command(f"clear {bot.name}")


@pytest.mark.max_ticks(100)
async def test_pickup_fires_the_event_and_gives_the_item(env, server, bot):
    picked = []

    def record(event):
        picked.append((event.player.name, event.item.item_stack.type, event.item.item_stack.amount))

    with _survival_bot_with_dirt_on_the_ground(env, bot):
        with listen(PlayerPickupItemEvent, record):
            await env.until(lambda: picked)
        await env.until(lambda: env.assert_player_has_item(bot.name, "dirt", quantity=1))
        env.assert_entity_present("item", SPAWN, search_distance=2, is_present=False)
    assert picked[0] == (bot.name, "minecraft:dirt", 1)


@pytest.mark.max_ticks(100)
async def test_cancelled_pickup_leaves_the_item_on_the_ground(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with _survival_bot_with_dirt_on_the_ground(env, bot):
        with listen(PlayerPickupItemEvent, cancel):
            await env.until(lambda: attempts)
            await env.idle(20)
        env.assert_entity_present("item", SPAWN, search_distance=2)
        env.assert_player_has_item(bot.name, "dirt", is_present=False)
