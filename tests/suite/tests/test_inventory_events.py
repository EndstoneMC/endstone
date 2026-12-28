import pytest
from endstone_test import listen, run_command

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
        for invalid in (-1, inventory.size):
            with pytest.raises(IndexError):
                inventory.get_item(invalid)
            with pytest.raises(IndexError):
                inventory.set_item(invalid, None)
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
        env.set_block_type("minecraft:chest", pos)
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


async def _open(env, bot, pos, *, phase="open"):
    opened = []

    def record(event):
        if event.player.name == bot.name:
            opened.append(event)

    def block_received():
        assert bot.block_runtime_id(pos) is not None, f"{phase}: no block update at {pos}"

    def open_confirmed():
        assert bot.has_open_container, f"{phase}: no open packet, events={len(opened)}"
        assert opened, f"{phase}: client opened a container without InventoryOpenEvent"

    await env.until(block_received)
    with listen(InventoryOpenEvent, record):
        bot.use_item_on_block(pos)
        await env.until(open_confirmed)
    assert len(opened) == 1
    assert opened[0].inventory is not None
    return opened[0]


async def _close(env, bot, *, phase="close"):
    closed = []

    def record(event):
        if event.player.name == bot.name:
            closed.append(event)

    def close_confirmed():
        assert not bot.has_open_container, f"{phase}: no close acknowledgement, events={len(closed)}"
        assert closed, f"{phase}: client closed a container without InventoryCloseEvent"

    with listen(InventoryCloseEvent, record):
        bot.close_container()
        await env.until(close_confirmed)
    assert len(closed) == 1
    return closed[0]


@pytest.mark.max_ticks(300)
async def test_double_chest_from_both_halves(env, bot):
    # Place both halves as a player so vanilla creates the pair.
    left, right = (2, 2, 2), (3, 2, 2)
    run_command(f"clear {bot.name}")
    try:
        bot.selected_slot_index = 0
        assert run_command(f"give {bot.name} minecraft:chest 2")
        await env.until(lambda: bot.held_item is not None and bot.held_item.id != 0)
        for pos in (left, right):
            base = (pos[0], 1, pos[2])
            env.set_block_type("minecraft:stone", base)
            await env.until(lambda: bot.block_runtime_id(base) is not None)
            bot.use_item_on_block(base)
            await env.until(lambda: env.assert_block_present("minecraft:chest", pos))
    finally:
        run_command(f"clear {bot.name}")
    await env.until(lambda: bot.held_item is None or bot.held_item.id == 0)

    first = await _open(env, bot, left)
    assert first.inventory_type == InventoryType.CONTAINER
    assert first.inventory.size == 54
    items = {i: ItemStack("minecraft:emerald", n) for n, i in enumerate((0, 26, 27, 53), 1)}
    for slot, item in items.items():
        first.inventory.set_item(slot, item)
    closed = await _close(env, bot)
    assert closed.inventory.size == 54
    second = await _open(env, bot, right)
    assert second.inventory.size == 54
    for slot, item in items.items():
        assert second.inventory.get_item(slot) == item
        second.inventory.clear(slot)
    await _close(env, bot)
    env.set_block_type("minecraft:air", right)
    await env.idle(5)
    with pytest.raises(RuntimeError, match="no longer available"):
        first.inventory.get_item(53)
    assert (await _open(env, bot, left)).inventory.size == 27
    await _close(env, bot)


@pytest.mark.max_ticks(400)
async def test_ender_chest_is_private_to_each_viewer(env, server, bot):
    other = await env.join_bot("OtherBot")
    try:
        pos = (2, 1, 2)
        env.set_block_type("minecraft:ender_chest", pos)
        mine = server.get_player(bot.name).ender_chest
        theirs = server.get_player(other.name).ender_chest
        original = mine.get_item(0), theirs.get_item(0)
        try:
            mine.clear(0)
            theirs.clear(0)
            first = await _open(env, bot, pos)
            second = await _open(env, other, pos)
            assert first.inventory.size == second.inventory.size == 27
            emerald = ItemStack("minecraft:emerald", 2)
            diamond = ItemStack("minecraft:diamond", 3)
            first.inventory.set_item(0, emerald)
            assert mine.get_item(0) == emerald
            assert second.inventory.get_item(0) is None
            theirs.set_item(0, diamond)
            assert second.inventory.get_item(0) == diamond
            assert (await _close(env, bot)).inventory.get_item(0) == emerald
            assert (await _close(env, other)).inventory.get_item(0) == diamond
            assert (await _open(env, bot, pos)).inventory.get_item(0) == emerald
            await _close(env, bot)
        finally:
            mine.set_item(0, original[0])
            theirs.set_item(0, original[1])
    finally:
        await env.leave_bot(other)


@pytest.mark.parametrize(
    ("block", "kind", "size", "slot", "item"),
    [
        ("barrel", InventoryType.CONTAINER, 27, 26, "emerald"),
        ("white_shulker_box", InventoryType.CONTAINER, 27, 26, "diamond"),
        ("hopper", InventoryType.HOPPER, 5, 4, "emerald"),
        ("dispenser", InventoryType.DISPENSER, 9, 8, "arrow"),
        ("dropper", InventoryType.DROPPER, 9, 8, "emerald"),
        ("blast_furnace", InventoryType.BLAST_FURNACE, 3, 1, "coal"),
        ("smoker", InventoryType.SMOKER, 3, 1, "coal"),
        ("brewing_stand", InventoryType.BREWING_STAND, 5, 0, "glass_bottle"),
    ],
)
async def test_block_container_round_trip(env, bot, block, kind, size, slot, item):
    pos = (2, 1, 2)
    env.set_block_type(f"minecraft:{block}", pos)
    await env.until(lambda: bot.block_runtime_id(pos) is not None)
    closed_id = bot.block_runtime_id(pos)
    attempts = []
    with listen(InventoryOpenAttemptEvent, attempts.append):
        opened = await _open(env, bot, pos)
    assert [event.inventory_type for event in attempts] == [kind]
    assert opened.inventory_type == kind
    assert opened.inventory.size == size
    stack = ItemStack(f"minecraft:{item}", 1)
    opened.inventory.set_item(slot, stack)
    closed = await _close(env, bot)
    assert closed.inventory_type == kind
    assert closed.inventory.get_item(slot) == stack
    if block == "barrel":
        # Closing the UI and receiving the barrel's closed block state are separate updates.
        # The next interaction must carry the runtime ID of the closed barrel.
        def barrel_closed():
            data = opened.block.data
            assert not data.block_states["open_bit"], f"barrel still open: {data.block_states}"
            assert bot.block_runtime_id(pos) == closed_id, "bot has not received the closed barrel state"

        await env.until(barrel_closed)
    reopened = await _open(env, bot, pos, phase="reopen")
    assert reopened.inventory.get_item(slot) == stack
    reopened.inventory.clear(slot)
    await _close(env, bot, phase="second close")
