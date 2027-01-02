from types import SimpleNamespace
from unittest.mock import Mock

import pytest

from endstone.event import Event, EventPriority, PacketReceiveEvent, PacketSendEvent, PlayerJoinEvent, event_handler
from endstone.plugin import Plugin


@pytest.fixture
def plugin():
    return SimpleNamespace(name="test", is_enabled=True, _listeners=[], logger=Mock(), server=Mock())


@pytest.mark.parametrize("event_type", [PacketReceiveEvent, PacketSendEvent])
@pytest.mark.parametrize("ids", [[9, 4], []])
def test_filtered_registration(plugin, event_type, ids):
    source = ids.copy()

    class Listener:
        @event_handler(packet_ids=iter(source), priority=EventPriority.HIGH, ignore_cancelled=True)
        def handle(self, event: event_type):
            pass

    source.append(12)
    listener = Listener()
    Plugin.register_events(plugin, listener)
    plugin.server.plugin_manager.register_event.assert_called_once_with(
        event_type.__name__, listener.handle, EventPriority.HIGH, plugin, True, packet_ids=ids
    )


def test_packet_handler_without_filter(plugin):
    class Listener:
        @event_handler
        def handle(self, event: PacketReceiveEvent):
            pass

    listener = Listener()
    Plugin.register_events(plugin, listener)
    plugin.server.plugin_manager.register_event.assert_called_once_with(
        "PacketReceiveEvent", listener.handle, EventPriority.NORMAL, plugin, False
    )


def test_custom_handler_keeps_exact_type_dispatch(plugin):
    calls = []

    class First(Event):
        pass

    class Second(First):
        pass

    class Listener:
        @event_handler
        def handle(self, event: First):
            calls.append(event)

    Plugin.register_events(plugin, Listener())
    name, executor, *_ = plugin.server.plugin_manager.register_event.call_args.args
    assert name == f"{First.__module__}.{First.__qualname__}"
    first = First()
    executor(Second())
    executor(first)
    assert calls == [first]


def test_non_packet_handler_rejects_filter(plugin):
    class Listener:
        @event_handler(packet_ids=[])
        def handle(self, event: PlayerJoinEvent):
            pass

    Plugin.register_events(plugin, Listener())
    plugin.server.plugin_manager.register_event.assert_not_called()
    plugin.logger.error.assert_called_once()


@pytest.mark.parametrize("ids", [[-1], [1.5], [True], ["9"]])
def test_invalid_packet_ids(ids):
    with pytest.raises(ValueError, match="non-negative integers"):
        event_handler(packet_ids=ids)
