from endstone_test import listen

from endstone.event import ActorSpawnEvent
from endstone.level import Location

PIG = "minecraft:pig"
POS = (4, 1, 4)


def test_spawn_fires_the_event_for_the_entity(env):
    spawned = []

    def record(event):
        if event.actor.type == PIG:
            spawned.append((event.actor_type, event.actor.location.x, event.actor.location.y, event.actor.location.z))

    with listen(ActorSpawnEvent, record):
        env.spawn(PIG, POS)
    x, y, z = env.world_block_location(POS)
    assert len(spawned) == 1
    assert spawned[0] == (PIG, x + 0.5, y, z + 0.5)
    env.assert_entity_present(PIG, POS)


async def test_cancelled_spawn_leaves_no_entity(env):
    cancelled = []

    def cancel(event):
        if event.actor.type == PIG:
            event.cancel()
            cancelled.append(event)

    with listen(ActorSpawnEvent, cancel):
        pig = env.spawn(PIG, POS)
        await env.until(lambda: env.assert_entity_present(PIG, POS, search_distance=2, is_present=False))
    assert cancelled
    assert pig is None


def test_spawn_actor_places_the_entity(env, server):
    x, y, z = env.world_block_location(POS)
    dimension = server.level.get_dimension("overworld")
    dimension.spawn_actor(Location(dimension, x + 0.5, y, z + 0.5), PIG)
    env.assert_entity_present(PIG, POS)
