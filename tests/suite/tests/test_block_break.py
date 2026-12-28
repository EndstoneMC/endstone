import pytest
from endstone_test import listen

from endstone.event import BlockBreakEvent, BlockDamageAbortEvent
from endstone.inventory import ItemStack


async def test_cancelled_break_keeps_the_block(env, bot):
    env.set_block_type("minecraft:stone", (1, 1, 1))
    breaks = []

    def cancel(event):
        event.cancel()
        breaks.append(event)

    with listen(BlockBreakEvent, cancel):
        bot.break_block((1, 1, 1))
        await env.until(lambda: breaks)
    await env.idle(20)
    env.assert_block_present("minecraft:stone", (1, 1, 1))


@pytest.mark.parametrize("item_type", [None, "minecraft:diamond_pickaxe"])
async def test_aborting_block_damage_reports_the_block_and_held_item(env, server, bot, item_type):
    pos = (1, 1, 1)
    env.set_block_type("minecraft:stone", pos)
    inventory = server.get_player(bot.name).inventory
    previous = inventory.item_in_main_hand
    aborted = []

    def record(event):
        block = event.block
        item = event.item_in_hand
        aborted.append((event.player.name, (block.x, block.y, block.z), item.type if item else None))

    try:
        inventory.item_in_main_hand = ItemStack(item_type) if item_type else None
        with listen(BlockBreakEvent, lambda event: event.cancel()), listen(BlockDamageAbortEvent, record):
            bot.break_block(pos)
            await env.until(lambda: aborted)
    finally:
        inventory.item_in_main_hand = previous
    assert aborted == [(bot.name, env.world_block_location(pos), item_type)]
    env.assert_block_present("minecraft:stone", pos)


async def test_break_removes_the_block(env, bot):
    env.set_block_type("minecraft:stone", (1, 1, 1))
    broken = []

    def record(event):
        broken.append((event.player.name, (event.block.x, event.block.y, event.block.z)))

    with listen(BlockBreakEvent, record):
        bot.break_block((1, 1, 1))
        await env.until(lambda: broken)
    await env.until(lambda: env.assert_block_present("minecraft:stone", (1, 1, 1), is_present=False))
    assert broken == [(bot.name, env.world_block_location((1, 1, 1)))]
