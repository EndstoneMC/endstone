import pytest
from endstone_test import listen

from endstone.block import BlockFace
from endstone.event import BlockPistonExtendEvent, BlockPistonRetractEvent

PISTON = "minecraft:piston"
PISTON_ARM = "minecraft:piston_arm_collision"
REDSTONE_BLOCK = "minecraft:redstone_block"
STONE = "minecraft:stone"
EAST_FACING = 4
PISTON_POS = (5, 1, 5)
FRONT_POS = (6, 1, 5)
BEYOND_POS = (7, 1, 5)
POWER_POS = (5, 1, 6)


def place_piston(env, server):
    env.set_block_permutation(server.create_block_data(PISTON, {"facing_direction": EAST_FACING}), PISTON_POS)


def record_events(events):
    def record(event):
        block = event.block
        events.append((event.direction, (block.x, block.y, block.z)))

    return record


def cancel_events(events):
    def cancel(event):
        event.cancel()
        events.append(event)

    return cancel


async def extend_piston(env, server):
    env.set_block_type(STONE, FRONT_POS)
    place_piston(env, server)
    env.set_block_type(REDSTONE_BLOCK, POWER_POS)
    await env.until(lambda: env.assert_block_present(PISTON_ARM, FRONT_POS))


@pytest.mark.max_ticks(100)
async def test_powered_piston_extends_and_pushes_the_block(env, server):
    extended = []
    with listen(BlockPistonExtendEvent, record_events(extended)):
        env.set_block_type(STONE, FRONT_POS)
        place_piston(env, server)
        env.set_block_type(REDSTONE_BLOCK, POWER_POS)
        await env.until(lambda: extended)
        await env.until(lambda: env.assert_block_present(STONE, BEYOND_POS))
    assert extended == [(BlockFace.EAST, env.world_block_location(PISTON_POS))]


@pytest.mark.max_ticks(100)
async def test_cancelled_extend_leaves_the_block_in_front(env, server):
    extended = []
    with listen(BlockPistonExtendEvent, cancel_events(extended)):
        env.set_block_type(STONE, FRONT_POS)
        place_piston(env, server)
        env.set_block_type(REDSTONE_BLOCK, POWER_POS)
        await env.until(lambda: extended)
        await env.idle(40)
    env.assert_block_present(STONE, FRONT_POS)
    env.assert_block_present(STONE, BEYOND_POS, is_present=False)
    env.assert_block_present(PISTON_ARM, FRONT_POS, is_present=False)


@pytest.mark.max_ticks(150)
async def test_unpowered_piston_retracts_and_pulls_its_arm_in(env, server):
    await extend_piston(env, server)
    retracted = []
    with listen(BlockPistonRetractEvent, record_events(retracted)):
        env.set_block_type("minecraft:air", POWER_POS)
        await env.until(lambda: retracted)
        await env.until(lambda: env.assert_block_present(PISTON_ARM, FRONT_POS, is_present=False))
    assert retracted == [(BlockFace.WEST, env.world_block_location(PISTON_POS))]


@pytest.mark.max_ticks(150)
async def test_cancelled_retract_keeps_the_piston_extended(env, server):
    await extend_piston(env, server)
    retracted = []
    with listen(BlockPistonRetractEvent, cancel_events(retracted)):
        env.set_block_type("minecraft:air", POWER_POS)
        await env.until(lambda: retracted)
        await env.idle(40)
    env.assert_block_present(PISTON_ARM, FRONT_POS)
