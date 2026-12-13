from endstone_test import listen

from endstone.event import PlayerQuitEvent


async def test_disconnect_fires_quit_for_the_bot(env, bot):
    quits = []

    def record(event):
        quits.append(event.player.name)

    with listen(PlayerQuitEvent, record):
        bot.disconnect()
        await env.until(lambda: quits)
        await env.idle(5)
    assert quits == [bot.name]
