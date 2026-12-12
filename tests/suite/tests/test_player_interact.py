import pytest
from endstone_test import listen

from endstone.block import BlockFace
from endstone.event import PlayerInteractEvent

LEVER = (3, 1, 3)
OPEN_LEVER = 'minecraft:lever ["open_bit"=true]'


async def _place_closed_lever(env, server, bot):
    env.set_block_permutation(
        server.create_block_data("minecraft:lever", {"open_bit": False, "lever_direction": "up_east_west"}), LEVER
    )
    await env.until(lambda: bot.block_runtime_id(LEVER) is not None)
    bot.selected_slot_index = 0


@pytest.mark.max_ticks(100)
async def test_right_click_fires_the_event_and_toggles_the_lever(env, server, bot):
    clicked = []

    def record(event):
        clicked.append((event.player.name, event.action, event.block.type, event.block_face))

    await _place_closed_lever(env, server, bot)
    with listen(PlayerInteractEvent, record):
        bot.interact_with_block(LEVER, direction=1)
        await env.until(lambda: clicked)
    env.assert_block_present(OPEN_LEVER, LEVER)
    assert clicked[0] == (bot.name, PlayerInteractEvent.RIGHT_CLICK_BLOCK, "minecraft:lever", BlockFace.UP)


@pytest.mark.max_ticks(100)
async def test_cancelled_right_click_leaves_the_lever_closed(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    await _place_closed_lever(env, server, bot)
    with listen(PlayerInteractEvent, cancel):
        bot.interact_with_block(LEVER, direction=1)
        await env.until(lambda: attempts)
        await env.idle(20)
    env.assert_block_present(OPEN_LEVER, LEVER, is_present=False)
