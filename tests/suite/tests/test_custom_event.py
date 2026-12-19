import pytest
from endstone_test import environment, listen

from endstone.event import Cancellable, Event, EventPriority, PlayerChatEvent, event_handler


class CustomEvent(Event):
    pass


class CancellableCustomEvent(Event, Cancellable):
    pass


def test_event_name_is_qualified_by_its_module():
    assert CustomEvent().event_name.endswith("test_custom_event.CustomEvent")


def test_listener_receives_the_fired_event(server):
    received = []

    class TestEvent(Event):
        pass

    class Listener:
        @event_handler
        def on_custom(self, event: TestEvent):
            received.append(event)

    environment.plugin.register_events(Listener())
    event = TestEvent()
    server.plugin_manager.call_event(event)
    assert len(received) == 1
    assert received[0] is event


def test_same_named_events_do_not_share_listeners(server):
    def make_event_class():
        class SharedName(Event):
            pass

        return SharedName

    first, second = make_event_class(), make_event_class()
    received = []

    class Listener:
        @event_handler
        def on_first(self, event: first):
            received.append(event)

    environment.plugin.register_events(Listener())
    server.plugin_manager.call_event(second())
    assert received == []
    server.plugin_manager.call_event(first())
    assert len(received) == 1


def test_cancelling_in_a_handler_cancels_the_event(server):
    class TestEvent(Event, Cancellable):
        pass

    class Listener:
        @event_handler
        def on_custom(self, event: TestEvent):
            event.cancel()

    environment.plugin.register_events(Listener())
    event = TestEvent()
    server.plugin_manager.call_event(event)
    assert event.is_cancelled


def test_ignore_cancelled_skips_the_handler_of_a_cancelled_event(server):
    results = []

    class TestEvent(Event, Cancellable):
        pass

    class CancellingListener:
        @event_handler(priority=EventPriority.LOW)
        def on_custom(self, event: TestEvent):
            event.cancel()
            results.append("low")

    class IgnoringListener:
        @event_handler(priority=EventPriority.HIGH, ignore_cancelled=True)
        def on_custom(self, event: TestEvent):
            results.append("high_ignore")

    environment.plugin.register_events(CancellingListener())
    environment.plugin.register_events(IgnoringListener())
    server.plugin_manager.call_event(TestEvent())
    assert results == ["low"]


def test_ignore_cancelled_does_not_skip_a_non_cancellable_event_with_is_cancelled_set(server):
    results = []

    class TestEvent(Event):
        is_cancelled = True

    class Listener:
        @event_handler(ignore_cancelled=True)
        def on_custom(self, event: TestEvent):
            results.append("ran")

    environment.plugin.register_events(Listener())
    server.plugin_manager.call_event(TestEvent())
    assert results == ["ran"]


def test_default_handler_still_runs_for_a_cancelled_event(server):
    results = []

    class TestEvent(Event, Cancellable):
        pass

    class CancellingListener:
        @event_handler(priority=EventPriority.LOW)
        def on_custom(self, event: TestEvent):
            event.cancel()
            results.append("low")

    class DefaultListener:
        @event_handler(priority=EventPriority.HIGH)
        def on_custom(self, event: TestEvent):
            results.append("high_default")

    environment.plugin.register_events(CancellingListener())
    environment.plugin.register_events(DefaultListener())
    event = TestEvent()
    server.plugin_manager.call_event(event)
    assert results == ["low", "high_default"]
    assert event.is_cancelled


def test_custom_cancellable_event_is_a_cancellable():
    assert isinstance(CancellableCustomEvent(), Cancellable)
    assert issubclass(CancellableCustomEvent, Cancellable)
    assert not isinstance(CustomEvent(), Cancellable)


@pytest.mark.max_ticks(100)
async def test_built_in_chat_event_is_a_cancellable(env, bot):
    checked = []

    def check(event):
        checked.append(isinstance(event, Cancellable))

    with listen(PlayerChatEvent, check):
        bot.chat("is it cancellable")
        await env.until(lambda: checked)
    assert checked == [True]
