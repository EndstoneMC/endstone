import contextlib

import pytest
from endstone_test import listen

from endstone.event import BlockPlaceEvent

TARGET = (3, 1, 3)
PLACED = (3, 2, 3)


def _run(server, command):
    if not server.dispatch_command(server.command_sender, command):
        raise RuntimeError(f"command failed: {command}")


@contextlib.contextmanager
def _holding_dirt(env, server, bot):
    server.dispatch_command(server.command_sender, f"clear {bot.name}")
    try:
        _run(server, f"give {bot.name} minecraft:dirt 1")
        env.set_block_type("minecraft:stone", TARGET)
        yield
    finally:
        server.dispatch_command(server.command_sender, f"clear {bot.name}")


async def _ready_to_click(env, bot):
    await env.until(lambda: bot.held_item is not None and bot.held_item.id != 0)
    await env.until(lambda: bot.block_runtime_id(TARGET) is not None)
    bot.selected_slot_index = 0


@pytest.mark.max_ticks(100)
async def test_place_fires_the_event_and_places_the_block(env, server, bot):
    placed = []

    def record(event):
        placed.append((event.player.name, event.block_placed.type, event.block_against.type))

    with _holding_dirt(env, server, bot):
        await _ready_to_click(env, bot)
        with listen(BlockPlaceEvent, record):
            bot.use_item_on_block(TARGET, direction=1)
            await env.until(lambda: placed)
        env.assert_block_present("minecraft:dirt", PLACED)
    assert placed == [(bot.name, "minecraft:dirt", "minecraft:stone")]


@pytest.mark.max_ticks(100)
async def test_place_keeps_the_block_the_listener_set(env, server, bot):
    placed = []

    def replace(event):
        event.block.set_type("minecraft:gold_block")
        placed.append(event.block.type)

    with _holding_dirt(env, server, bot):
        await _ready_to_click(env, bot)
        with listen(BlockPlaceEvent, replace):
            bot.use_item_on_block(TARGET, direction=1)
            await env.until(lambda: placed)
        env.assert_block_present("minecraft:gold_block", PLACED)
    assert placed == ["minecraft:gold_block"]


@pytest.mark.max_ticks(100)
async def test_cancelled_place_leaves_the_block_absent(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with _holding_dirt(env, server, bot):
        await _ready_to_click(env, bot)
        with listen(BlockPlaceEvent, cancel):
            bot.use_item_on_block(TARGET, direction=1)
            await env.until(lambda: attempts)
            await env.idle(20)
        env.assert_block_present("minecraft:dirt", PLACED, is_present=False)
