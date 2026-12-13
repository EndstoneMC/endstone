import pytest
from endstone_test import listen

from endstone.event import PlayerJumpEvent

GROUND = (0, 1, 0)


def _assert_player_on_ground(env, server, bot):
    x, y, z = env.world_block_location(GROUND)
    selector = f'@a[name="{bot.name}",x={x},y={y},z={z},dy=0.2,r=1.5]'
    if not server.dispatch_command(server.command_sender, f"testfor {selector}"):
        raise AssertionError(f"expected {bot.name} on the ground at world {x} {y} {z}")


@pytest.mark.max_ticks(100)
async def test_jump_fires_the_event(env, server, bot):
    jumps = []
    await env.until(lambda: server.get_player(bot.name).is_on_ground)

    def record(event):
        jumps.append((event.player.name, event.from_location.y, event.to_location.y))

    with listen(PlayerJumpEvent, record):
        bot.jump()
        await env.until(lambda: jumps)
    name, from_y, to_y = jumps[0]
    assert name == bot.name
    assert to_y > from_y


@pytest.mark.max_ticks(100)
async def test_cancelled_jump_leaves_the_player_on_the_ground(env, server, bot):
    attempts = []
    await env.until(lambda: server.get_player(bot.name).is_on_ground)

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with listen(PlayerJumpEvent, cancel):
        bot.jump()
        await env.until(lambda: attempts)
        await env.idle(20)
        _assert_player_on_ground(env, server, bot)
