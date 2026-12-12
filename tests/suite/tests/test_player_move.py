import pytest
from endstone_test import listen

from endstone.event import PlayerMoveEvent

START = (0, 1, 0)
DESTINATION = (3, 1, 0)


def _assert_player_near(env, server, bot, pos, is_near=True):
    x, y, z = env.world_block_location(pos)
    selector = f'@a[name="{bot.name}",x={x},y={y},z={z},r=1.5]'
    if server.dispatch_command(server.command_sender, f"testfor {selector}") != is_near:
        expected = "near" if is_near else "away from"
        raise AssertionError(f"expected {bot.name} {expected} {pos} (world {x} {y} {z})")


@pytest.mark.max_ticks(100)
async def test_walking_fires_the_event_and_moves_the_player(env, server, bot):
    moves = []

    def record(event):
        moves.append((event.player.name, event.from_location.x, event.to_location.x))

    with listen(PlayerMoveEvent, record):
        bot.move_to_location(DESTINATION)
        await env.until(lambda: moves)
    await env.until(lambda: _assert_player_near(env, server, bot, DESTINATION))
    name, from_x, to_x = moves[0]
    assert name == bot.name
    assert to_x > from_x


@pytest.mark.max_ticks(100)
async def test_cancelled_walk_keeps_the_player_where_vanilla_sees_it(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with listen(PlayerMoveEvent, cancel):
        bot.move_to_location(DESTINATION)
        await env.until(lambda: attempts)
        await env.idle(20)
        _assert_player_near(env, server, bot, START)
