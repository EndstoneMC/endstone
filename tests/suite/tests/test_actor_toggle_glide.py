import bedrock_protocol as bp
import pytest
from endstone_test import listen, run_command
from endstone_test.bot.bot import GLIDE_TICKS_BEFORE_STOP
from endstone_test.bot.client import bit

from endstone.event import ActorToggleGlideEvent

SKY = (8, 15, 8)
MIN_GLIDE_TICKS = GLIDE_TICKS_BEFORE_STOP + 1


@pytest.mark.max_ticks(100)
async def test_starting_and_stopping_a_glide_fires_the_event_with_each_state(env, bot):
    toggles = []

    def record(event):
        toggles.append((event.actor.name, event.is_gliding))

    assert run_command(f"gamemode survival {bot.name}")
    try:
        assert run_command(f"replaceitem entity {bot.name} slot.armor.chest 0 elytra")
        x, y, z = env.world_block_location(SKY)
        assert run_command(f"teleport {bot.name} {x} {y} {z}")
        await env.until(lambda: abs(bot.position[1] - y) < 1)
        with listen(ActorToggleGlideEvent, record):
            bot.glide()
            await env.until(lambda: toggles)
            await env.idle(MIN_GLIDE_TICKS)
            bot.stop_gliding()
            await env.until(lambda: len(toggles) >= 2)
    finally:
        run_command(f"gamemode creative {bot.name}")
        run_command(f"clear {bot.name}")
    assert toggles == [(bot.name, True), (bot.name, False)]


async def test_landing_from_a_glide_fires_the_event_with_each_state(env, bot):
    toggles = []

    def record(event):
        toggles.append((event.actor.name, event.is_gliding))

    assert run_command(f"gamemode survival {bot.name}")
    try:
        assert run_command(f"replaceitem entity {bot.name} slot.armor.chest 0 elytra")
        x, y, z = env.world_block_location((8, 6, 8))
        assert run_command(f"teleport {bot.name} {x} {y} {z}")
        await env.until(lambda: abs(bot.position[1] - y) < 1)
        with listen(ActorToggleGlideEvent, record):
            bot.glide()
            await env.until(lambda: len(toggles) >= 2)
    finally:
        run_command(f"gamemode creative {bot.name}")
        run_command(f"clear {bot.name}")
    assert toggles == [(bot.name, True), (bot.name, False)]


@pytest.mark.max_ticks(100)
async def test_cancelled_glide_keeps_the_player_falling(env, bot):
    toggles = []

    def cancel(event):
        toggles.append(event.is_gliding)
        event.cancel()

    assert run_command(f"gamemode survival {bot.name}")
    try:
        assert run_command(f"replaceitem entity {bot.name} slot.armor.chest 0 elytra")
        x, y, z = env.world_block_location((8, 6, 8))
        assert run_command(f"teleport {bot.name} {x} {y} {z}")
        await env.until(lambda: abs(bot.position[0] - x) < 1 and abs(bot.position[2] - z) < 1)
        with listen(ActorToggleGlideEvent, cancel):
            bot.glide()
            await env.until(lambda: toggles)
            await env.idle(20)
            assert not bit(bot.metadata[bp.ActorDataIDs.RESERVED_0], bp.ActorFlags.GLIDING)
    finally:
        run_command(f"gamemode creative {bot.name}")
        run_command(f"clear {bot.name}")
    assert toggles == [True]
