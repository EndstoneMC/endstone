import contextlib

import pytest
from endstone_test import listen, run_command

from endstone.event import PlayerSetSpawnEvent
from endstone.level import Dimension, Location

Cause = PlayerSetSpawnEvent.Cause
PLAYER = "minecraft:player"
AREA_STAND = (0, 1, 0)
OLD_SPAWN = (12, 1, 12)
NEW_SPAWN = (4, 1, 12)
BED = (3, 1, 3)
NETHER_STAND = (8, 125, 8)
ANCHOR = (8, 125, 10)
CHARGED_ANCHOR = 'minecraft:respawn_anchor ["respawn_anchor_charge"=1]'


def _set_spawn_point(env, bot, pos):
    x, y, z = env.world_block_location(pos)
    assert run_command(f"spawnpoint {bot.name} {x} {y} {z}")


@contextlib.contextmanager
def _spawn_point_cleared_after(bot):
    try:
        yield
    finally:
        run_command(f"clearspawnpoint {bot.name}")


async def _die_and_respawn(env, bot):
    assert run_command(f"gamemode survival {bot.name}")
    try:
        assert run_command(f"kill {bot.name}")
        await env.until(lambda: env.assert_player_alive(bot.name, is_alive=False))
        bot.respawn()
        await env.until(lambda: env.assert_player_alive(bot.name))
    finally:
        run_command(f"gamemode creative {bot.name}")


async def _use_bed(env, bot):
    env.set_block_type("minecraft:bed", BED)
    await env.until(lambda: bot.block_runtime_id(BED) is not None)
    bot.selected_slot_index = 0
    bot.interact_with_block(BED, direction=1)


def _remove_bed(env, pos):
    x, y, z = env.world_block_location(pos)
    assert run_command(f"fill {x - 1} {y} {z - 1} {x + 1} {y} {z + 1} air")


def _clear_nether_room(env):
    x, y, z = env.world_block_location(NETHER_STAND)
    room = f"{x - 2} {y - 1} {z - 2} {x + 2} {y + 2} {z + 1}"
    return run_command(f"execute in nether run fill {room} air") or run_command(
        f"execute in nether run testforblock {x} {y} {z} air"
    )


def _cancel_into(attempts):
    def cancel(event):
        attempts.append((event.player.name, event.cause, event.location, event.is_forced))
        event.cancel()

    return cancel


@pytest.mark.max_ticks(400)
async def test_cancelled_spawnpoint_command_keeps_the_old_spawn_point(env, server, bot):
    attempts = []
    dimension = server.level.get_dimension("overworld")
    old_spawn = Location(dimension, *env.world_block_location(OLD_SPAWN))
    new_spawn = Location(dimension, *env.world_block_location(NEW_SPAWN))
    with _spawn_point_cleared_after(bot):
        _set_spawn_point(env, bot, OLD_SPAWN)
        with listen(PlayerSetSpawnEvent, _cancel_into(attempts)):
            _set_spawn_point(env, bot, NEW_SPAWN)
        assert server.get_player(bot.name).respawn_location == old_spawn
        await _die_and_respawn(env, bot)
        await env.until(lambda: env.assert_entity_present(PLAYER, OLD_SPAWN, search_distance=1))
    assert attempts == [(bot.name, Cause.COMMAND, new_spawn, True)]


@pytest.mark.max_ticks(400)
async def test_cancelled_respawn_location_keeps_the_old_spawn_point(env, server, bot):
    attempts = []
    new_spawn = Location(server.level.get_dimension("overworld"), *env.world_block_location(NEW_SPAWN))
    with _spawn_point_cleared_after(bot):
        _set_spawn_point(env, bot, OLD_SPAWN)
        with listen(PlayerSetSpawnEvent, _cancel_into(attempts)):
            server.get_player(bot.name).set_respawn_location(new_spawn)
        await _die_and_respawn(env, bot)
        await env.until(lambda: env.assert_entity_present(PLAYER, OLD_SPAWN, search_distance=1))
    assert attempts == [(bot.name, Cause.PLUGIN, new_spawn, False)]


@pytest.mark.max_ticks(400)
async def test_respawn_location_set_during_the_spawnpoint_command_has_the_plugin_cause(env, server, bot):
    changes = []
    dimension = server.level.get_dimension("overworld")
    old_spawn = Location(dimension, *env.world_block_location(OLD_SPAWN))
    new_spawn = Location(dimension, *env.world_block_location(NEW_SPAWN))

    def redirect(event):
        changes.append((event.player.name, event.cause, event.location, event.is_forced))
        if event.cause == Cause.COMMAND:
            event.cancel()
            event.player.set_respawn_location(old_spawn, force=True)

    with _spawn_point_cleared_after(bot):
        with listen(PlayerSetSpawnEvent, redirect):
            _set_spawn_point(env, bot, NEW_SPAWN)
        await _die_and_respawn(env, bot)
        await env.until(lambda: env.assert_entity_present(PLAYER, OLD_SPAWN, search_distance=1))
    assert changes == [(bot.name, Cause.COMMAND, new_spawn, True), (bot.name, Cause.PLUGIN, old_spawn, True)]


@pytest.mark.max_ticks(400)
async def test_cancelled_bed_keeps_the_old_spawn_point(env, bot):
    attempts = []
    with _spawn_point_cleared_after(bot):
        _set_spawn_point(env, bot, OLD_SPAWN)
        try:
            with listen(PlayerSetSpawnEvent, _cancel_into(attempts)):
                await _use_bed(env, bot)
                await env.until(lambda: attempts)
            [(name, cause, location, forced)] = attempts
            assert (name, cause, forced) == (bot.name, Cause.BED, False)
            assert location.dimension.get_block_at(location).type == "minecraft:bed"
        finally:
            _remove_bed(env, BED)
        await _die_and_respawn(env, bot)
        await env.until(lambda: env.assert_entity_present(PLAYER, OLD_SPAWN, search_distance=1))


@pytest.mark.max_ticks(400)
async def test_bed_spawn_point_moved_and_forced_by_a_listener_holds_at_respawn(env, server, bot):
    new_spawn = Location(server.level.get_dimension("overworld"), *env.world_block_location(NEW_SPAWN))

    def move(event):
        event.location = new_spawn
        event.is_forced = True

    with _spawn_point_cleared_after(bot):
        try:
            with listen(PlayerSetSpawnEvent, move):
                await _use_bed(env, bot)
                await env.until(lambda: server.get_player(bot.name).respawn_location == new_spawn)
        finally:
            _remove_bed(env, BED)
        await _die_and_respawn(env, bot)
        await env.until(lambda: env.assert_entity_present(PLAYER, NEW_SPAWN, search_distance=1))


@pytest.mark.max_ticks(600)
async def test_cancelled_respawn_anchor_keeps_the_old_spawn_point(env, bot):
    attempts = []
    x, y, z = env.world_block_location(NETHER_STAND)
    ax, ay, az = env.world_block_location(ANCHOR)
    home_x, home_y, home_z = env.world_block_location(AREA_STAND)
    with _spawn_point_cleared_after(bot):
        _set_spawn_point(env, bot, OLD_SPAWN)
        try:
            with listen(PlayerSetSpawnEvent, _cancel_into(attempts)):
                assert run_command(f"execute in nether run teleport {bot.name} {x + 0.5} {y} {z + 0.5}")
                await env.until(lambda: env.assert_in_dimension(bot.name, Dimension.NETHER))
                await env.until(lambda: _clear_nether_room(env))
                floor = f"{x - 2} {y - 1} {z - 2} {x + 2} {y - 1} {z + 2}"
                assert run_command(f"execute in nether run fill {floor} obsidian")
                assert run_command(f"execute in nether run setblock {ax} {ay} {az} {CHARGED_ANCHOR}")
                await env.until(lambda: bot.block_runtime_id(ANCHOR) is not None)
                bot.selected_slot_index = 0
                bot.interact_with_block(ANCHOR, direction=2)
                await env.until(lambda: attempts)
            [(name, cause, location, forced)] = attempts
            assert (name, cause, forced) == (bot.name, Cause.RESPAWN_ANCHOR, False)
            assert location.dimension.get_block_at(location).type == "minecraft:respawn_anchor"
        finally:
            run_command(f"execute in nether run setblock {ax} {ay} {az} air")
            _clear_nether_room(env)
            assert run_command(f"execute in overworld run teleport {bot.name} {home_x + 0.5} {home_y} {home_z + 0.5}")
            await env.until(lambda: env.assert_in_dimension(bot.name, Dimension.OVERWORLD))
        await _die_and_respawn(env, bot)
        await env.until(lambda: env.assert_entity_present(PLAYER, OLD_SPAWN, search_distance=1))


@pytest.mark.max_ticks(800)
async def test_unforced_respawn_location_holds_only_while_its_bed_stands(env, server, bot):
    player = server.get_player(bot.name)
    new_spawn = Location(server.level.get_dimension("overworld"), *env.world_block_location(NEW_SPAWN))
    with _spawn_point_cleared_after(bot):
        player.set_respawn_location(new_spawn)
        assert player.respawn_location is None
        env.set_block_type("minecraft:bed", NEW_SPAWN)
        try:
            assert player.respawn_location == new_spawn
            await _die_and_respawn(env, bot)
            await env.until(lambda: env.assert_entity_present(PLAYER, NEW_SPAWN, search_distance=2))
        finally:
            _remove_bed(env, NEW_SPAWN)
        assert player.respawn_location is None
        await _die_and_respawn(env, bot)
        env.assert_entity_present(PLAYER, NEW_SPAWN, search_distance=1, is_present=False)

        player.set_respawn_location(new_spawn, force=True)
        assert player.respawn_location == new_spawn
        await _die_and_respawn(env, bot)
        await env.until(lambda: env.assert_entity_present(PLAYER, NEW_SPAWN, search_distance=1))


def test_respawn_location_without_a_dimension_raises(server, bot):
    attempts = []
    with listen(PlayerSetSpawnEvent, attempts.append):
        with pytest.raises(ValueError):
            server.get_player(bot.name).set_respawn_location(Location(None, 0, 0, 0))
    assert attempts == []
