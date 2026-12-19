import contextlib

import pytest
from endstone_test import listen, run_command

from endstone.event import PlayerDropItemEvent


@contextlib.contextmanager
def _five_dirt_in_the_first_slot(env, bot):
    run_command(f"clear {bot.name}")
    assert run_command(f"replaceitem entity {bot.name} slot.hotbar 0 minecraft:dirt 5")
    try:
        yield
    finally:
        run_command(f"clear {bot.name}")
        run_command("kill @e[type=item]")


@pytest.mark.max_ticks(100)
async def test_dropping_fires_the_event_and_takes_one_item(env, server, bot):
    drops = []

    def record(event):
        drops.append((event.player.name, event.item.type, event.item.amount))

    with _five_dirt_in_the_first_slot(env, bot):
        await env.idle(5)
        with listen(PlayerDropItemEvent, record):
            bot.drop_selected_item()
            await env.until(lambda: drops)
        await env.until(
            lambda: env.assert_player_has_item(bot.name, "dirt", location="slot.hotbar", slot=0, quantity=4)
        )
    assert drops[0] == (bot.name, "minecraft:dirt", 1)


@pytest.mark.max_ticks(100)
async def test_cancelled_drop_leaves_the_item_in_the_slot(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with _five_dirt_in_the_first_slot(env, bot):
        await env.idle(5)
        with listen(PlayerDropItemEvent, cancel):
            bot.drop_selected_item()
            await env.until(lambda: attempts)
            await env.idle(10)
        env.assert_player_has_item(bot.name, "dirt", location="slot.hotbar", slot=0, quantity=5)
