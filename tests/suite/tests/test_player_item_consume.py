import contextlib

import pytest
from endstone_test import listen

from endstone.event import PlayerItemConsumeEvent

WORLD_DIFFICULTY = "easy"


def _run(server, command):
    if not server.dispatch_command(server.command_sender, command):
        raise RuntimeError(f"command failed: {command}")


@contextlib.contextmanager
def _survival_bot_with_an_apple_on_peaceful(server, bot):
    _run(server, f"gamemode survival {bot.name}")
    _run(server, "difficulty peaceful")
    server.dispatch_command(server.command_sender, f"clear {bot.name}")
    _run(server, f"replaceitem entity {bot.name} slot.hotbar 0 minecraft:apple 1")
    try:
        yield
    finally:
        server.dispatch_command(server.command_sender, f"clear {bot.name}")
        _run(server, f"difficulty {WORLD_DIFFICULTY}")
        _run(server, f"gamemode creative {bot.name}")


@pytest.mark.max_ticks(200)
async def test_eating_fires_the_event_and_consumes_the_item(env, server, bot):
    eaten = []

    def record(event):
        eaten.append((event.player.name, event.item.type))

    with _survival_bot_with_an_apple_on_peaceful(server, bot):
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

    with _survival_bot_with_an_apple_on_peaceful(server, bot):
        await env.idle(5)
        with listen(PlayerItemConsumeEvent, cancel):
            bot.use_item_in_slot(0)
            await env.until(lambda: attempts)
            await env.idle(10)
        env.assert_player_has_item(bot.name, "apple", location="slot.hotbar", slot=0, quantity=1)
