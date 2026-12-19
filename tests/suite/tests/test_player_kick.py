import pytest
from endstone_test import listen, run_command

from endstone.event import PlayerKickEvent

REASON = "kicked by the suite"


@pytest.mark.max_ticks(100)
async def test_kick_fires_the_event_and_the_bot_reads_the_reason(env, bot):
    kicks = []

    def record(event):
        kicks.append((event.player.name, event.reason))

    with listen(PlayerKickEvent, record):
        assert run_command(f"kick {bot.name} {REASON}")
        await env.until(lambda: kicks)
    await env.until(lambda: bot.kicked is not None)
    assert kicks == [(bot.name, REASON)]
    assert bot.kicked.messages.message == REASON


@pytest.mark.max_ticks(100)
async def test_cancelled_kick_keeps_the_bot_online(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with listen(PlayerKickEvent, cancel):
        assert run_command(f"kick {bot.name} {REASON}")
        await env.until(lambda: attempts)
        await env.idle(20)
    assert bot.kicked is None
    assert any(player.name == bot.name for player in server.online_players)
