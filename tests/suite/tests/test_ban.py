import re

import pytest
from endstone_test.environment import BOT_NAME

BAN_MESSAGE = "You have been banned from this server"
REASON = "suite ban reason"


async def _assert_refused(env, message):
    with pytest.raises(RuntimeError, match=re.escape(message)):
        await env.join_bot()


async def test_banned_name_is_refused_with_the_reason(env, server):
    server.ban_list.add_ban(BOT_NAME, reason=REASON)
    try:
        await _assert_refused(env, f"{BAN_MESSAGE}. Reason: {REASON}")
        await env.until(lambda: all(player.name != BOT_NAME for player in server.online_players))
    finally:
        server.ban_list.remove_ban(BOT_NAME)


async def test_pardoned_name_joins_again(env, server):
    server.ban_list.add_ban(BOT_NAME, reason=REASON)
    try:
        await _assert_refused(env, BAN_MESSAGE)
        server.ban_list.remove_ban(BOT_NAME)
        bot = await env.join_bot()
        await env.leave_bot(bot)
    finally:
        server.ban_list.remove_ban(BOT_NAME)


async def test_banned_address_is_refused(env, server):
    bot = await env.join_bot()
    try:
        address = server.get_player(bot.name).address.hostname
    finally:
        await env.leave_bot(bot)
    server.ip_ban_list.add_ban(address)
    try:
        with pytest.raises(RuntimeError):
            await env.join_bot()
        await env.until(lambda: all(player.name != BOT_NAME for player in server.online_players))
    finally:
        server.ip_ban_list.remove_ban(address)
