import pytest
from endstone_test import listen

from endstone.event import LeavesDecayEvent

LEAVES = "minecraft:oak_leaves"
LEAVES_POS = (8, 8, 8)
FAST_RANDOM_TICK_SPEED = 4096
VANILLA_RANDOM_TICK_SPEED = 1


@pytest.fixture
def fast_random_ticks(server):
    assert server.dispatch_command(server.command_sender, f"gamerule randomtickspeed {FAST_RANDOM_TICK_SPEED}")
    yield
    server.dispatch_command(server.command_sender, f"gamerule randomtickspeed {VANILLA_RANDOM_TICK_SPEED}")


def place_decaying_leaves(env, server):
    block_data = server.create_block_data(LEAVES, {"persistent_bit": False, "update_bit": True})
    env.set_block_permutation(block_data, LEAVES_POS)


@pytest.mark.max_ticks(400)
async def test_leaves_without_a_log_decay_and_fire_the_event(env, server, fast_random_ticks):
    decayed = []

    def record(event):
        block = event.block
        decayed.append((block.type, (block.x, block.y, block.z)))

    with listen(LeavesDecayEvent, record):
        place_decaying_leaves(env, server)
        await env.until(lambda: decayed)
    await env.until(lambda: env.assert_block_present(LEAVES, LEAVES_POS, is_present=False))
    assert decayed == [(LEAVES, env.world_block_location(LEAVES_POS))]


@pytest.mark.max_ticks(400)
async def test_cancelled_decay_keeps_the_leaves(env, server, fast_random_ticks):
    decayed = []

    def cancel(event):
        event.cancel()
        decayed.append(event)

    with listen(LeavesDecayEvent, cancel):
        place_decaying_leaves(env, server)
        await env.until(lambda: decayed)
        await env.idle(40)
    env.assert_block_present(LEAVES, LEAVES_POS)
