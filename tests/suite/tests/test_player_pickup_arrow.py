import contextlib

import pytest
from endstone_test import listen, run_command

from endstone.event import PlayerPickupArrowEvent
from endstone.level import Location

POS = (8, 1, 8)
LANDING_TICKS = 20
PROJECTILES = [("minecraft:arrow", "arrow"), ("minecraft:thrown_trident", "trident")]


def _spawn(env, server, projectile):
    if projectile == "minecraft:arrow":
        return env.spawn(projectile, POS)
    x, y, z = env.world_block_location(POS)
    dimension = server.level.get_dimension("overworld")
    return dimension.spawn_actor(Location(dimension, x + 0.5, y, z + 0.5), projectile)


def _teleport_onto_the_projectile(env, bot):
    x, y, z = env.world_block_location(POS)
    assert run_command(f"teleport {bot.name} {x + 0.5} {y} {z + 0.5}")


def _fill_the_inventory(bot):
    for slot in range(9):
        assert run_command(f"replaceitem entity {bot.name} slot.hotbar {slot} minecraft:cobblestone 64")
    for slot in range(27):
        assert run_command(f"replaceitem entity {bot.name} slot.inventory {slot} minecraft:cobblestone 64")


@contextlib.contextmanager
def _survival_bot(bot):
    run_command(f"clear {bot.name}")
    assert run_command(f"gamemode survival {bot.name}")
    try:
        yield
    finally:
        assert run_command(f"gamemode creative {bot.name}")
        run_command(f"clear {bot.name}")


@pytest.mark.max_ticks(150)
@pytest.mark.parametrize(("projectile", "item"), PROJECTILES)
async def test_pickup_fires_the_event_with_the_projectile(env, server, bot, projectile, item):
    received = []

    def record(event):
        received.append((event.player.name, event.arrow.type))

    with _survival_bot(bot):
        with listen(PlayerPickupArrowEvent, record):
            _spawn(env, server, projectile)
            await env.idle(LANDING_TICKS)
            _teleport_onto_the_projectile(env, bot)
            await env.until(lambda: received)
            await env.until(lambda: env.assert_player_has_item(bot.name, item))
    assert received == [(bot.name, projectile)]


@pytest.mark.max_ticks(150)
@pytest.mark.parametrize(("projectile", "item"), PROJECTILES)
async def test_cancelled_pickup_leaves_the_projectile_in_the_world(env, server, bot, projectile, item):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with _survival_bot(bot):
        with listen(PlayerPickupArrowEvent, cancel):
            _spawn(env, server, projectile)
            await env.idle(LANDING_TICKS)
            _teleport_onto_the_projectile(env, bot)
            await env.until(lambda: attempts)
            await env.idle(20)
            env.assert_entity_present_in_area(projectile)
            env.assert_player_has_item(bot.name, item, is_present=False)


@pytest.mark.max_ticks(150)
@pytest.mark.parametrize(("projectile", "item"), PROJECTILES)
async def test_pickup_with_a_full_inventory_fires_no_event(env, server, bot, projectile, item):
    attempts = []

    with _survival_bot(bot):
        _fill_the_inventory(bot)
        with listen(PlayerPickupArrowEvent, attempts.append):
            _spawn(env, server, projectile)
            await env.idle(LANDING_TICKS)
            _teleport_onto_the_projectile(env, bot)
            await env.idle(40)
            env.assert_entity_present_in_area(projectile)
            env.assert_player_has_item(bot.name, item, is_present=False)
    assert attempts == []
