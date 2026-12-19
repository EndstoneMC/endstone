from endstone_test import listen, run_command

from endstone.event import ScriptMessageEvent


def record_message(messages):
    def record(event):
        messages.append((event.message_id, event.message, event.sender.name))

    return record


def test_console_scriptevent_reaches_the_event(server):
    messages = []
    with listen(ScriptMessageEvent, record_message(messages)):
        assert run_command("scriptevent suite:ping hello world")
    assert messages == [("suite:ping", "hello world", server.command_sender.name)]


async def test_player_scriptevent_carries_the_player_as_sender(env, bot):
    messages = []
    with listen(ScriptMessageEvent, record_message(messages)):
        assert run_command(f"execute as {bot.name} run scriptevent suite:ping hi")
        await env.until(lambda: messages)
    assert messages == [("suite:ping", "hi", bot.name)]
