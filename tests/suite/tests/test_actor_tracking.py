import uuid

PIG = "minecraft:pig"
POS = (4, 1, 4)
OTHER_BOT_NAME = "OtherBot"


async def test_bot_learns_a_spawned_mob_and_forgets_it_once_removed(env, bot):
    pig = env.spawn(PIG, POS)
    assert pig is not None
    pig_id = pig.id
    await env.until(lambda: pig_id in bot.entities)
    await env.kill_all_entities()
    await env.until(lambda: pig_id not in bot.entities)


async def test_bot_follows_another_player_joining_and_leaving(env, server, bot):
    other = await env.join_bot(OTHER_BOT_NAME)
    other_uuid = uuid.UUID(other.login.player_uuid)
    try:
        other_id = server.get_player(OTHER_BOT_NAME).id
        await env.until(lambda: other_uuid in bot.players and other_id in bot.entities)
    finally:
        await env.leave_bot(other)
    await env.until(lambda: other_uuid not in bot.players and other_id not in bot.entities)
