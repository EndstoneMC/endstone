import pytest
from endstone_test import listen

from endstone.event import PlayerToggleSprintEvent

DESTINATION = (3, 1, 0)


@pytest.mark.max_ticks(100)
async def test_sprinting_to_a_location_fires_the_event_with_each_state(env, bot):
    toggles = []

    def record(event):
        toggles.append((event.player.name, event.is_sprinting))

    with listen(PlayerToggleSprintEvent, record):
        bot.is_sprinting = True
        bot.move_to_location(DESTINATION)
        await env.until(lambda: len(toggles) >= 2)
    assert toggles == [(bot.name, True), (bot.name, False)]
