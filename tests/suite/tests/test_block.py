import pytest

from endstone.block import BlockFace
from endstone.level import Location

STANDING_SIGN = "minecraft:standing_sign"
BELOW_WORLD_Y = -65
ABOVE_WORLD_Y = 320


def test_default_block_data_matches_a_placed_block(env, server):
    env.set_block_type(STANDING_SIGN, (3, 1, 3))
    x, y, z = env.world_block_location((3, 1, 3))
    placed = server.level.get_dimension("overworld").get_block_at(x, y, z).data
    created = server.create_block_data(STANDING_SIGN)
    assert created.block_states == {"ground_sign_direction": 0}
    assert placed.type == created.type
    assert placed.block_states == created.block_states
    assert placed.runtime_id == created.runtime_id


def test_custom_block_states_match_a_placed_block(env, server):
    block_data = server.create_block_data(STANDING_SIGN, {"ground_sign_direction": 8})
    env.set_block_permutation(block_data, (3, 1, 3))
    x, y, z = env.world_block_location((3, 1, 3))
    placed = server.level.get_dimension("overworld").get_block_at(x, y, z).data
    assert placed.type == STANDING_SIGN
    assert placed.block_states["ground_sign_direction"] == 8
    assert placed.runtime_id == block_data.runtime_id


def test_lever_states_are_placed_and_read_back_from_the_world(env, server):
    block_data = server.create_block_data("minecraft:lever", {"open_bit": True, "lever_direction": "up_east_west"})
    env.set_block_permutation(block_data, (3, 1, 3))
    x, y, z = env.world_block_location((3, 1, 3))
    placed = server.level.get_dimension("overworld").get_block_at(x, y, z).data
    assert placed.type == "minecraft:lever"
    assert placed.block_states["open_bit"] is True
    assert placed.block_states["lever_direction"] == "up_east_west"


@pytest.mark.parametrize("y", [BELOW_WORLD_Y, ABOVE_WORLD_Y])
def test_block_outside_the_world_is_air(server, y):
    assert server.level.get_dimension("overworld").get_block_at(0, y, 0).type == "minecraft:air"


def test_block_at_a_position_is_the_placed_block(env, server):
    env.set_block_type("minecraft:stone", (4, 2, 6))
    x, y, z = env.world_block_location((4, 2, 6))
    dimension = server.level.get_dimension("overworld")
    by_coordinates = dimension.get_block_at(x, y, z)
    by_location = dimension.get_block_at(Location(dimension, x, y, z))
    for block in (by_coordinates, by_location):
        assert block.type == "minecraft:stone"
        assert (block.x, block.y, block.z) == (x, y, z)


def test_highest_block_is_the_topmost_placed_block(env, server):
    env.set_block_type("minecraft:stone", (5, 3, 7))
    env.set_block_type("minecraft:diamond_block", (5, 9, 7))
    x, y, z = env.world_block_location((5, 9, 7))
    dimension = server.level.get_dimension("overworld")
    assert dimension.get_highest_block_y_at(x, z) == y
    for block in (dimension.get_highest_block_at(x, z), dimension.get_highest_block_at(Location(dimension, x, y, z))):
        assert block.type == "minecraft:diamond_block"
        assert (block.x, block.y, block.z) == (x, y, z)


def test_block_relative_to_itself_has_no_offset(server):
    block = server.level.get_dimension("overworld").get_block_at(1, 2, 3)
    relative = block.get_relative(BlockFace.SELF)
    assert (relative.x, relative.y, relative.z) == (1, 2, 3)


def test_block_belongs_to_its_dimension(server):
    dimension = server.level.get_dimension("overworld")
    assert dimension.get_block_at(0, 0, 0).dimension.id == dimension.id


def test_block_and_state_kept_after_the_block_is_removed_read_the_world(env, server):
    env.set_block_type("minecraft:stone", (6, 2, 6))
    x, y, z = env.world_block_location((6, 2, 6))
    block = server.level.get_dimension("overworld").get_block_at(x, y, z)
    state = block.capture_state()
    env.set_block_type("minecraft:air", (6, 2, 6))
    assert block.type == "minecraft:air"
    assert state.type == "minecraft:stone"
    assert state.block.type == "minecraft:air"
    assert (state.x, state.y, state.z) == (x, y, z)
