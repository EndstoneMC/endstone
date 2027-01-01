from endstone_test import listen

from endstone.event import BlockFormEvent

BLUE_ICE = "minecraft:blue_ice"
BRITTLE_ICE = "minecraft:brittle_ice"
WATER = "minecraft:water"
BLUE_ICE_POS = (8, 1, 8)
WATER_POS = (9, 1, 8)


async def test_water_beside_blue_ice_forms_brittle_ice(env):
    env.set_block_type(BLUE_ICE, BLUE_ICE_POS)
    env.set_block_type(WATER, WATER_POS)
    await env.until(lambda: env.assert_block_present(BRITTLE_ICE, WATER_POS))


async def test_brittle_ice_forming_fires_the_event(env):
    formed = []

    def record(event):
        block = event.block
        formed.append((event.new_state.type, (block.x, block.y, block.z)))

    with listen(BlockFormEvent, record):
        env.set_block_type(BLUE_ICE, BLUE_ICE_POS)
        env.set_block_type(WATER, WATER_POS)
        await env.until(lambda: formed)
    assert formed == [(BRITTLE_ICE, env.world_block_location(WATER_POS))]
