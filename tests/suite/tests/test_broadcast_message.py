import pytest
from endstone_test import listen

from endstone.event import BroadcastMessageEvent

MESSAGE = "broadcast for the bot"


def _received_by_bot(bot):
    return [packet for packet in bot.messages if MESSAGE in repr(packet.body)]


@pytest.mark.max_ticks(100)
async def test_recipient_removed_from_the_event_does_not_receive_the_broadcast(env, server, bot):
    def drop_bot(event):
        for recipient in list(event.recipients):
            if recipient.name == bot.name:
                event.recipients.discard(recipient)

    with listen(BroadcastMessageEvent, drop_bot):
        server.broadcast_message(MESSAGE)
        await env.idle(20)
    assert _received_by_bot(bot) == []


@pytest.mark.max_ticks(100)
async def test_broadcast_reaches_the_bot_when_no_recipient_is_removed(env, server, bot):
    server.broadcast_message(MESSAGE)
    await env.until(lambda: _received_by_bot(bot))
