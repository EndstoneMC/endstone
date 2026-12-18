import pytest
from endstone_test import listen

from endstone.boss import BarColor, BarStyle
from endstone.event import PlayerQuitEvent


@pytest.mark.parametrize("progress", [-1.0, -0.01, 1.01, 2.0])
def test_progress_outside_zero_to_one_is_rejected(server, progress):
    boss_bar = server.create_boss_bar("title", BarColor.GREEN, BarStyle.SOLID)
    with pytest.raises(ValueError):
        boss_bar.progress = progress


@pytest.mark.max_ticks(100)
async def test_kept_player_survives_broadcast_and_boss_bar_update(env, server, bot):
    kept = []
    boss_bar = server.create_boss_bar("title", BarColor.GREEN, BarStyle.SOLID)

    with listen(PlayerQuitEvent, lambda event: kept.append(event.player)):
        bot.disconnect()
        await env.until(lambda: kept)
        await env.idle(5)
    boss_bar.add_player(kept[0])
    boss_bar.progress = 0.5
    server.broadcast_message("after quit")
    await env.idle(5)
    assert not kept[0].is_valid
