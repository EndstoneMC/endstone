from endstone_test import listen, run_command

from endstone.event import ActorDismountEvent

HUSK = "minecraft:husk"
MINECART = "minecraft:minecart"
ORIGIN = (4, 1, 4)
RIDER_TAG = "suite_dismount_rider"
VEHICLE_TAG = "suite_dismount_vehicle"
RIDER = f"@e[tag={RIDER_TAG}]"
VEHICLE = f"@e[tag={VEHICLE_TAG}]"


def spawn_mounted_pair(env):
    rider = env.spawn(HUSK, ORIGIN)
    vehicle = env.spawn(MINECART, ORIGIN)
    assert rider is not None and vehicle is not None
    assert rider.add_scoreboard_tag(RIDER_TAG)
    assert vehicle.add_scoreboard_tag(VEHICLE_TAG)
    command = f"ride {RIDER} start_riding {VEHICLE}"
    assert run_command(command)
    return rider, vehicle


def dismount_rider():
    return run_command(f"ride {RIDER} stop_riding")


async def test_dismount_fires_the_event_with_the_vehicle(env, server):
    rider, vehicle = spawn_mounted_pair(env)
    dismounts = []

    def record(event):
        if event.actor.runtime_id == rider.runtime_id:
            dismounts.append((event.dismounted.runtime_id, event.is_cancellable))

    with listen(ActorDismountEvent, record):
        assert dismount_rider()
    assert dismounts == [(vehicle.runtime_id, True)]
    await env.assert_riding(RIDER, VEHICLE, is_riding=False)


async def test_cancelled_dismount_keeps_the_rider_aboard(env, server):
    rider, _ = spawn_mounted_pair(env)
    cancelled = []

    def cancel(event):
        if event.actor.runtime_id == rider.runtime_id:
            event.cancel()
            cancelled.append(event)

    with listen(ActorDismountEvent, cancel):
        dismount_rider()
    assert cancelled
    await env.assert_riding(RIDER, VEHICLE)
