import contextlib

import pytest
from endstone_test import listen, run_command

from endstone.event import PlayerExpChangeEvent

SPAWN = (8, 1, 8)
XP_ORB = "minecraft:xp_orb"


@contextlib.contextmanager
def _survival_bot(env, bot):
    x, y, z = env.world_block_location(SPAWN)
    run_command(f"teleport {bot.name} {x} {y} {z}")
    run_command(f"gamemode survival {bot.name}")
    try:
        yield
    finally:
        run_command(f"gamemode creative {bot.name}")


@pytest.mark.max_ticks(100)
async def test_orb_pickup_fires_the_event_and_a_changed_amount_is_gained(env, server, bot):
    received = []
    before = server.get_player(bot.name).total_exp

    def double(event):
        received.append((event.player.name, event.amount, event.source.runtime_id))
        event.amount = event.amount * 2

    with _survival_bot(env, bot):
        with listen(PlayerExpChangeEvent, double):
            orb_id = env.spawn(XP_ORB, SPAWN).runtime_id
            await env.until(lambda: received)
        await env.until(lambda: server.get_player(bot.name).total_exp > before)
    name, amount, source_id = received[0]
    assert name == bot.name
    assert source_id == orb_id
    assert amount > 0
    assert server.get_player(bot.name).total_exp - before == amount * 2
