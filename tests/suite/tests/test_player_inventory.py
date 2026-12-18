import contextlib

import pytest

from endstone.inventory import ItemStack


def _run(server, command):
    if not server.dispatch_command(server.command_sender, command):
        raise RuntimeError(f"command failed: {command}")


@contextlib.contextmanager
def _empty_inventory(server, bot):
    server.dispatch_command(server.command_sender, f"clear {bot.name}")
    try:
        yield server.get_player(bot.name).inventory
    finally:
        server.dispatch_command(server.command_sender, f"clear {bot.name}")


async def test_vanilla_give_shows_in_the_inventory(env, server, bot):
    with _empty_inventory(server, bot) as inventory:
        assert inventory.is_empty
        _run(server, f"give {bot.name} diamond 3")
        env.assert_player_has_item(bot.name, "diamond", quantity=3)
        item = inventory.get_item(0)
        assert (item.type, item.amount) == ("minecraft:diamond", 3)
        stacks = [stack for stack in inventory.contents if stack is not None]
        assert [(stack.type, stack.amount) for stack in stacks] == [("minecraft:diamond", 3)]
        assert not inventory.is_empty
        inventory.clear()
        assert inventory.is_empty
        env.assert_player_has_item(bot.name, "diamond", is_present=False)


async def test_add_item_places_the_item_where_vanilla_sees_it(env, server, bot):
    with _empty_inventory(server, bot) as inventory:
        leftover = inventory.add_item(ItemStack("minecraft:diamond", 5))
        assert leftover == {}
        env.assert_player_has_item(bot.name, "diamond", location="slot.hotbar", slot=0, quantity=5)


@pytest.mark.parametrize(
    "index, location, slot",
    [
        (0, "slot.hotbar", 0),
        (8, "slot.hotbar", 8),
        (9, "slot.inventory", 0),
        (20, "slot.inventory", 11),
        (35, "slot.inventory", 26),
    ],
)
async def test_set_item_puts_the_item_in_that_slot_for_vanilla(env, server, bot, index, location, slot):
    with _empty_inventory(server, bot) as inventory:
        item = ItemStack("minecraft:emerald", 4)
        inventory.set_item(index, item)
        env.assert_player_has_item(bot.name, "emerald", location=location, slot=slot, quantity=4)
        assert inventory.first(item) == index


async def test_set_item_to_none_empties_the_slot_for_vanilla(env, server, bot):
    with _empty_inventory(server, bot) as inventory:
        inventory.set_item(20, ItemStack("minecraft:diamond", 2))
        env.assert_player_has_item(bot.name, "diamond", location="slot.inventory", slot=11)
        inventory.set_item(20, None)
        env.assert_player_has_item(bot.name, "diamond", location="slot.inventory", slot=11, is_present=False)
        env.assert_player_has_item(bot.name, "diamond", is_present=False)


async def test_iterating_visits_every_slot(server, bot):
    with _empty_inventory(server, bot) as inventory:
        _run(server, f"replaceitem entity {bot.name} slot.hotbar 3 diamond 2")
        items = list(inventory)
        assert len(items) == inventory.size == 36
        assert (items[3].type, items[3].amount) == ("minecraft:diamond", 2)
        assert [index for index, item in enumerate(items) if item is not None] == [3]


async def test_indexing_past_the_end_raises_index_error(server, bot):
    with _empty_inventory(server, bot) as inventory:
        size = inventory.size
        with pytest.raises(IndexError):
            inventory[size]
        with pytest.raises(IndexError):
            inventory[-1]
        with pytest.raises(IndexError):
            inventory[size] = ItemStack("minecraft:stone")
        with pytest.raises(IndexError):
            inventory[-1] = ItemStack("minecraft:stone")


async def test_vanilla_main_hand_item_shows_in_item_in_main_hand(server, bot):
    with _empty_inventory(server, bot) as inventory:
        assert inventory.item_in_main_hand is None
        _run(server, f"replaceitem entity {bot.name} slot.weapon.mainhand 0 diamond_sword 1")
        item = inventory.item_in_main_hand
        assert (item.type, item.amount) == ("minecraft:diamond_sword", 1)


async def test_vanilla_off_hand_item_shows_in_item_in_off_hand(server, bot):
    with _empty_inventory(server, bot) as inventory:
        assert inventory.item_in_off_hand is None
        _run(server, f"replaceitem entity {bot.name} slot.weapon.offhand 0 shield 1")
        item = inventory.item_in_off_hand
        assert (item.type, item.amount) == ("minecraft:shield", 1)


async def test_inventories_kept_after_the_player_left_raise(env, server, bot):
    player = server.get_player(bot.name)
    inventory = player.inventory
    ender_chest = player.ender_chest
    await env.leave_bot(bot)
    with pytest.raises(RuntimeError, match="no longer valid"):
        inventory.get_item(0)
    with pytest.raises(RuntimeError, match="no longer valid"):
        ender_chest.get_item(0)
