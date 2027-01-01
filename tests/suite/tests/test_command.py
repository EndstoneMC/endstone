import contextlib
import uuid

import pytest

from endstone.command import CommandExecutor, CommandSenderWrapper
from endstone.lang import Translatable


class ArgsRecorder(CommandExecutor):
    def __init__(self):
        CommandExecutor.__init__(self)
        self.seen = []

    def on_command(self, sender, command, args):
        self.seen.append(list(args))
        return True


class DispatchesThroughSender(CommandExecutor):
    def __init__(self, server):
        CommandExecutor.__init__(self)
        self.server = server
        self.results = []

    def on_command(self, sender, command, args):
        sender.send_message("sent during the command")
        self.results.append(self.server.dispatch_command(sender, "list"))
        return True


def _text(server, message):
    return server.language.translate(message.text, message.params) if isinstance(message, Translatable) else message


@contextlib.contextmanager
def executor_set(server, name, executor=None):
    command = server.get_plugin_command(name)
    previous = command.executor
    executor = executor or ArgsRecorder()
    command.executor = executor
    try:
        yield executor
    finally:
        command.executor = previous


def test_dispatch_runs_the_executor_set_on_the_command(server):
    with executor_set(server, "blockcommand") as recorder:
        assert server.dispatch_command(server.command_sender, "blockcommand stone")
    assert recorder.seen == [["stone"]]


def test_wrapper_captures_vanilla_command_output(server):
    messages = []
    errors = []
    sender = CommandSenderWrapper(
        server.command_sender,
        on_message=messages.append,
        on_error=lambda message: errors.append(_text(server, message)),
    )
    assert server.dispatch_command(sender, "list"), errors
    listed = [message for message in messages if isinstance(message, Translatable)]
    assert [message.text for message in listed][:1] == ["commands.players.list"]
    assert _text(server, listed[0]) == f"There are {len(server.online_players)}/{server.max_players} players online:"
    assert errors == []


def test_wrapper_captures_python_command_output(server):
    class Reply(CommandExecutor):
        def on_command(self, sender, command, args):
            sender.send_message(args[0])
            sender.send_error_message("test error")
            return True

    messages = []
    errors = []
    sender = CommandSenderWrapper(server.command_sender, on_message=messages.append, on_error=errors.append)
    with executor_set(server, "blockcommand", Reply()):
        assert server.dispatch_command(sender, "blockcommand stone"), errors
    assert messages == ["stone"]
    assert errors == ["test error"]


def test_sender_stays_usable_during_a_command_run_through_execute(server):
    with executor_set(server, "blockcommand", DispatchesThroughSender(server)) as executor:
        assert server.dispatch_command(server.command_sender, "execute positioned 0 0 0 run blockcommand stone")
    assert executor.results == [True]


def test_dispatched_vanilla_command_keeps_quoted_spaces(server):
    objective = f"suite_{uuid.uuid4().hex[:8]}"
    try:
        assert server.dispatch_command(server.command_sender, f'scoreboard objectives add {objective} dummy "a  b"')
        assert server.scoreboard.get_objective(objective).display_name == "a  b"
    finally:
        server.dispatch_command(server.command_sender, f"scoreboard objectives remove {objective}")


def test_dispatched_vanilla_command_label_is_normalised(server):
    objective = f"suite_{uuid.uuid4().hex[:8]}"
    try:
        assert server.dispatch_command(server.command_sender, f"/SCOREBOARD   objectives add {objective} dummy")
        assert server.scoreboard.get_objective(objective) is not None
        errors = []
        sender = CommandSenderWrapper(server.command_sender, on_error=errors.append)
        assert server.dispatch_command(sender, f"scoreboard objectives add {objective} dummy")
        assert len(errors) == 1
        assert server.dispatch_command(server.command_sender, f"scoreboard objectives remove {objective}")
        assert server.scoreboard.get_objective(objective) is None
    finally:
        server.dispatch_command(server.command_sender, f"scoreboard objectives remove {objective}")


@pytest.mark.parametrize(
    "command_line, expected",
    [
        ("messagecommand a", ["a"]),
        ("messagecommand a x", ["a", "x"]),
        ("messagecommand b y hello world", ["b", "y", "hello world"]),
    ],
)
def test_optional_arguments_before_a_message_can_be_left_out(server, command_line, expected):
    errors = []
    sender = CommandSenderWrapper(
        server.command_sender,
        on_error=lambda message: errors.append(_text(server, message)),
    )
    with executor_set(server, "messagecommand") as recorder:
        assert server.dispatch_command(sender, command_line), errors
    assert recorder.seen == [expected]


@pytest.mark.parametrize(
    "command_line, expected",
    [
        ("blockcommand stone", ["stone"]),
        (
            'blockcommand standing_sign ["ground_sign_direction"=8]',
            ["standing_sign", '["ground_sign_direction"=8]'],
        ),
    ],
)
def test_block_and_block_states_arrive_as_arguments(server, command_line, expected):
    with executor_set(server, "blockcommand") as recorder:
        assert server.dispatch_command(server.command_sender, command_line)
    assert recorder.seen == [expected]


async def test_dispatch_as_a_player_without_the_permission_returns_false_and_sends_nothing(env, server, bot):
    player = server.get_player(bot.name)
    assert not player.is_op
    seen = len(bot.messages)
    assert not server.dispatch_command(player, "seed")
    await env.idle(5)
    replies = ("commands.seed.success", "commands.generic.unknown")
    assert [packet for packet in bot.messages[seen:] if any(reply in repr(packet.body) for reply in replies)] == []
