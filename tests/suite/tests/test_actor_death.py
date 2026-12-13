from endstone_test import listen

from endstone.event import ActorDeathEvent

PIG = "minecraft:pig"
POS = (4, 1, 4)
PIG_TAG = "suite_death_pig"


async def test_kill_fires_the_event_and_removes_the_mob(env, server):
    pig = env.spawn(PIG, POS)
    assert pig is not None
    assert pig.add_scoreboard_tag(PIG_TAG)
    deaths = []

    def record(event):
        if event.actor.runtime_id == pig.runtime_id:
            deaths.append(event.actor.type)

    with listen(ActorDeathEvent, record):
        assert server.dispatch_command(server.command_sender, f"kill @e[tag={PIG_TAG}]")
        await env.until(lambda: deaths)
    assert deaths == [PIG]
    await env.until(lambda: env.assert_entity_present(PIG, POS, search_distance=3, is_present=False))


async def test_lethal_damage_reports_its_cause_in_the_event(env, server):
    pig = env.spawn(PIG, POS)
    assert pig is not None
    assert pig.add_scoreboard_tag(PIG_TAG)
    causes = []

    def record(event):
        if event.actor.runtime_id == pig.runtime_id:
            causes.append(event.damage_source.type)

    with listen(ActorDeathEvent, record):
        assert server.dispatch_command(server.command_sender, f"damage @e[tag={PIG_TAG}] 100 magic")
        await env.until(lambda: causes)
    assert causes == ["magic"]
