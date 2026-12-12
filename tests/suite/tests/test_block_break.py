from endstone_test import listen

from endstone.event import BlockBreakEvent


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
