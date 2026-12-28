import pytest
from endstone_test import listen, run_command

from endstone.event import ActorDamageEvent

PIG = "minecraft:pig"
POS = (8, 1, 8)
PIG_TAG = "suite_damage_pig"
SURVIVAL_TICKS = 30


def spawn_tagged_pig(env):
    pig = env.spawn(PIG, POS)
    assert pig is not None
    assert pig.add_scoreboard_tag(PIG_TAG)
    return pig


def damage_pig(amount, cause):
    return run_command(f"damage @e[tag={PIG_TAG}] {amount} {cause}")


@pytest.mark.parametrize("cause", ["fall", "magic", "contact"])
def test_damage_fires_the_event_with_amount_and_cause(env, server, cause):
    pig = spawn_tagged_pig(env)
    damaged = []

    def record(event):
        if event.actor.runtime_id == pig.runtime_id:
            damaged.append((event.damage, event.damage_source.type))

    with listen(ActorDamageEvent, record):
        assert damage_pig(4, cause)
    assert damaged == [(4.0, cause)]


async def test_cancelled_lethal_damage_keeps_the_mob_alive(env, server):
    pig = spawn_tagged_pig(env)
    cancelled = []

    def cancel(event):
        if event.actor.runtime_id == pig.runtime_id:
            event.cancel()
            cancelled.append(event)

    with listen(ActorDamageEvent, cancel):
        damage_pig(100, "magic")
    assert cancelled
    await env.idle(SURVIVAL_TICKS)
    env.assert_entity_present_in_area(PIG)


async def test_reduced_damage_keeps_the_mob_alive(env, server):
    pig = spawn_tagged_pig(env)
    reduced = []

    def reduce(event):
        if event.actor.runtime_id == pig.runtime_id:
            event.damage = 1
            reduced.append(event)

    with listen(ActorDamageEvent, reduce):
        damage_pig(100, "magic")
    assert reduced
    await env.idle(SURVIVAL_TICKS)
    env.assert_entity_present_in_area(PIG)


async def test_raised_damage_kills_the_mob(env, server):
    pig = spawn_tagged_pig(env)
    raised = []

    def raise_damage(event):
        if event.actor.runtime_id == pig.runtime_id:
            event.damage = 100
            raised.append(event)

    with listen(ActorDamageEvent, raise_damage):
        assert damage_pig(1, "magic")
    assert raised
    await env.until(lambda: env.assert_entity_present_in_area(PIG, is_present=False))


def test_damage_fires_the_event_for_the_bot(env, bot):
    damaged = []

    def record(event):
        if event.actor.runtime_id == bot.runtime_id:
            damaged.append((event.damage, event.damage_source.type))

    assert run_command(f"gamemode survival {bot.name}")
    try:
        with listen(ActorDamageEvent, record):
            assert run_command(f"damage {bot.name} 4 magic")
    finally:
        run_command(f"gamemode creative {bot.name}")
    assert damaged == [(4.0, "magic")]
