import contextlib
import json
import types

import pytest

from endstone.event import EventPriority

from .bot import Bot

AREA_SIZE = 16
AREA_CORNER = (0, -61, 0)
FLOOR_BLOCK = "minecraft:grass_block"
BOT_NAME = "Bot"
BOT_POS = (0, 1, 0)

plugin = None
_listeners = []
_listened_events = set()
_listener_error = None


def run_command(command):
    server = plugin.server
    return server.dispatch_command(server.command_sender, command)


def add_ticking_area():
    x, y, z = AREA_CORNER
    last = AREA_SIZE - 1
    command = f"tickingarea add {x} {y} {z} {x + last} {y + last} {z + last} {plugin.name}"
    if not run_command(command):
        raise RuntimeError(f"command failed: {command}")


def is_area_loaded():
    x, y, z = AREA_CORNER
    return run_command(f"testforblock {x} {y} {z} {FLOOR_BLOCK}")


@types.coroutine
def _next_tick():
    yield


class Environment:
    def __init__(self):
        x, y, z = AREA_CORNER
        last = AREA_SIZE - 1
        run_command(f"fill {x} {y} {z} {x + last} {y} {z + last} {FLOOR_BLOCK}")
        run_command(f"fill {x} {y + 1} {z} {x + last} {y + last} {z + last} air")

    async def idle(self, ticks):
        for _ in range(ticks):
            await _next_tick()

    async def until(self, callback):
        last_error = None
        waited = 0
        while True:
            try:
                result = callback()
                if result is None or result:
                    return
            except AssertionError as error:
                last_error = error
            else:
                last_error = None
            try:
                await _next_tick()
            except pytest.fail.Exception:
                if last_error is not None:
                    raise last_error from None
                pytest.fail(f"until timed out after {waited} ticks", pytrace=False)
            waited += 1

    async def join_bot(self):
        server = plugin.server
        bot = Bot(
            "127.0.0.1",
            server.port,
            BOT_NAME,
            server.protocol_version,
            server.minecraft_version,
            self.world_block_location,
        )
        try:
            await self.until(lambda: bot.spawned)
            x, y, z = self.world_block_location(BOT_POS)
            command = f"teleport {bot.name} {x} {y} {z}"
            if not run_command(command):
                raise RuntimeError(f"command failed: {command}")
            await self.until(lambda: abs(bot.position[0] - x) < 1 and abs(bot.position[2] - z) < 1)
        except BaseException:
            bot.disconnect()
            raise
        return bot

    async def leave_bot(self, bot):
        bot.disconnect()
        await self.until(lambda: all(player.name != bot.name for player in plugin.server.online_players))

    def world_block_location(self, pos):
        return tuple(corner + offset for corner, offset in zip(AREA_CORNER, pos))

    def set_block_type(self, block_type, pos):
        x, y, z = self.world_block_location(pos)
        command = f"setblock {x} {y} {z} {block_type}"
        if not run_command(command):
            raise RuntimeError(f"command failed: {command}")

    def set_block_permutation(self, block_data, pos):
        x, y, z = self.world_block_location(pos)
        states = ",".join(
            f'"{name}"={json.dumps(value, ensure_ascii=False)}' for name, value in block_data.block_states.items()
        )
        brackets = f" [{states}]" if states else ""
        command = f"setblock {x} {y} {z} {block_data.type}{brackets}"
        if not run_command(command):
            raise RuntimeError(f"command failed: {command}")

    def assert_block_present(self, block_type, pos, is_present=True):
        x, y, z = self.world_block_location(pos)
        if run_command(f"testforblock {x} {y} {z} {block_type}") != is_present:
            expected = "present" if is_present else "absent"
            raise AssertionError(f"expected {block_type} {expected} at {pos} (world {x} {y} {z})")

    def assert_objective_present(self, name, is_present=True):
        probe = "suite_objective_probe"
        exists = run_command(f"scoreboard players add {probe} {name} 0")
        if exists:
            run_command(f"scoreboard players reset {probe} {name}")
        if exists != is_present:
            expected = "present" if is_present else "absent"
            raise AssertionError(f"expected objective {name} {expected}")


def _dispatch(name, event):
    global _listener_error
    for listened_name, listener in list(_listeners):
        if listened_name != name:
            continue
        try:
            listener(event)
        except Exception as error:
            if _listener_error is None:
                _listener_error = error


def _listen_to_event(name):
    if name in _listened_events:
        return
    _listened_events.add(name)
    plugin.server.plugin_manager.register_event(
        name, lambda event: _dispatch(name, event), EventPriority.NORMAL, plugin, False
    )


@contextlib.contextmanager
def listen(event_type, listener):
    global _listener_error
    name = getattr(event_type, "NAME", event_type.__name__)
    entry = (name, listener)
    _listen_to_event(name)
    _listeners.append(entry)
    try:
        yield
    finally:
        _listeners.remove(entry)
        error, _listener_error = _listener_error, None
    if error is not None:
        raise error
