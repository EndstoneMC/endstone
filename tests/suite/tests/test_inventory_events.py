import pytest
from endstone_test import listen

from endstone.event import InventoryCloseEvent, InventoryOpenEvent
from endstone.inventory import InventoryType


@pytest.mark.max_ticks(150)
async def test_breaking_open_chest_closes_the_same_container(env, bot):
    pos = (3, 1, 3)
    env.set_block_type("minecraft:chest", pos)
    await env.until(lambda: bot.block_runtime_id(pos) is not None)
    events = []

    def record(event):
        if event.player.name == bot.name:
            block = event.block
            coords = (block.x, block.y, block.z) if block is not None else None
            events.append((event.event_name, event.inventory_type, coords, event.actor))

    with listen(InventoryOpenEvent, record), listen(InventoryCloseEvent, record):
        bot.use_item_on_block(pos)
        await env.until(lambda: events)
        env.set_block_type("minecraft:air", pos)
        await env.until(lambda: len(events) >= 2)
        await env.idle(5)

    location = env.world_block_location(pos)
    assert events == [
        ("InventoryOpenEvent", InventoryType.CONTAINER, location, None),
        ("InventoryCloseEvent", InventoryType.CONTAINER, location, None),
    ]
