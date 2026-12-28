from endstone.inventory import ItemStack
from endstone.level import Location

PIG = "minecraft:pig"
PIG_POS = (4, 1, 4)
ITEM_POS = (8, 1, 8)


def test_mobs_and_players_list_only_their_kind(env, server, bot):
    dimension = server.level.get_dimension("overworld")
    pig = env.spawn(PIG, PIG_POS)
    assert pig is not None
    x, y, z = env.world_block_location(ITEM_POS)
    item = dimension.drop_item(Location(dimension, x + 0.5, y, z + 0.5), ItemStack("minecraft:dirt"))
    player = server.get_player(bot.name)

    actors = {actor.runtime_id for actor in dimension.actors}
    mobs = {mob.runtime_id for mob in dimension.mobs}
    players = [p.name for p in dimension.players]
    assert {player.runtime_id, pig.runtime_id, item.runtime_id} <= actors
    assert {player.runtime_id, pig.runtime_id} <= mobs
    assert item.runtime_id not in mobs
    assert players == [bot.name]
    assert server.level.get_dimension("nether").players == []
