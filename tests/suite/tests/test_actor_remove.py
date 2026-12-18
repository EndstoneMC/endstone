import pytest
from endstone_test import listen

from endstone.event import ActorRemoveEvent, ActorSpawnEvent

PIG = "minecraft:pig"
POS = (4, 1, 4)
PIG_TAG = "suite_remove_pig"


@pytest.mark.max_ticks(300)
async def test_killed_mob_fires_the_event_once_it_is_removed(env, server):
    pig = env.spawn(PIG, POS)
    assert pig is not None
    assert pig.add_scoreboard_tag(PIG_TAG)
    removed = []

    def record(event):
        if event.actor.runtime_id == pig.runtime_id:
            removed.append(event.actor.runtime_id)

    with listen(ActorRemoveEvent, record):
        assert server.dispatch_command(server.command_sender, f"kill @e[tag={PIG_TAG}]")
        await env.until(lambda: removed)
    assert removed == [pig.runtime_id]
    env.assert_entity_present(PIG, POS, search_distance=3, is_present=False)


async def test_cancelled_spawn_does_not_fire_the_event(env):
    cancelled = []
    removed = []

    def cancel(event):
        if event.actor.type == PIG:
            event.cancel()
            cancelled.append(event.actor.runtime_id)

    def record(event):
        if cancelled and event.actor.runtime_id == cancelled[0]:
            removed.append(event)

    with listen(ActorRemoveEvent, record), listen(ActorSpawnEvent, cancel):
        env.spawn(PIG, POS)
        await env.until(lambda: env.assert_entity_present(PIG, POS, search_distance=2, is_present=False))
        await env.idle(20)
    assert cancelled
    assert removed == []


@pytest.mark.max_ticks(300)
async def test_actor_kept_past_removal_raises_instead_of_crashing(env, server):
    pig = env.spawn(PIG, POS)
    assert pig is not None
    assert pig.add_scoreboard_tag(PIG_TAG)
    kept = []

    def keep(event):
        if event.actor.runtime_id == pig.runtime_id:
            kept.append(event.actor)

    with listen(ActorRemoveEvent, keep):
        assert server.dispatch_command(server.command_sender, f"kill @e[tag={PIG_TAG}]")
        await env.until(lambda: kept)
        await env.idle(20)
    with pytest.raises(RuntimeError, match="no longer valid"):
        kept[0].type
