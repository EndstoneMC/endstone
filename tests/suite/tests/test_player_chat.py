import pytest
from endstone_test import listen

from endstone.event import PlayerChatEvent

MESSAGE = "hello from the bot"


def _broadcast_to_bot(bot):
    return [packet for packet in bot.messages if MESSAGE in repr(packet.body)]


@pytest.mark.max_ticks(100)
async def test_chat_fires_the_event_and_is_broadcast(env, server, bot):
    chats = []

    def record(event):
        chats.append((event.player.name, event.message))

    with listen(PlayerChatEvent, record):
        bot.chat(MESSAGE)
        await env.until(lambda: chats)
    await env.until(lambda: _broadcast_to_bot(bot))
    assert chats == [(bot.name, MESSAGE)]


@pytest.mark.max_ticks(100)
async def test_cancelled_chat_is_not_broadcast(env, server, bot):
    attempts = []

    def cancel(event):
        event.cancel()
        attempts.append(event)

    with listen(PlayerChatEvent, cancel):
        bot.chat(MESSAGE)
        await env.until(lambda: attempts)
        await env.idle(20)
    assert _broadcast_to_bot(bot) == []
