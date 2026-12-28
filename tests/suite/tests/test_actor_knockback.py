from endstone_test import listen, run_command

from endstone.event import ActorKnockbackEvent
from endstone.util import Vector

PIG = "minecraft:pig"
POS = (4, 1, 4)
DAMAGER_POS = (2, 1, 4)
PIG_TAG = "suite_knockback_pig"
DAMAGER_TAG = "suite_knockback_damager"
KNOCKBACK_TICKS = 20


def spawn_tagged(env, pos, tag):
    mob = env.spawn(PIG, pos)
    assert mob is not None
    assert mob.add_scoreboard_tag(tag)
    return mob


def spawn_pair(env):
    pig = spawn_tagged(env, POS, PIG_TAG)
    damager = spawn_tagged(env, DAMAGER_POS, DAMAGER_TAG)
    for tag in (PIG_TAG, DAMAGER_TAG):
        assert run_command(f"effect @e[tag={tag}] slowness 60 255 true")
    return pig, damager


def hit_pig():
    return run_command(f"damage @e[tag={PIG_TAG}] 1 entity_attack entity @e[tag={DAMAGER_TAG}]")


async def test_damage_by_an_entity_fires_the_event_with_the_damager(env, server):
    pig, damager = spawn_pair(env)
    knockbacks = []

    def record(event):
        if event.actor.runtime_id == pig.runtime_id:
            knockbacks.append(event.source.runtime_id)

    with listen(ActorKnockbackEvent, record):
        assert hit_pig()
        await env.until(lambda: knockbacks)
    assert knockbacks == [damager.runtime_id]


async def test_unchanged_knockback_moves_the_mob_out_of_its_cell(env, server):
    spawn_pair(env)
    assert hit_pig()
    await env.until(lambda: env.assert_entity_present(PIG, POS, is_present=False))


async def test_cancelled_knockback_keeps_the_mob_in_place(env, server):
    pig, damager = spawn_pair(env)
    cancelled = []

    def cancel(event):
        if event.actor.runtime_id == pig.runtime_id:
            event.cancel()
            cancelled.append(event)

    with listen(ActorKnockbackEvent, cancel):
        assert hit_pig()
        await env.until(lambda: cancelled)
    await env.idle(KNOCKBACK_TICKS)
    env.assert_entity_present(PIG, POS)


async def test_zeroed_knockback_keeps_the_mob_in_place(env, server):
    pig, damager = spawn_pair(env)
    zeroed = []

    def zero(event):
        if event.actor.runtime_id == pig.runtime_id:
            event.knockback = Vector(0.0, 0.0, 0.0)
            zeroed.append(event)

    with listen(ActorKnockbackEvent, zero):
        assert hit_pig()
        await env.until(lambda: zeroed)
    await env.idle(KNOCKBACK_TICKS)
    env.assert_entity_present(PIG, POS)


async def test_damage_without_a_damager_fires_no_knockback(env):
    pig = spawn_tagged(env, POS, PIG_TAG)
    knockbacks = []

    def record(event):
        if event.actor.runtime_id == pig.runtime_id:
            knockbacks.append(event)

    with listen(ActorKnockbackEvent, record):
        assert run_command(f"damage @e[tag={PIG_TAG}] 1 magic")
        await env.idle(KNOCKBACK_TICKS)
    assert knockbacks == []


async def test_damage_by_an_entity_fires_the_event_for_the_bot(env, bot):
    damager = spawn_tagged(env, DAMAGER_POS, DAMAGER_TAG)
    knockbacks = []

    def record(event):
        if event.actor.runtime_id == bot.runtime_id:
            knockbacks.append(event.source.runtime_id)

    assert run_command(f"gamemode survival {bot.name}")
    try:
        with listen(ActorKnockbackEvent, record):
            assert run_command(f"damage {bot.name} 1 entity_attack entity @e[tag={DAMAGER_TAG}]")
            await env.until(lambda: knockbacks)
    finally:
        run_command(f"gamemode creative {bot.name}")
    assert knockbacks == [damager.runtime_id]
