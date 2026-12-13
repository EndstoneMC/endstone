import math

import pytest
from endstone_test import listen

from endstone.event import ActorExplodeEvent

TNT = "minecraft:tnt"
TNT_POS = (8, 1, 8)
DESTROYED_POS = (8, 1, 7)
SPARED_POS = (8, 1, 9)
FLOOR_POS = (8, 0, 8)
FUSE_TICKS = 80


def prime_tnt_between_blocks(env):
    env.set_block_type("minecraft:dirt", DESTROYED_POS)
    env.set_block_type("minecraft:dirt", SPARED_POS)
    env.spawn(TNT, TNT_POS)


@pytest.mark.max_ticks(FUSE_TICKS + 40)
async def test_primed_tnt_fires_the_event_with_the_blocks_it_destroys(env):
    prime_tnt_between_blocks(env)
    exploded = []

    def record(event):
        blocks = {(block.x, block.y, block.z) for block in event.block_list}
        location = (math.floor(event.location.x), math.floor(event.location.y), math.floor(event.location.z))
        exploded.append((event.actor.type, location, blocks))

    with listen(ActorExplodeEvent, record):
        await env.until(lambda: exploded)
    actor_type, location, blocks = exploded[0]
    assert actor_type == TNT
    assert location == env.world_block_location(TNT_POS)
    assert env.world_block_location(DESTROYED_POS) in blocks
    assert env.world_block_location(SPARED_POS) in blocks
    await env.until(lambda: env.assert_block_present("minecraft:dirt", DESTROYED_POS, is_present=False))
    await env.until(lambda: env.assert_block_present("minecraft:dirt", SPARED_POS, is_present=False))


@pytest.mark.max_ticks(FUSE_TICKS + 40)
async def test_cancelled_explosion_keeps_the_blocks(env):
    prime_tnt_between_blocks(env)
    exploded = []

    def cancel(event):
        event.cancel()
        exploded.append(event)

    with listen(ActorExplodeEvent, cancel):
        await env.until(lambda: exploded)
    await env.idle(10)
    env.assert_block_present("minecraft:dirt", DESTROYED_POS)
    env.assert_block_present("minecraft:dirt", SPARED_POS)
    env.assert_block_present("minecraft:grass_block", FLOOR_POS)


@pytest.mark.max_ticks(FUSE_TICKS + 40)
async def test_blocks_taken_out_of_the_list_survive_the_explosion(env):
    prime_tnt_between_blocks(env)
    destroyed = env.world_block_location(DESTROYED_POS)
    exploded = []

    def keep_only_the_destroyed_block(event):
        event.block_list = [block for block in event.block_list if (block.x, block.y, block.z) == destroyed]
        exploded.append(event)

    with listen(ActorExplodeEvent, keep_only_the_destroyed_block):
        await env.until(lambda: exploded)
    await env.until(lambda: env.assert_block_present("minecraft:dirt", DESTROYED_POS, is_present=False))
    env.assert_block_present("minecraft:dirt", SPARED_POS)
    env.assert_block_present("minecraft:grass_block", FLOOR_POS)


@pytest.mark.max_ticks(FUSE_TICKS + 40)
async def test_block_list_read_before_a_replacement_keeps_its_positions(env):
    prime_tnt_between_blocks(env)
    checked = []

    def replace_and_reread(event):
        old = event.block_list
        positions = [(block.x, block.y, block.z) for block in old]
        event.block_list = old[:1]
        checked.append((positions, [(block.x, block.y, block.z) for block in old]))

    with listen(ActorExplodeEvent, replace_and_reread):
        await env.until(lambda: checked)
    positions, reread = checked[0]
    assert len(positions) > 1
    assert reread == positions
