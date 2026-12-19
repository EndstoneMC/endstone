import contextlib

import pytest
from endstone_test import listen, run_command

from endstone.event import PlayerItemHeldEvent

SLOT = 3


@contextlib.contextmanager
def _dirt_in_a_hotbar_slot(env, bot):
    run_command(f"clear {bot.name}")
    assert run_command(f"replaceitem entity {bot.name} slot.hotbar {SLOT} minecraft:dirt 1")
    try:
        yield
    finally:
        run_command(f"clear {bot.name}")


@pytest.mark.max_ticks(100)
async def test_selecting_a_slot_fires_the_event_and_changes_the_held_item(env, server, bot):
    changes = []

    def record(event):
        changes.append((event.player.name, event.previous_slot, event.new_slot))

    with _dirt_in_a_hotbar_slot(env, bot):
        await env.idle(5)
        with listen(PlayerItemHeldEvent, record):
            bot.selected_slot_index = SLOT
            await env.until(lambda: changes)
        env.assert_player_has_item(bot.name, "dirt", location="slot.weapon.mainhand")
    assert changes[0] == (bot.name, 0, SLOT)


@pytest.mark.max_ticks(100)
async def test_cancelled_selection_keeps_the_previous_slot_held(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with _dirt_in_a_hotbar_slot(env, bot):
        await env.idle(5)
        with listen(PlayerItemHeldEvent, cancel):
            bot.selected_slot_index = SLOT
            await env.until(lambda: attempts)
            await env.idle(10)
        env.assert_player_has_item(bot.name, "dirt", location="slot.weapon.mainhand", is_present=False)
