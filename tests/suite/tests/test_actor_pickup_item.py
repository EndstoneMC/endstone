import contextlib

import pytest
from endstone_test import listen, run_command

from endstone.event import ActorPickupItemEvent

STACK = (8, 1, 0)
BOOKS = "minecraft:book"


@contextlib.contextmanager
def _survival_bot_beside_a_stack_of_three_books(env, bot):
    run_command(f"clear {bot.name}")
    assert run_command(f"gamemode survival {bot.name}")
    env.set_block_type("minecraft:chest", STACK)
    try:
        x, y, z = env.world_block_location(STACK)
        assert run_command(f"replaceitem block {x} {y} {z} slot.container 0 {BOOKS} 3")
        assert run_command(f"setblock {x} {y} {z} air destroy")
        yield x + 0.5, y, z + 0.5
    finally:
        run_command("kill @e[type=item]")
        assert run_command(f"gamemode creative {bot.name}")
        run_command(f"clear {bot.name}")


def _teleport_onto_the_stack(bot, location):
    assert run_command(f"teleport {bot.name} {location[0]} {location[1]} {location[2]}")


def _leave_room_for_two_books(bot):
    for slot in range(1, 9):
        assert run_command(f"replaceitem entity {bot.name} slot.hotbar {slot} {BOOKS} 64")
    for slot in range(27):
        assert run_command(f"replaceitem entity {bot.name} slot.inventory {slot} {BOOKS} 64")
    assert run_command(f"replaceitem entity {bot.name} slot.hotbar 0 {BOOKS} 62")


@pytest.mark.max_ticks(100)
async def test_pickup_of_a_stack_that_fits_reports_nothing_remaining(env, server, bot):
    picked = []

    def record(event):
        stack = event.item.item_stack
        if str(stack.type.id) != BOOKS:
            return
        picked.append((event.actor.name, str(stack.type.id), stack.amount, event.remaining))

    with listen(ActorPickupItemEvent, record):
        with _survival_bot_beside_a_stack_of_three_books(env, bot) as location:
            _teleport_onto_the_stack(bot, location)
            await env.until(lambda: picked)
            await env.until(lambda: env.assert_player_has_item(bot.name, "book", quantity=3))
    assert picked == [(bot.name, BOOKS, 3, 0)]


@pytest.mark.max_ticks(100)
async def test_pickup_with_room_for_part_of_a_stack_reports_the_rest_remaining(env, server, bot):
    picked = []

    def record(event):
        stack = event.item.item_stack
        if str(stack.type.id) == BOOKS:
            picked.append((event.actor.name, stack.amount, event.remaining))

    with listen(ActorPickupItemEvent, record):
        with _survival_bot_beside_a_stack_of_three_books(env, bot) as location:
            _leave_room_for_two_books(bot)
            _teleport_onto_the_stack(bot, location)
            await env.until(lambda: picked)
            await env.until(
                lambda: env.assert_player_has_item(bot.name, "book", location="slot.hotbar", slot=0, quantity=64)
            )
            env.assert_entity_present("item", STACK, search_distance=2)
    assert picked[0] == (bot.name, 3, 1)


@pytest.mark.max_ticks(100)
async def test_cancelled_pickup_leaves_the_item_on_the_ground(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with listen(ActorPickupItemEvent, cancel):
        with _survival_bot_beside_a_stack_of_three_books(env, bot) as location:
            _teleport_onto_the_stack(bot, location)
            await env.until(lambda: attempts)
            await env.idle(20)
            env.assert_entity_present("item", STACK, search_distance=2)
            env.assert_player_has_item(bot.name, "book", is_present=False)
