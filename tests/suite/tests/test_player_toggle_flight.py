import pytest
from endstone_test import listen

from endstone.event import PlayerToggleFlightEvent


@pytest.mark.max_ticks(100)
async def test_starting_and_stopping_flight_fires_the_event_with_each_state(env, bot):
    toggles = []

    def record(event):
        toggles.append((event.player.name, event.is_flying))

    with listen(PlayerToggleFlightEvent, record):
        bot.fly()
        await env.until(lambda: toggles)
        bot.stop_flying()
        await env.until(lambda: len(toggles) >= 2)
    assert toggles == [(bot.name, True), (bot.name, False)]
