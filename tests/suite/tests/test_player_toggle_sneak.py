import pytest
from endstone_test import listen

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
