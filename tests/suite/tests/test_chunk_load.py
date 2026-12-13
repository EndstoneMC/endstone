import pytest
from endstone_test import listen

from endstone.event import ChunkLoadEvent, ChunkUnloadEvent

LOAD_TICKING_AREA = "suite_chunk_load"
LOAD_X = 1600
UNLOAD_TICKING_AREA = "suite_chunk_unload"
UNLOAD_X = 3200


def add_ticking_area(server, name, x):
    last = x + 15
    assert server.dispatch_command(server.command_sender, f"tickingarea add {x} 0 {x} {last} 0 {last} {name}")


def remove_ticking_area(server, name):
    server.dispatch_command(server.command_sender, f"tickingarea remove {name}")


def record_chunk(chunks, x):
    def record(event):
        chunk = event.chunk
        if (chunk.x, chunk.z) == (x // 16, x // 16):
            chunks.append((chunk.x, chunk.z, chunk.dimension.name, event.dimension.name))

    return record


@pytest.mark.max_ticks(1200)
async def test_ticking_area_loads_its_chunk(env, server):
    loaded = []
    expected = server.level.get_dimension("overworld").name
    try:
        with listen(ChunkLoadEvent, record_chunk(loaded, LOAD_X)):
            add_ticking_area(server, LOAD_TICKING_AREA, LOAD_X)
            await env.until(lambda: loaded)
            await env.idle(20)
    finally:
        remove_ticking_area(server, LOAD_TICKING_AREA)
    assert loaded == [(LOAD_X // 16, LOAD_X // 16, expected, expected)]


@pytest.mark.max_ticks(1200)
async def test_removed_ticking_area_unloads_its_chunk(env, server):
    loaded = []
    unloaded = []
    expected = server.level.get_dimension("overworld").name
    try:
        with listen(ChunkLoadEvent, record_chunk(loaded, UNLOAD_X)):
            add_ticking_area(server, UNLOAD_TICKING_AREA, UNLOAD_X)
            await env.until(lambda: loaded)
        with listen(ChunkUnloadEvent, record_chunk(unloaded, UNLOAD_X)):
            remove_ticking_area(server, UNLOAD_TICKING_AREA)
            await env.until(lambda: unloaded)
            await env.idle(20)
    finally:
        remove_ticking_area(server, UNLOAD_TICKING_AREA)
    assert unloaded == [(UNLOAD_X // 16, UNLOAD_X // 16, expected, expected)]
