import contextlib
import json
import types

import pytest

from endstone.command import CommandSenderWrapper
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
    errors = []
    sender = CommandSenderWrapper(server.command_sender, on_error=errors.append)
    return server.dispatch_command(sender, command) and not errors


def add_ticking_area():
    x, y, z = AREA_CORNER
    last = AREA_SIZE - 1
    command = f"tickingarea add {x} {y} {z} {x + last} {y + last} {z + last} {plugin.name}"
    if not run_command(command):
        raise RuntimeError(f"command failed: {command}")


def is_area_loaded():
    x, y, z = AREA_CORNER
    return run_command(f"testforblock {x} {y} {z} {FLOOR_BLOCK}")


def _command_messages(command):
    server = plugin.server
    messages = []
    errors = []
    sender = CommandSenderWrapper(server.command_sender, on_message=messages.append, on_error=errors.append)
    if not server.dispatch_command(sender, command) or errors:
        raise RuntimeError(f"command failed: {command}")
    return messages


@types.coroutine
def _next_tick():
    yield


class Environment:
    def __init__(self):
        x, y, z = AREA_CORNER
        last = AREA_SIZE - 1
        run_command(f"fill {x} {y - 2} {z} {x + last} {y - 1} {z + last} minecraft:dirt")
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

    async def join_bot(self, name=BOT_NAME):
        server = plugin.server
        bot = Bot(
            "127.0.0.1",
            server.port,
            name,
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

    def assert_weather(self, weather):
        key = "commands.weather.query"
        reported = [
            param.removeprefix("%").removeprefix(f"{key}.")
            for message in _command_messages("weather query")
            if getattr(message, "text", message).removeprefix("%") == key
            for param in getattr(message, "params", [])
        ]
        if reported != [weather]:
            raise AssertionError(f"expected weather {weather}, weather query reported {reported}")

    def spawn(self, entity_type, pos):
        x, y, z = self.world_block_location(pos)
        known = {actor.runtime_id for actor in plugin.server.level.actors}
        command = f"summon {entity_type} {x + 0.5} {y} {z + 0.5}"
        if not run_command(command):
            raise RuntimeError(f"command failed: {command}")
        full_type = entity_type if ":" in entity_type else f"minecraft:{entity_type}"
        for actor in plugin.server.level.actors:
            if actor.runtime_id not in known and actor.type == full_type and actor.is_valid:
                return actor
        return None

    def assert_entity_present(self, entity_type, pos, search_distance=0, is_present=True):
        x, y, z = self.world_block_location(pos)
        size = 2 * search_distance
        origin = f"x={x - search_distance},y={y - search_distance},z={z - search_distance}"
        selector = f"@e[type={entity_type},{origin},dx={size},dy={size},dz={size}]"
        if run_command(f"testfor {selector}") != is_present:
            expected = "present" if is_present else "absent"
            raise AssertionError(f"expected {entity_type} {expected} at {pos} (world {x} {y} {z})")

    def assert_entity_present_in_area(self, entity_type, is_present=True):
        x, y, z = AREA_CORNER
        last = AREA_SIZE - 1
        selector = f"@e[type={entity_type},x={x},y={y},z={z},dx={last},dy={last},dz={last}]"
        if run_command(f"testfor {selector}") != is_present:
            expected = "present" if is_present else "absent"
            raise AssertionError(f"expected {entity_type} {expected} in the test area")

    async def kill_all_entities(self):
        x, y, z = AREA_CORNER
        last = AREA_SIZE - 1
        volume = f"x={x},y={y},z={z},dx={last},dy={last},dz={last}"
        command = "gamerule domobloot false"
        if not run_command(command):
            raise RuntimeError(f"command failed: {command}")
        try:
            run_command(f"kill @e[type=!player,{volume}]")
            await self.until(lambda: not run_command(f"testfor @e[type=!player,type=!item,type=!xp_orb,{volume}]"))
            await self.until(
                lambda: (
                    not any(actor.is_dead and actor.type != "minecraft:player" for actor in plugin.server.level.actors)
                )
            )
            run_command(f"kill @e[type=item,{volume}]")
            run_command(f"kill @e[type=xp_orb,{volume}]")
        finally:
            run_command("gamerule domobloot true")

    async def assert_riding(self, rider_selector, vehicle_selector, is_riding=True):
        command = f"ride {rider_selector} start_riding {vehicle_selector}"
        await self.idle(5)
        for selector in (rider_selector, vehicle_selector):
            if not run_command(f"testfor {selector}"):
                raise AssertionError(f"expected {selector} to match an entity")
        if is_riding:
            if run_command(command):
                raise AssertionError(f"expected {rider_selector} riding {vehicle_selector}")
        else:
            await self.until(lambda: run_command(command))

    def assert_objective_present(self, name, is_present=True):
        probe = "suite_objective_probe"
        exists = run_command(f"scoreboard players add {probe} {name} 0")
        if exists:
            run_command(f"scoreboard players reset {probe} {name}")
        if exists != is_present:
            expected = "present" if is_present else "absent"
            raise AssertionError(f"expected objective {name} {expected}")

    def assert_player_has_item(self, name, item_type, location=None, slot=None, quantity=None, is_present=True):
        filters = {"item": item_type, "location": location, "slot": slot, "quantity": quantity}
        filter_text = ",".join(f"{key}={value}" for key, value in filters.items() if value is not None)
        if run_command(f'testfor @a[name="{name}",hasitem={{{filter_text}}}]') != is_present:
            expected = "to have" if is_present else "not to have"
            raise AssertionError(f"expected {name} {expected} an item matching {filter_text}")

    def assert_game_mode(self, name, game_mode):
        if not run_command(f'testfor @a[name="{name}",m={game_mode.name.lower()}]'):
            raise AssertionError(f"expected {name} in game mode {game_mode.name}")

    def assert_level(self, name, level):
        if not run_command(f'testfor @a[name="{name}",l={level},lm={level}]'):
            raise AssertionError(f"expected {name} at level {level}")

    def assert_tag_present(self, name, tag, is_present=True):
        if run_command(f'testfor @a[name="{name}",tag={tag}]') != is_present:
            expected = "present" if is_present else "absent"
            raise AssertionError(f"expected tag {tag} {expected} on {name}")

    def assert_in_dimension(self, name, dimension):
        volume = "x=-1000000,y=-1000,z=-1000000,dx=2000000,dy=3000,dz=2000000"
        command = f'execute in {dimension.key} run testfor @a[name="{name}",{volume}]'
        if not run_command(command):
            raise AssertionError(f"expected {name} in dimension {dimension}")

    def assert_player_alive(self, name, is_alive=True):
        if run_command(f'testfor @p[name="{name}"]') != is_alive:
            expected = "alive" if is_alive else "dead"
            raise AssertionError(f"expected {name} {expected}")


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
