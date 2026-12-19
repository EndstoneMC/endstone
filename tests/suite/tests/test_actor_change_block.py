import pytest
from endstone_test import listen, run_command

from endstone.event import ActorChangeBlockEvent

COW = "minecraft:cow"
FARMLAND = "minecraft:farmland"
WATER = "minecraft:water"
FARMLAND_POS = (4, 1, 4)
WATER_POS = (6, 1, 4)
ORIGIN = (10, 1, 4)
DROP = (4, 6, 4)
COW_TAG = "suite_change_block_cow"


@pytest.fixture
def mob_griefing():
    assert run_command("gamerule mobgriefing true")
    yield
    run_command("gamerule mobgriefing true")


def drop_cow_on_wet_farmland(env):
    env.set_block_type(FARMLAND, FARMLAND_POS)
    env.set_block_type(WATER, WATER_POS)
    cow = env.spawn(COW, ORIGIN)
    assert cow is not None
    assert cow.add_scoreboard_tag(COW_TAG)
    x, y, z = env.world_block_location(DROP)
    command = f"teleport @e[tag={COW_TAG}] {x + 0.5} {y} {z + 0.5}"
    assert run_command(command)
    return cow


async def test_cow_landing_on_farmland_fires_the_event_with_the_block(env, mob_griefing):
    cow = drop_cow_on_wet_farmland(env)
    changes = []

    def record(event):
        block = event.block
        changes.append((event.actor.runtime_id, block.type, (block.x, block.y, block.z)))

    with listen(ActorChangeBlockEvent, record):
        await env.until(lambda: changes)
    assert changes == [(cow.runtime_id, FARMLAND, env.world_block_location(FARMLAND_POS))]


async def test_cancelled_trampling_keeps_the_farmland(env, mob_griefing):
    cow = drop_cow_on_wet_farmland(env)
    cancelled = []

    def cancel(event):
        if event.actor.runtime_id == cow.runtime_id:
            event.cancel()
            cancelled.append(event)

    with listen(ActorChangeBlockEvent, cancel):
        await env.until(lambda: cancelled)
        await env.idle(40)
    env.assert_block_present(FARMLAND, FARMLAND_POS)
