from endstone_test import listen

from endstone import GameMode
from endstone.event import PlayerGameModeChangeEvent


def test_gamemode_command_fires_the_event_with_the_new_mode(env, server, bot):
    changes = []

    def record(event):
        changes.append((event.player.name, event.new_game_mode))

    try:
        with listen(PlayerGameModeChangeEvent, record):
            assert server.dispatch_command(server.command_sender, f"gamemode survival {bot.name}")
        assert changes == [(bot.name, GameMode.SURVIVAL)]
        env.assert_game_mode(bot.name, GameMode.SURVIVAL)
    finally:
        server.dispatch_command(server.command_sender, f"gamemode creative {bot.name}")


def test_cancelled_game_mode_change_keeps_the_bot_creative(env, server, bot):
    cancelled = []

    def cancel(event):
        event.cancel()
        cancelled.append(event)

    try:
        with listen(PlayerGameModeChangeEvent, cancel):
            server.dispatch_command(server.command_sender, f"gamemode survival {bot.name}")
        assert cancelled
        env.assert_game_mode(bot.name, GameMode.CREATIVE)
    finally:
        server.dispatch_command(server.command_sender, f"gamemode creative {bot.name}")
