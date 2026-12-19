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


@pytest.mark.max_ticks(100)
async def test_event_kept_past_its_handler_still_reads(env, server, bot):
    kept = []

    def keep(event):
        kept.append(event)

    with listen(PlayerChatEvent, keep):
        bot.chat(MESSAGE)
        await env.until(lambda: kept)
        await env.idle(20)
    assert kept[0].message == MESSAGE
    assert kept[0].event_name == "PlayerChatEvent"
    assert not kept[0].is_cancelled


@pytest.mark.max_ticks(100)
async def test_recipient_removed_from_the_event_does_not_receive_the_chat(env, server, bot):
    attempts = []

    def drop_bot(event):
        for recipient in list(event.recipients):
            if recipient.name == bot.name:
                event.recipients.discard(recipient)
        attempts.append(event)

    with listen(PlayerChatEvent, drop_bot):
        bot.chat(MESSAGE)
        await env.until(lambda: attempts)
        await env.idle(20)
    assert _broadcast_to_bot(bot) == []


@pytest.mark.max_ticks(100)
async def test_recipients_update_rejects_a_non_player(env, server, bot):
    raised = []

    def update(event):
        try:
            event.recipients.update([object()])
        except TypeError:
            raised.append(True)

    with listen(PlayerChatEvent, update):
        bot.chat(MESSAGE)
        await env.until(lambda: raised)
    assert raised == [True]
