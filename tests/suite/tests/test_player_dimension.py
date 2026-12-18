import pytest
from endstone_test import listen

from endstone.event import PlayerDimensionChangeEvent
from endstone.level import Dimension


@pytest.mark.parametrize(
    ("command_dimension", "dimension"),
    [("the_end", Dimension.THE_END), ("nether", Dimension.NETHER)],
)
async def test_teleport_to_another_dimension_fires_the_event_with_both_dimensions(
    env, server, bot, command_dimension, dimension
):
    changes = []

    def record(event):
        changes.append((event.player.name, event.from_dimension.id, event.to_dimension.id))

    env.assert_in_dimension(bot.name, Dimension.OVERWORLD)
    with listen(PlayerDimensionChangeEvent, record):
        assert server.dispatch_command(
            server.command_sender, f"execute in {command_dimension} run teleport {bot.name} 0 64 0"
        )
        await env.until(lambda: changes)
        await env.until(lambda: env.assert_in_dimension(bot.name, dimension))
    assert changes == [(bot.name, Dimension.OVERWORLD, dimension)]
