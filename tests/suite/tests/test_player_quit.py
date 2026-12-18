import pytest
from endstone_test import listen

from endstone.event import PlayerQuitEvent
from endstone.form import MessageForm


async def test_disconnect_fires_quit_for_the_bot(env, bot):
    quits = []

    def record(event):
        quits.append(event.player.name)

    with listen(PlayerQuitEvent, record):
        bot.disconnect()
        await env.until(lambda: quits)
        await env.idle(5)
    assert quits == [bot.name]


async def test_player_kept_past_quit_raises_instead_of_crashing(env, server, bot):
    kept = []

    def keep(event):
        kept.append(event.player)

    with listen(PlayerQuitEvent, keep):
        bot.disconnect()
        await env.until(lambda: kept)
        await env.until(lambda: all(player.name != bot.name for player in server.online_players))
        await env.idle(5)
    with pytest.raises(RuntimeError, match="no longer valid"):
        kept[0].name


@pytest.mark.max_ticks(100)
async def test_open_form_close_callback_runs_before_quit(env, server, bot):
    order = []

    server.get_player(bot.name).send_form(MessageForm(on_close=lambda player: order.append("close")))
    with listen(PlayerQuitEvent, lambda event: order.append("quit")):
        bot.disconnect()
        await env.until(lambda: "quit" in order)
        await env.idle(5)
    assert order == ["close", "quit"]
