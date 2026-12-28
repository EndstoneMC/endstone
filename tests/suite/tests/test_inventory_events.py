import pytest
from endstone_test import listen

from endstone.event import InventoryCloseEvent, InventoryOpenAttemptEvent, InventoryOpenEvent, PlayerInteractEvent
from endstone.inventory import InventoryType, ItemStack


@pytest.fixture
def inventory_events(bot):
    events = []

    def record(event):
        if event.player.name == bot.name:
            block = event.block
            coords = (block.x, block.y, block.z) if block is not None else None
            events.append((event.event_name, event.inventory_type, coords, event.actor))

    with listen(InventoryOpenEvent, record), listen(InventoryCloseEvent, record):
        yield events


@pytest.mark.parametrize(
    ("block_type", "kind"),
    [("minecraft:chest", InventoryType.CONTAINER), ("minecraft:furnace", InventoryType.FURNACE)],
)
async def test_denied_attempt_does_not_open_and_retry_succeeds(env, bot, inventory_events, block_type, kind):
    pos = (2, 1, 2)
    env.set_block_type(block_type, pos)
    await env.until(lambda: bot.block_runtime_id(pos) is not None)
    attempts = []
    denied = True

    def check(event):
        attempts.append((event.player.name, event.block.type, event.inventory_type))
        if denied:
            event.cancel()

    with listen(InventoryOpenAttemptEvent, check):
        bot.use_item_on_block(pos)
        await env.until(lambda: attempts)
        await env.idle(15)
        assert attempts == [(bot.name, block_type, kind)]
        assert not bot.has_open_container
        assert not inventory_events

        denied = False
        bot.use_item_on_block(pos)
        await env.until(lambda: bot.has_open_container and inventory_events)
        bot.close_container()
        await env.until(lambda: not bot.has_open_container and len(inventory_events) >= 2)
        assert attempts == [(bot.name, block_type, kind)] * 2
        assert [event[0] for event in inventory_events] == ["InventoryOpenEvent", "InventoryCloseEvent"]


async def test_cancelled_interaction_does_not_attempt_open(env, bot, inventory_events):
    pos = (2, 1, 2)
    env.set_block_type("minecraft:chest", pos)
    await env.until(lambda: bot.block_runtime_id(pos) is not None)
    interactions = []
    attempts = []

    def cancel(event):
        interactions.append(event.action)
        event.cancel()

    with listen(PlayerInteractEvent, cancel), listen(InventoryOpenAttemptEvent, attempts.append):
        bot.use_item_on_block(pos)
        await env.until(lambda: interactions)
        await env.idle(15)
        assert not attempts
        assert not bot.has_open_container
        assert not inventory_events


@pytest.mark.max_ticks(150)
async def test_breaking_open_chest_closes_the_same_container(env, bot, inventory_events):
    pos = (3, 1, 3)
    env.set_block_type("minecraft:chest", pos)
    await env.until(lambda: bot.block_runtime_id(pos) is not None)
    bot.use_item_on_block(pos)
    await env.until(lambda: inventory_events)
    env.set_block_type("minecraft:air", pos)
    await env.until(lambda: len(inventory_events) >= 2)
    await env.idle(5)

    location = env.world_block_location(pos)
    assert inventory_events == [
        ("InventoryOpenEvent", InventoryType.CONTAINER, location, None),
        ("InventoryCloseEvent", InventoryType.CONTAINER, location, None),
    ]


async def test_player_closes_chest_then_furnace(env, bot, inventory_events):
    expected = []
    for pos, block_type, inventory_type in (
        ((2, 1, 2), "minecraft:chest", InventoryType.CONTAINER),
        ((3, 1, 2), "minecraft:furnace", InventoryType.FURNACE),
    ):
        env.set_block_type(block_type, pos)
        await env.until(lambda: bot.block_runtime_id(pos) is not None)
        bot.use_item_on_block(pos)
        location = env.world_block_location(pos)
        expected.append(("InventoryOpenEvent", inventory_type, location, None))
        await env.until(lambda: bot.has_open_container and len(inventory_events) >= len(expected))
        assert inventory_events == expected

        bot.close_container()
        expected.append(("InventoryCloseEvent", inventory_type, location, None))
        await env.until(lambda: not bot.has_open_container and len(inventory_events) >= len(expected))
        env.assert_block_present(block_type, pos)
        assert inventory_events == expected
    await env.idle(5)
    assert inventory_events == expected


async def test_inventory_writes_survive_close_and_reopen(env, bot):
    pos = (2, 1, 2)
    env.set_block_type("minecraft:chest", pos)
    await env.until(lambda: bot.block_runtime_id(pos) is not None)
    opened = []
    closed = []

    def on_open(event):
        opened.append(event.inventory)

    def on_close(event):
        closed.append(event.inventory)

    with listen(InventoryOpenEvent, on_open), listen(InventoryCloseEvent, on_close):
        bot.use_item_on_block(pos)
        await env.until(lambda: bot.has_open_container and opened)
        inventory = opened[0]
        assert inventory is not None and inventory.size == 27
        item = ItemStack("minecraft:emerald", 4)
        inventory.set_item(0, item)
        bot.close_container()
        await env.until(lambda: not bot.has_open_container and closed)
        assert closed[0].get_item(0) == item

        bot.use_item_on_block(pos)
        await env.until(lambda: bot.has_open_container and len(opened) == 2)
        assert opened[1].get_item(0) == item
        opened[1].set_item(0, None)
        env.set_block_type("minecraft:air", pos)
        await env.until(lambda: len(closed) == 2)
        with pytest.raises(RuntimeError, match="no longer available"):
            inventory.get_item(0)


@pytest.mark.max_ticks(300)
async def test_two_players_close_independent_containers(env, bot):
    other = await env.join_bot("OtherBot")
    try:
        chest = (2, 1, 2)
        furnace = (3, 1, 2)
        env.set_block_type("minecraft:chest", chest)
        env.set_block_type("minecraft:furnace", furnace)
        await env.until(lambda: bot.block_runtime_id(chest) is not None and other.block_runtime_id(furnace) is not None)
        closed = []

        def record(event):
            block = event.block
            closed.append((event.player.name, event.inventory_type, (block.x, block.y, block.z)))

        # A close listener alone must receive the right owner even with two active sessions.
        with listen(InventoryCloseEvent, record):
            bot.use_item_on_block(chest)
            await env.until(lambda: bot.has_open_container)
            other.use_item_on_block(furnace)
            await env.until(lambda: other.has_open_container)
            bot.close_container()
            await env.until(lambda: len(closed) >= 1)
            assert other.has_open_container
            other.close_container()
            await env.until(lambda: len(closed) >= 2)
            await env.idle(5)
        assert closed == [
            (bot.name, InventoryType.CONTAINER, env.world_block_location(chest)),
            (other.name, InventoryType.FURNACE, env.world_block_location(furnace)),
        ]
    finally:
        await env.leave_bot(other)
