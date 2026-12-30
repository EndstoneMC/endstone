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


@pytest.mark.max_ticks(100)
async def test_cancelled_flight_needs_a_fresh_double_tap(env, bot):
    toggles = []

    def cancel(event):
        toggles.append(event.is_flying)
        event.cancel()

    updates = len(bot.flying_updates)
    with listen(PlayerToggleFlightEvent, cancel):
        bot.fly()
        bot.fly()
        await env.until(lambda: len(toggles) >= 2)
        await env.until(lambda: False in bot.flying_updates[updates:])
        await env.idle(20)
        assert bot.flying_updates[-1] is False
    assert toggles == [True, True]
