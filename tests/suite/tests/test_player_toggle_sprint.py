import bedrock_protocol as bp
import pytest
from endstone_test import listen, run_command
from endstone_test.bot.client import bit

from endstone.event import ActorToggleSwimEvent, PlayerToggleSprintEvent

DESTINATION = (3, 1, 0)
POOL_END = (12, -1, 1)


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


async def enter_pool(env, bot):
    x1, y1, z1 = env.world_block_location((0, -1, 0))
    x2, y2, z2 = env.world_block_location((13, 0, 2))
    assert run_command(f"fill {x1} {y1} {z1} {x2} {y2} {z2} minecraft:water")
    x, y, z = env.world_block_location((2, -1, 1))
    assert run_command(f"teleport {bot.name} {x} {y} {z}")
    await env.until(lambda: abs(bot.position[0] - x) < 1 and abs(bot.position[2] - z) < 1)


@pytest.mark.max_ticks(150)
async def test_cancelled_sprint_fires_once_while_held_and_keeps_the_player_walking(env, bot):
    toggles = []

    def cancel(event):
        toggles.append(event.is_sprinting)
        event.cancel()

    with listen(PlayerToggleSprintEvent, cancel):
        bot.is_sprinting = True
        bot.move_to_location((12, 1, 0))
        await env.until(lambda: toggles)
        await env.idle(20)
        assert not bit(bot.metadata[bp.ActorDataIDs.RESERVED_0], bp.ActorFlags.SPRINTING)
    assert toggles == [True]


@pytest.mark.max_ticks(150)
async def test_sprinting_under_water_starts_a_swim(env, bot):
    await enter_pool(env, bot)
    swims = []

    def record(event):
        swims.append((event.actor.name, event.is_swimming))

    with listen(ActorToggleSwimEvent, record):
        bot.is_sprinting = True
        bot.move_to_location(POOL_END)
        await env.until(lambda: swims)
        await env.until(lambda: bit(bot.metadata.get(bp.ActorDataIDs.RESERVED_0, 0), bp.ActorFlags.SWIMMING))
    assert swims[0] == (bot.name, True)


@pytest.mark.max_ticks(150)
async def test_cancelled_sprint_under_water_starts_no_swim(env, bot):
    await enter_pool(env, bot)
    toggles = []
    swims = []

    def cancel(event):
        toggles.append(event.is_sprinting)
        event.cancel()

    with listen(PlayerToggleSprintEvent, cancel), listen(ActorToggleSwimEvent, swims.append):
        bot.is_sprinting = True
        bot.move_to_location(POOL_END)
        await env.until(lambda: toggles)
        await env.idle(40)
    assert swims == []
    assert not bit(bot.metadata[bp.ActorDataIDs.RESERVED_0], bp.ActorFlags.SWIMMING)
