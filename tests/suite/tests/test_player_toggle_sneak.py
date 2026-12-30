import bedrock_protocol as bp
import pytest
from endstone_test import listen
from endstone_test.bot.client import bit

from endstone.event import PlayerToggleSneakEvent


@pytest.mark.max_ticks(100)
async def test_pressing_and_releasing_sneak_fires_the_event_with_each_state(env, bot):
    toggles = []

    def record(event):
        toggles.append((event.player.name, event.is_sneaking))

    with listen(PlayerToggleSneakEvent, record):
        bot.is_sneaking = True
        await env.until(lambda: toggles)
        bot.is_sneaking = False
        await env.until(lambda: len(toggles) >= 2)
    assert toggles == [(bot.name, True), (bot.name, False)]


@pytest.mark.max_ticks(100)
async def test_kicking_the_player_from_the_event_keeps_the_server_running(env, bot):
    kicks = []

    def kick(event):
        kicks.append(event.player.name)
        event.player.kick("kicked while sneaking")

    with listen(PlayerToggleSneakEvent, kick):
        bot.is_sneaking = True
        await env.until(lambda: bot.kicked is not None)
    await env.idle(20)
    assert kicks == [bot.name]


@pytest.mark.max_ticks(200)
async def test_cancelled_sneak_fires_once_per_press_and_keeps_the_player_standing(env, bot):
    toggles = []

    def cancel(event):
        toggles.append(event.is_sneaking)
        event.cancel()

    with listen(PlayerToggleSneakEvent, cancel):
        bot.is_sneaking = True
        await env.until(lambda: toggles)
        await env.idle(20)
        assert toggles == [True]
        assert not bit(bot.metadata[bp.ActorDataIDs.RESERVED_0], bp.ActorFlags.SNEAKING)
        bot.is_sneaking = False
        await env.idle(10)
        bot.is_sneaking = True
        await env.until(lambda: len(toggles) >= 2)
        await env.idle(20)
    assert toggles == [True, True]
