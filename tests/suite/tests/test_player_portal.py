import pytest
from endstone_test import listen

from endstone import GameMode
from endstone.event import PlayerPortalEvent
from endstone.level import Dimension

FRAME_Z = 8
INTERIOR = [(x, y, FRAME_Z) for x in (6, 7) for y in (2, 3, 4)]
FRAME = [(x, y, FRAME_Z) for x in (6, 7) for y in (1, 5)] + [(x, y, FRAME_Z) for x in (5, 8) for y in (2, 3, 4)]
LIGHT_POS = (6, 2, FRAME_Z)
STAND_POS = (6, 2, FRAME_Z)
SURVIVAL_PORTAL_WAIT = 80


def light_portal(env):
    for pos in FRAME:
        env.set_block_type("minecraft:obsidian", pos)
    env.set_block_type("minecraft:fire", LIGHT_POS)


async def remove_portal(env):
    for pos in FRAME:
        env.set_block_type("minecraft:air", pos)
    await env.until(lambda: [env.assert_block_present("minecraft:portal", pos, is_present=False) for pos in INTERIOR])


async def wait_for_portal_blocks(env):
    await env.until(lambda: env.assert_block_present("minecraft:portal", INTERIOR[0]))
    await env.until(lambda: env.assert_block_present("minecraft:portal", INTERIOR[-1]))


def stand_in_portal(env, server, bot):
    x, y, z = env.world_block_location(STAND_POS)
    assert server.dispatch_command(server.command_sender, f"teleport {bot.name} {x + 0.5} {y} {z + 0.5}")


def make_cancelling_listener(env, bot):
    fired = []

    def listener(event):
        fired.append((event.player.name, event.from_location.dimension.type, event.to_location.dimension.type))
        event.cancel()
        env.assert_in_dimension(bot.name, Dimension.Type.OVERWORLD)

    listener.fired = fired
    return listener


async def test_standing_in_a_portal_fires_the_event_before_the_survival_wait_in_creative(env, server, bot):
    env.assert_game_mode(bot.name, GameMode.CREATIVE)
    light_portal(env)
    try:
        await wait_for_portal_blocks(env)
        listener = make_cancelling_listener(env, bot)
        waited = 0
        with listen(PlayerPortalEvent, listener):
            stand_in_portal(env, server, bot)
            while not listener.fired and waited < SURVIVAL_PORTAL_WAIT - 1:
                await env.idle(1)
                waited += 1
        assert listener.fired
        assert listener.fired[0] == (bot.name, Dimension.Type.OVERWORLD, Dimension.Type.NETHER)
    finally:
        await remove_portal(env)


@pytest.mark.max_ticks(500)
async def test_standing_in_a_portal_fires_the_event_only_after_the_survival_wait(env, server, bot):
    light_portal(env)
    try:
        assert server.dispatch_command(server.command_sender, f"gamemode survival {bot.name}")
        env.assert_game_mode(bot.name, GameMode.SURVIVAL)
        await wait_for_portal_blocks(env)
        listener = make_cancelling_listener(env, bot)
        with listen(PlayerPortalEvent, listener):
            stand_in_portal(env, server, bot)
            await env.idle(SURVIVAL_PORTAL_WAIT - 1)
            assert not listener.fired
            await env.until(lambda: listener.fired)
        assert listener.fired[0] == (bot.name, Dimension.Type.OVERWORLD, Dimension.Type.NETHER)
    finally:
        await remove_portal(env)
        server.dispatch_command(server.command_sender, f"gamemode creative {bot.name}")


async def test_cancelled_portal_keeps_the_bot_in_the_overworld(env, server, bot):
    light_portal(env)
    try:
        await wait_for_portal_blocks(env)
        listener = make_cancelling_listener(env, bot)
        with listen(PlayerPortalEvent, listener):
            stand_in_portal(env, server, bot)
            await env.until(lambda: listener.fired)
            await env.idle(20)
        env.assert_in_dimension(bot.name, Dimension.Type.OVERWORLD)
    finally:
        await remove_portal(env)


async def test_teleport_to_another_dimension_fires_no_portal_event(env, server, bot):
    portals = []
    home = env.world_block_location((0, 1, 0))
    with listen(PlayerPortalEvent, lambda event: portals.append(event.player.name)):
        assert server.dispatch_command(server.command_sender, f"execute in nether run teleport {bot.name} 0 64 0")
        await env.until(lambda: env.assert_in_dimension(bot.name, Dimension.Type.NETHER))
        await env.idle(10)
    try:
        assert portals == []
    finally:
        x, y, z = home
        server.dispatch_command(server.command_sender, f"execute in overworld run teleport {bot.name} {x} {y} {z}")
        await env.until(lambda: env.assert_in_dimension(bot.name, Dimension.Type.OVERWORLD))
