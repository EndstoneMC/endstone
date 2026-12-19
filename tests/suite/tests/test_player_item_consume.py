import contextlib

import pytest
from endstone_test import listen, run_command

from endstone.event import PlayerItemConsumeEvent

WORLD_DIFFICULTY = "easy"


@contextlib.contextmanager
def _survival_bot_with_an_apple_on_peaceful(bot):
    assert run_command(f"gamemode survival {bot.name}")
    assert run_command("difficulty peaceful")
    run_command(f"clear {bot.name}")
    assert run_command(f"replaceitem entity {bot.name} slot.hotbar 0 minecraft:apple 1")
    try:
        yield
    finally:
        run_command(f"clear {bot.name}")
        assert run_command(f"difficulty {WORLD_DIFFICULTY}")
        assert run_command(f"gamemode creative {bot.name}")


@pytest.mark.max_ticks(200)
async def test_eating_fires_the_event_and_consumes_the_item(env, server, bot):
    eaten = []

    def record(event):
        eaten.append((event.player.name, event.item.type))

    with _survival_bot_with_an_apple_on_peaceful(bot):
        await env.idle(5)
        with listen(PlayerItemConsumeEvent, record):
            bot.use_item_in_slot(0)
            await env.until(lambda: eaten)
        await env.until(lambda: env.assert_player_has_item(bot.name, "apple", is_present=False))
    assert eaten[0] == (bot.name, "minecraft:apple")


@pytest.mark.max_ticks(200)
async def test_cancelled_eating_keeps_the_item(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with _survival_bot_with_an_apple_on_peaceful(bot):
        await env.idle(5)
        with listen(PlayerItemConsumeEvent, cancel):
            bot.use_item_in_slot(0)
            await env.until(lambda: attempts)
            await env.idle(10)
        env.assert_player_has_item(bot.name, "apple", location="slot.hotbar", slot=0, quantity=1)
