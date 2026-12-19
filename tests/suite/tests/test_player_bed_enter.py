import contextlib

import pytest
from endstone_test import listen

from endstone.event import PlayerBedEnterEvent

BED = (3, 1, 3)
ZOMBIE = "minecraft:zombie"
ZOMBIE_POS = (5, 1, 5)
ZOMBIE_TAG = "suite_bed_zombie"
WORLD_DIFFICULTY = "easy"
OCCUPIED_BED = 'minecraft:bed ["head_piece_bit"=true,"occupied_bit"=true]'


def _run(server, command):
    if not server.dispatch_command(server.command_sender, command):
        raise RuntimeError(f"command failed: {command}")


@contextlib.contextmanager
def _bed_at_midnight(env, server):
    _run(server, "time set midnight")
    try:
        _run(server, "gamerule dodaylightcycle false")
        env.set_block_type("minecraft:bed", BED)
        yield
    finally:
        _run(server, "gamerule dodaylightcycle true")
        _run(server, "time set day")


@pytest.mark.max_ticks(100)
async def test_right_clicking_a_bed_at_night_fires_the_event_and_sleeps(env, server, bot):
    entered = []

    def record(event):
        entered.append((event.player.name, event.bed.type))

    with _bed_at_midnight(env, server):
        await env.until(lambda: bot.block_runtime_id(BED) is not None)
        bot.selected_slot_index = 0
        with listen(PlayerBedEnterEvent, record):
            bot.interact_with_block(BED, direction=1)
            await env.until(lambda: entered)
        env.assert_block_present(OCCUPIED_BED, BED)
    assert entered == [(bot.name, "minecraft:bed")]


@pytest.mark.max_ticks(100)
async def test_cancelled_bed_enter_leaves_the_bed_free(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with _bed_at_midnight(env, server):
        await env.until(lambda: bot.block_runtime_id(BED) is not None)
        bot.selected_slot_index = 0
        with listen(PlayerBedEnterEvent, cancel):
            bot.interact_with_block(BED, direction=1)
            await env.until(lambda: attempts)
            await env.idle(20)
        env.assert_block_present(OCCUPIED_BED, BED, is_present=False)


@pytest.mark.max_ticks(100)
async def test_survival_player_is_refused_a_bed_near_a_monster(env, server, bot):
    entered = []

    def record(event):
        entered.append(event)

    _run(server, f"gamemode survival {bot.name}")
    _run(server, "difficulty normal")
    try:
        with _bed_at_midnight(env, server):
            zombie = env.spawn(ZOMBIE, ZOMBIE_POS)
            assert zombie is not None
            assert zombie.add_scoreboard_tag(ZOMBIE_TAG)
            try:
                await env.until(lambda: bot.block_runtime_id(BED) is not None)
                bot.selected_slot_index = 0
                with listen(PlayerBedEnterEvent, record):
                    bot.interact_with_block(BED, direction=1)
                    await env.idle(20)
                env.assert_block_present(OCCUPIED_BED, BED, is_present=False)
            finally:
                server.dispatch_command(server.command_sender, f"kill @e[tag={ZOMBIE_TAG}]")
    finally:
        _run(server, f"difficulty {WORLD_DIFFICULTY}")
        _run(server, f"gamemode creative {bot.name}")
    assert entered == []
