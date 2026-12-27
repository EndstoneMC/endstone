from endstone_test import listen, run_command

from endstone.event import PlayerRespawnEvent
from endstone.level import Dimension

END_EXIT = (8, 100, 8)


async def test_respawn_after_death_fires_the_event_and_revives_the_bot(env, bot):
    respawns = []

    def record(event):
        respawns.append((event.player.name, event.respawn_reason))

    assert run_command(f"gamemode survival {bot.name}")
    try:
        assert run_command(f"kill {bot.name}")
        await env.until(lambda: env.assert_player_alive(bot.name, is_alive=False))
        with listen(PlayerRespawnEvent, record):
            bot.respawn()
            await env.until(lambda: respawns)
            await env.until(lambda: env.assert_player_alive(bot.name))
            await env.idle(5)
    finally:
        run_command(f"gamemode creative {bot.name}")
    assert respawns == [(bot.name, PlayerRespawnEvent.RespawnReason.DEATH)]


async def test_end_exit_portal_respawns_the_bot_in_the_overworld(env, bot):
    respawns = []

    def record(event):
        respawns.append((event.player.name, event.respawn_reason))

    x, y, z = END_EXIT
    assert run_command(f"execute in the_end run teleport {bot.name} {x} {y} {z + 4}")
    await env.until(lambda: env.assert_in_dimension(bot.name, Dimension.THE_END))
    await env.until(lambda: run_command(f"execute in the_end run setblock {x} {y} {z} end_portal"))
    try:
        with listen(PlayerRespawnEvent, record):
            assert run_command(f"execute in the_end run teleport {bot.name} {x + 0.5} {y} {z + 0.5}")
            await env.until(lambda: respawns)
            await env.until(lambda: env.assert_in_dimension(bot.name, Dimension.OVERWORLD))
            await env.idle(5)
    finally:
        run_command(f"execute in the_end run setblock {x} {y} {z} air")
    assert respawns == [(bot.name, PlayerRespawnEvent.RespawnReason.END_PORTAL)]
