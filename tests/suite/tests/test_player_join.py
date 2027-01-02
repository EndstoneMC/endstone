import contextlib

import pytest
from endstone_test import listen
from endstone_test.bot.login import LANGUAGE_CODE

from endstone.event import PlayerJoinEvent, PlayerLoginEvent, PlayerQuitEvent

UNKNOWN_DEVICE_OS = "Unknown"
KICK_MESSAGE = "suite login denied"
FAR_DISTANCE = 100000


@contextlib.asynccontextmanager
async def _joined_while_listening(env, event_type, listener):
    with listen(event_type, listener):
        bot = await env.join_bot()
        try:
            yield bot
        finally:
            await env.leave_bot(bot)


def _login_snapshot(event):
    player = event.player
    return {
        "name": player.name,
        "unique_id": str(player.unique_id),
        "xuid": player.xuid,
        "locale": player.locale,
        "device_os": player.device_os,
        "device_id": player.device_id,
    }


async def test_login_event_exposes_what_the_bot_sent(env):
    logins = []

    def record(event):
        logins.append(_login_snapshot(event))

    async with _joined_while_listening(env, PlayerLoginEvent, record) as bot:
        assert len(logins) == 1
        assert logins[0]["name"] == bot.name
        assert logins[0]["unique_id"] == bot.login.player_uuid
        assert logins[0]["xuid"] == ""
        assert logins[0]["locale"] == LANGUAGE_CODE
        assert logins[0]["device_os"] == UNKNOWN_DEVICE_OS
        assert logins[0]["device_id"] == bot.login.device_id


async def test_join_event_fires_once_for_the_bot(env):
    joins = []

    def record(event):
        joins.append(event.player.name)

    async with _joined_while_listening(env, PlayerJoinEvent, record) as bot:
        await env.until(lambda: joins)
        assert joins == [bot.name]


async def test_teleport_before_spawn_is_refused_and_the_bot_still_spawns(env):
    results = []

    def teleport_far(event):
        destination = event.player.location
        destination.x += FAR_DISTANCE
        destination.z += FAR_DISTANCE
        results.append(event.player.teleport(destination))

    async with _joined_while_listening(env, PlayerLoginEvent, teleport_far) as bot:
        assert results == [False]
        assert bot.spawned


async def test_player_getters_match_what_the_bot_sent_at_login(env, server):
    joins = []

    def record(event):
        joins.append(event.player.runtime_id)

    async with _joined_while_listening(env, PlayerJoinEvent, record) as bot:
        player = server.get_player(bot.name)
        await env.until(lambda: joins)
        await env.idle(5)
        assert str(player.unique_id) == bot.login.player_uuid
        assert player.xuid == ""
        assert player.runtime_id == bot.runtime_id
        assert joins == [bot.runtime_id]
        assert player.locale == LANGUAGE_CODE
        assert player.device_os == UNKNOWN_DEVICE_OS
        assert player.device_id == bot.login.device_id
        velocity = player.velocity
        assert (abs(velocity.x), abs(velocity.y), abs(velocity.z)) == pytest.approx((0, 0, 0), abs=0.01)


async def test_cancelled_login_keeps_the_bot_out(env, server):
    joins = []
    quits = []

    def deny(event):
        event.kick_message = KICK_MESSAGE
        event.cancel()

    with listen(PlayerJoinEvent, lambda event: joins.append(event.player.name)):
        with listen(PlayerQuitEvent, lambda event: quits.append(event.player.name)):
            with listen(PlayerLoginEvent, deny):
                with pytest.raises(RuntimeError, match=KICK_MESSAGE):
                    await env.join_bot()
            await env.until(lambda: all(player.name != "Bot" for player in server.online_players))
            await env.idle(20)
    assert joins == []
    assert quits == []
