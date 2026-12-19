import contextlib

import pytest
from endstone_test import listen

from endstone.event import PlayerExpChangeEvent

SPAWN = (0, 1, 0)
XP_ORB = "minecraft:xp_orb"


@contextlib.contextmanager
def _survival_bot(server, bot):
    server.dispatch_command(server.command_sender, f"gamemode survival {bot.name}")
    try:
        yield
    finally:
        server.dispatch_command(server.command_sender, f"gamemode creative {bot.name}")


@pytest.mark.max_ticks(100)
async def test_orb_pickup_fires_the_event_and_a_changed_amount_is_gained(env, server, bot):
    received = []
    before = server.get_player(bot.name).total_exp

    def double(event):
        received.append((event.player.name, event.amount, event.source.runtime_id))
        event.amount = event.amount * 2

    with _survival_bot(server, bot):
        with listen(PlayerExpChangeEvent, double):
            orb_id = env.spawn(XP_ORB, SPAWN).runtime_id
            await env.until(lambda: received)
        await env.until(lambda: server.get_player(bot.name).total_exp > before)
    name, amount, source_id = received[0]
    assert name == bot.name
    assert source_id == orb_id
    assert amount > 0
    assert server.get_player(bot.name).total_exp - before == amount * 2
