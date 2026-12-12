from endstone_test import listen

from endstone.event import PlayerDeathEvent


async def test_kill_command_fires_death_for_the_bot(env, server, bot):
    deaths = []

    def record(event):
        deaths.append((event.player.name, event.damage_source.type))

    assert server.dispatch_command(server.command_sender, f"gamemode survival {bot.name}")
    try:
        with listen(PlayerDeathEvent, record):
            assert server.dispatch_command(server.command_sender, f"kill {bot.name}")
            await env.until(lambda: deaths)
            await env.idle(5)
    finally:
        server.dispatch_command(server.command_sender, f"gamemode creative {bot.name}")
    assert deaths == [(bot.name, "self_destruct")]
