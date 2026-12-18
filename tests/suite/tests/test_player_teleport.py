import pytest
from endstone_test import listen

from endstone.event import PlayerTeleportEvent
from endstone.level import Dimension, Location

TARGET = (8, 1, 8)
OTHER_TARGET = (4, 1, 8)


def _near(position, world_pos):
    return abs(position[0] - world_pos[0]) < 1 and abs(position[2] - world_pos[2]) < 1


def _teleport(server, bot, world_pos):
    x, y, z = world_pos
    assert server.dispatch_command(server.command_sender, f"teleport {bot.name} {x} {y} {z}")


async def test_teleport_command_fires_event_with_from_and_to(env, server, bot):
    target = env.world_block_location(TARGET)
    start = bot.position
    teleports = []

    def record(event):
        teleports.append(
            (
                event.player.name,
                (event.from_location.x, event.from_location.z),
                (event.to_location.x, event.to_location.z),
            )
        )

    with listen(PlayerTeleportEvent, record):
        _teleport(server, bot, target)
        await env.until(lambda: _near(bot.position, target))
    assert len(teleports) == 1
    name, from_xz, to_xz = teleports[0]
    assert name == bot.name
    assert abs(from_xz[0] - start[0]) < 1 and abs(from_xz[1] - start[2]) < 1
    assert abs(to_xz[0] - target[0]) < 1 and abs(to_xz[1] - target[2]) < 1


async def test_cancelled_teleport_keeps_the_bot_in_place(env, server, bot):
    target = env.world_block_location(TARGET)
    start = bot.position
    cancelled = []

    def cancel(event):
        event.cancel()
        cancelled.append(event)

    with listen(PlayerTeleportEvent, cancel):
        _teleport(server, bot, target)
        await env.until(lambda: cancelled)
        await env.idle(20)
    assert _near(bot.position, start)
    assert not _near(bot.position, target)


async def test_changed_teleport_destination_sends_the_bot_there(env, server, bot):
    target = env.world_block_location(TARGET)
    other = env.world_block_location(OTHER_TARGET)

    def redirect(event):
        destination = event.to_location
        destination.x = other[0]
        destination.z = other[2]
        event.to_location = destination

    with listen(PlayerTeleportEvent, redirect):
        _teleport(server, bot, target)
        await env.until(lambda: _near(bot.position, other))
        await env.idle(20)
    assert _near(bot.position, other)
    assert not _near(bot.position, target)


async def test_teleport_to_a_location_without_a_dimension_raises(env, server, bot):
    start = bot.position
    with pytest.raises(ValueError):
        server.get_player(bot.name).teleport(Location(None, 0, 64, 0))
    await env.idle(5)
    assert _near(bot.position, start)


async def test_changed_teleport_dimension_sends_the_bot_there(env, server, bot):
    target = env.world_block_location(TARGET)
    home = env.world_block_location((0, 1, 0))
    nether = server.level.get_dimension("nether")

    def redirect(event):
        event.to_location = Location(nether, 0, 64, 0)

    try:
        with listen(PlayerTeleportEvent, redirect):
            _teleport(server, bot, target)
            await env.until(lambda: env.assert_in_dimension(bot.name, Dimension.NETHER))
    finally:
        x, y, z = home
        server.dispatch_command(server.command_sender, f"execute in overworld run teleport {bot.name} {x} {y} {z}")
        await env.until(lambda: env.assert_in_dimension(bot.name, Dimension.OVERWORLD))
