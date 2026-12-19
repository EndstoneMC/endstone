import contextlib

import pytest
from endstone_test import listen, run_command

from endstone.event import PlayerPickupExperienceEvent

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
async def test_orb_pickup_fires_the_event_with_the_orb(env, server, bot):
    received = []
    before = server.get_player(bot.name).total_exp

    def record(event):
        received.append((event.player.name, event.experience_orb.runtime_id))

    with _survival_bot(env, bot):
        with listen(PlayerPickupExperienceEvent, record):
            orb_id = env.spawn(XP_ORB, SPAWN).runtime_id
            await env.until(lambda: received)
        await env.until(lambda: server.get_player(bot.name).total_exp > before)
    assert received[0] == (bot.name, orb_id)


@pytest.mark.max_ticks(100)
async def test_cancelled_pickup_gives_the_bot_no_experience(env, server, bot):
    attempts = []
    before = server.get_player(bot.name).total_exp

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with _survival_bot(env, bot):
        with listen(PlayerPickupExperienceEvent, cancel):
            env.spawn(XP_ORB, SPAWN)
            await env.until(lambda: attempts)
            await env.idle(20)
    assert server.get_player(bot.name).total_exp == before


@pytest.mark.max_ticks(100)
async def test_cancelled_pickup_keeps_the_orb_until_a_later_touch_collects_it(env, server, bot):
    attempts = []
    before = server.get_player(bot.name).total_exp

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with _survival_bot(env, bot):
        with listen(PlayerPickupExperienceEvent, cancel):
            env.spawn(XP_ORB, SPAWN)
            await env.until(lambda: attempts)
            await env.idle(20)
            env.assert_entity_present_in_area(XP_ORB)
        await env.until(lambda: server.get_player(bot.name).total_exp > before)
    env.assert_entity_present_in_area(XP_ORB, is_present=False)
