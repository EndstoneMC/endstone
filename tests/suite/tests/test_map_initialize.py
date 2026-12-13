from endstone_test import listen

from endstone.event import MapInitializeEvent

MAPS_PER_CREATE = 5


async def test_every_map_created_is_initialized_with_its_own_id(env, server):
    initialized = []
    dimension = server.level.get_dimension("overworld")

    def record(event):
        initialized.append((event.map.id, event.map.dimension.name))

    with listen(MapInitializeEvent, record):
        view = server.create_map(dimension)
        await env.until(lambda: len(initialized) >= MAPS_PER_CREATE)
        await env.idle(20)
    ids = [map_id for map_id, _ in initialized]
    assert len(ids) == MAPS_PER_CREATE
    assert len(set(ids)) == MAPS_PER_CREATE
    assert view.id in ids
    assert {name for _, name in initialized} == {dimension.name}
