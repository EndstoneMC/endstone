from endstone_test import listen

from endstone.command import CommandSenderWrapper
from endstone.event import UnknownCommandEvent
from endstone.lang import Translatable


def dispatch_unknown(server, command_line):
    errors = []
    sender = CommandSenderWrapper(server.command_sender, on_error=errors.append)
    assert not server.dispatch_command(sender, command_line)
    return errors


def test_unknown_command_reaches_the_event(server):
    seen = []
    with listen(UnknownCommandEvent, lambda event: seen.append((event.command_line, event.message))):
        errors = dispatch_unknown(server, "suite_not_a_command value")
    assert [command_line for command_line, _ in seen] == ["suite_not_a_command value"]
    assert isinstance(seen[0][1], Translatable)
    assert seen[0][1].text == "commands.generic.unknown"
    assert seen[0][1].params == ["suite_not_a_command"]
    assert len(errors) == 1


def test_message_can_be_replaced(server):
    def replace(event):
        event.message = "replaced"

    with listen(UnknownCommandEvent, replace):
        assert dispatch_unknown(server, "suite_not_a_command") == ["replaced"]


def test_message_can_be_cleared(server):
    def clear(event):
        event.message = None

    with listen(UnknownCommandEvent, clear):
        assert dispatch_unknown(server, "suite_not_a_command") == []
