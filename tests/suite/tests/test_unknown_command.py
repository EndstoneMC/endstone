from endstone_test import listen

from endstone.command import CommandSenderWrapper
from endstone.event import UnknownCommandEvent


def test_dispatching_an_unknown_command_reports_it_silently(server):
    seen = []
    errors = []
    sender = CommandSenderWrapper(server.command_sender, on_error=errors.append)
    with listen(UnknownCommandEvent, seen.append):
        assert not server.dispatch_command(sender, "suite_not_a_command value")
    assert seen == []
    assert errors == []
