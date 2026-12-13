import functools
import inspect
import threading
from concurrent.futures import Future
from pathlib import Path

import pytest
from _pytest.monkeypatch import MonkeyPatch

from endstone.plugin import Plugin

from . import environment

DEFAULT_MAX_TICKS = 200
TESTS_DIR = Path(__file__).resolve().parents[2] / "tests"

pytest_started = False


class ServerThreadRunner:
    def __init__(self, plugin, server_thread_id):
        self._plugin = plugin
        self._server_thread_id = server_thread_id

    def run_on_server(self, function, *args, **kwargs):
        if threading.get_ident() == self._server_thread_id:
            return function(*args, **kwargs)
        future = Future()

        def task():
            try:
                future.set_result(function(*args, **kwargs))
            except BaseException as error:
                future.set_exception(error)

        self._plugin.server.scheduler.run_task(self._plugin, task)
        return future.result()

    def run_coroutine_on_server(self, coroutine, max_ticks):
        future = Future()
        ticks = 0

        def step():
            nonlocal ticks
            if ticks >= max_ticks:
                timeout = pytest.fail.Exception(f"Timed out after {ticks} ticks", pytrace=False)
                try:
                    coroutine.throw(timeout)
                except StopIteration:
                    pass
                except BaseException as error:
                    future.set_exception(error)
                    return
                coroutine.close()
                future.set_exception(timeout)
                return
            try:
                coroutine.send(None)
            except StopIteration as stop:
                future.set_result(stop.value)
                return
            except BaseException as error:
                future.set_exception(error)
                return
            ticks += 1
            self._plugin.server.scheduler.run_task(self._plugin, step, delay=1)

        self._plugin.server.scheduler.run_task(self._plugin, step)
        return future.result()

    @pytest.hookimpl(tryfirst=True)
    def pytest_pyfunc_call(self, pyfuncitem):
        function = pyfuncitem.obj
        kwargs = {name: pyfuncitem.funcargs[name] for name in inspect.signature(function).parameters}
        if inspect.iscoroutinefunction(function):
            self.run_coroutine_on_server(function(**kwargs), self._max_ticks(pyfuncitem))
        else:
            self.run_on_server(function, **kwargs)
        return True

    @staticmethod
    def _max_ticks(node):
        marker = node.get_closest_marker("max_ticks")
        return marker.args[0] if marker else DEFAULT_MAX_TICKS

    @pytest.hookimpl(wrapper=True)
    def pytest_fixture_setup(self, fixturedef, request):
        max_ticks = self._max_ticks(request.node)
        with MonkeyPatch.context() as patch:
            patch.setattr(fixturedef, "func", self._on_server(fixturedef.func, max_ticks))
            patch.setattr(request, "addfinalizer", self._finalizer_on_server(request.addfinalizer))
            return (yield)

    def _step_async_generator(self, function, max_ticks, args, kwargs):
        generator = function(*args, **kwargs)
        yield self.run_coroutine_on_server(generator.__anext__(), max_ticks)
        try:
            self.run_coroutine_on_server(generator.__anext__(), max_ticks)
        except StopAsyncIteration:
            return

    def _on_server(self, function, max_ticks):
        run_on_server = self.run_on_server

        if inspect.isasyncgenfunction(function):

            def wrapper(*args, **kwargs):
                yield from self._step_async_generator(function, max_ticks, args, kwargs)

            wrapper.steps_ticks = True

        elif inspect.isgeneratorfunction(function):

            def wrapper(*args, **kwargs):
                generator = function(*args, **kwargs)
                finished = object()
                while True:
                    value = run_on_server(next, generator, finished)
                    if value is finished:
                        return
                    yield value

        else:

            def wrapper(*args, **kwargs):
                return run_on_server(function, *args, **kwargs)

        return wrapper

    @staticmethod
    def _is_async_generator_teardown(finalizer):
        return isinstance(finalizer, functools.partial) and getattr(finalizer.args[0], "steps_ticks", False)

    def _finalizer_on_server(self, add_finalizer):
        def add(finalizer):
            if self._is_async_generator_teardown(finalizer):
                add_finalizer(finalizer)
            else:
                add_finalizer(lambda: self.run_on_server(finalizer))

        return add


class TestPlugin(Plugin):
    prefix = "TestPlugin"
    api_version = "0.11"

    commands = {
        "blockcommand": {
            "description": "Takes a block and optional block states",
            "usages": ["/blockcommand <block: block> [blockStates: block_states]"],
            "permissions": ["endstone_test.command.blockcommand"],
        },
        "messagecommand": {
            "description": "Takes a mode, an optional action and an optional message",
            "usages": [
                "/messagecommand (a|b)<mode: SuiteMessageMode> (x|y)[action: SuiteMessageAction] [msg: message]"
            ],
            "permissions": ["endstone_test.command.messagecommand"],
        },
    }

    permissions = {
        "endstone_test.command.blockcommand": {
            "description": "Allow users to use the /blockcommand command.",
            "default": "op",
        },
        "endstone_test.command.messagecommand": {
            "description": "Allow users to use the /messagecommand command.",
            "default": "op",
        },
    }

    def on_enable(self) -> None:
        global pytest_started
        if pytest_started:
            return
        pytest_started = True
        environment.plugin = self
        self.server.scheduler.run_task(self, self._prepare_area)

    def _prepare_area(self) -> None:
        try:
            environment.add_ticking_area()
        except RuntimeError as error:
            self._fail_start(error)
            return
        self._wait_for_area()

    def _wait_for_area(self) -> None:
        if environment.is_area_loaded():
            threading.Thread(target=self._run_pytest, args=(threading.get_ident(),), name="pytest").start()
        else:
            self.server.scheduler.run_task(self, self._wait_for_area, delay=1)

    def _fail_start(self, error) -> None:
        self.logger.error(str(error))
        self.server.shutdown()

    def _run_pytest(self, server_thread_id) -> None:
        try:
            pytest.main([str(TESTS_DIR)], plugins=[ServerThreadRunner(self, server_thread_id)])
        finally:
            self.server.scheduler.run_task(self, self.server.shutdown)
