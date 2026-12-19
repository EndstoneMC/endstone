from endstone_test import listen, run_command

from endstone.event import PlayerDeathEvent


async def test_kill_command_fires_death_for_the_bot(env, bot):
    deaths = []

    def record(event):
        deaths.append((event.player.name, event.damage_source.type))

    assert run_command(f"gamemode survival {bot.name}")
    try:
        with listen(PlayerDeathEvent, record):
            assert run_command(f"kill {bot.name}")
            await env.until(lambda: deaths)
            await env.idle(5)
    finally:
        run_command(f"gamemode creative {bot.name}")
    assert deaths == [(bot.name, "self_destruct")]
