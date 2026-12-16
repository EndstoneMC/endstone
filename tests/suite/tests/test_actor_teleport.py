import pytest
from endstone_test import listen

from endstone.event import ActorTeleportEvent
from endstone.level import Location

PIG = "minecraft:pig"
ORIGIN = (4, 1, 4)
TARGET = (10, 1, 4)
OTHER_TARGET = (4, 1, 10)
PIG_TAG = "suite_teleport_pig"


def spawn_tagged_pig(env):
    pig = env.spawn(PIG, ORIGIN)
    assert pig is not None
    assert pig.add_scoreboard_tag(PIG_TAG)
    return pig


def teleport_pig(env, server, pos):
    x, y, z = env.world_block_location(pos)
    command = f"teleport @e[tag={PIG_TAG}] {x + 0.5} {y} {z + 0.5}"
    assert server.dispatch_command(server.command_sender, command)


def test_teleport_fires_the_event_with_both_locations(env, server):
    pig = spawn_tagged_pig(env)
    moves = []

    def record(event):
        if event.actor.runtime_id == pig.runtime_id:
            origin, target = event.from_location, event.to_location
            moves.append(((origin.x, origin.z), (target.x, target.z)))

    with listen(ActorTeleportEvent, record):
        teleport_pig(env, server, TARGET)
    ox, _, oz = env.world_block_location(ORIGIN)
    tx, _, tz = env.world_block_location(TARGET)
    assert moves == [((ox + 0.5, oz + 0.5), (tx + 0.5, tz + 0.5))]
    env.assert_entity_present(PIG, TARGET)


def test_cancelled_teleport_keeps_the_mob_at_its_origin(env, server):
    pig = spawn_tagged_pig(env)

    cancelled = []

    def cancel(event):
        if event.actor.runtime_id == pig.runtime_id:
            event.cancel()
            cancelled.append(event)

    with listen(ActorTeleportEvent, cancel):
        teleport_pig(env, server, TARGET)
    assert cancelled
    env.assert_entity_present(PIG, ORIGIN)
    env.assert_entity_present(PIG, TARGET, is_present=False)


def test_changed_destination_moves_the_mob_there(env, server):
    pig = spawn_tagged_pig(env)
    x, y, z = env.world_block_location(OTHER_TARGET)

    def redirect(event):
        if event.actor.runtime_id == pig.runtime_id:
            event.to_location = Location(event.to_location.dimension, x + 0.5, y, z + 0.5)

    with listen(ActorTeleportEvent, redirect):
        teleport_pig(env, server, TARGET)
    env.assert_entity_present(PIG, OTHER_TARGET)
    env.assert_entity_present(PIG, TARGET, is_present=False)


def test_teleport_to_a_location_without_a_dimension_raises(env):
    pig = spawn_tagged_pig(env)
    with pytest.raises(ValueError):
        pig.teleport(Location(None, 0, 0, 0))
    env.assert_entity_present(PIG, ORIGIN)
