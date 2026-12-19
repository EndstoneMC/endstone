import pytest
from endstone_test import listen

from endstone.event import PlayerLevelChangeEvent


@pytest.mark.max_ticks(100)
async def test_xp_command_fires_the_event_with_the_old_and_new_level(env, server, bot):
    changes = []
    start = server.get_player(bot.name).exp_level

    def record(event):
        changes.append((event.player.name, event.old_level, event.new_level))

    try:
        with listen(PlayerLevelChangeEvent, record):
            assert server.dispatch_command(server.command_sender, f"xp 5L {bot.name}")
            await env.until(lambda: changes)
        assert changes == [(bot.name, start, start + 5)]
    finally:
        server.dispatch_command(server.command_sender, f"xp -5L {bot.name}")
