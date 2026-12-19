from endstone_test import listen

from endstone.event import ActorDismountEvent

HUSK = "minecraft:husk"
CHICKEN = "minecraft:chicken"
ORIGIN = (4, 1, 4)
TARGET = (10, 1, 4)
RIDER_TAG = "suite_dismount_rider"
VEHICLE_TAG = "suite_dismount_vehicle"


def spawn_mounted_pair(env, server):
    rider = env.spawn(HUSK, ORIGIN)
    vehicle = env.spawn(CHICKEN, ORIGIN)
    assert rider is not None and vehicle is not None
    assert rider.add_scoreboard_tag(RIDER_TAG)
    assert vehicle.add_scoreboard_tag(VEHICLE_TAG)
    command = f"ride @e[tag={RIDER_TAG}] start_riding @e[tag={VEHICLE_TAG}]"
    assert server.dispatch_command(server.command_sender, command)
    return rider, vehicle


def dismount_rider(server):
    return server.dispatch_command(server.command_sender, f"ride @e[tag={RIDER_TAG}] stop_riding")


def teleport_vehicle(env, server, pos):
    x, y, z = env.world_block_location(pos)
    command = f"teleport @e[tag={VEHICLE_TAG}] {x + 0.5} {y} {z + 0.5}"
    assert server.dispatch_command(server.command_sender, command)


def test_dismount_fires_the_event_with_the_vehicle(env, server):
    rider, vehicle = spawn_mounted_pair(env, server)
    dismounts = []

    def record(event):
        if event.actor.runtime_id == rider.runtime_id:
            dismounts.append((event.dismounted.runtime_id, event.is_cancellable))

    with listen(ActorDismountEvent, record):
        assert dismount_rider(server)
    assert dismounts == [(vehicle.runtime_id, True)]
    teleport_vehicle(env, server, TARGET)
    env.assert_entity_present(HUSK, TARGET, search_distance=2, is_present=False)


def test_cancelled_dismount_keeps_the_rider_aboard(env, server):
    rider, _ = spawn_mounted_pair(env, server)
    cancelled = []

    def cancel(event):
        if event.actor.runtime_id == rider.runtime_id:
            event.cancel()
            cancelled.append(event)

    with listen(ActorDismountEvent, cancel):
        dismount_rider(server)
    assert cancelled
    teleport_vehicle(env, server, TARGET)
    env.assert_entity_present(HUSK, TARGET, search_distance=2)
