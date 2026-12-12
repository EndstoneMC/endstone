from endstone_test import listen

from endstone.event import ScriptMessageEvent


def record_message(messages):
    def record(event):
        messages.append((event.message_id, event.message, event.sender.name))

    return record


def test_console_scriptevent_reaches_the_event(server):
    messages = []
    with listen(ScriptMessageEvent, record_message(messages)):
        assert server.dispatch_command(server.command_sender, "scriptevent suite:ping hello world")
    assert messages == [("suite:ping", "hello world", server.command_sender.name)]


async def test_player_scriptevent_carries_the_player_as_sender(env, server, bot):
    messages = []
    with listen(ScriptMessageEvent, record_message(messages)):
        assert server.dispatch_command(server.command_sender, f"execute as {bot.name} run scriptevent suite:ping hi")
        await env.until(lambda: messages)
    assert messages == [("suite:ping", "hi", bot.name)]
