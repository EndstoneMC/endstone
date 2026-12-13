import contextlib

import pytest
from endstone_test import listen

from endstone.event import PlayerBedLeaveEvent

BED = (3, 1, 3)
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


@pytest.mark.max_ticks(150)
async def test_leaving_the_bed_fires_the_event_and_frees_the_bed(env, server, bot):
    left = []

    def record(event):
        left.append((event.player.name, event.bed.type))

    with _bed_at_midnight(env, server):
        await env.until(lambda: bot.block_runtime_id(BED) is not None)
        bot.selected_slot_index = 0
        bot.interact_with_block(BED, direction=1)
        await env.until(lambda: env.assert_block_present(OCCUPIED_BED, BED))
        with listen(PlayerBedLeaveEvent, record):
            bot.wake()
            await env.until(lambda: left)
        await env.until(lambda: env.assert_block_present(OCCUPIED_BED, BED, is_present=False))
    assert left == [(bot.name, "minecraft:bed")]
