import uuid

import numpy
from endstone_test.bot.login import SKIN_ID, SKIN_PIXEL, SKIN_SIZE

from endstone import GameMode
from endstone.form import MessageForm
from endstone.level import Dimension
from endstone.scoreboard import Criteria

TAG = "suite_tag"


def _remove_tag(server, bot):
    server.dispatch_command(server.command_sender, f"tag {bot.name} remove {TAG}")


def test_online_players_and_lookups_find_the_bot(server, bot):
    sent_uuid = uuid.UUID(bot.login.player_uuid)
    assert bot.name in [player.name for player in server.online_players]
    assert server.get_player(bot.name).name == bot.name
    assert server.get_player(sent_uuid).name == bot.name


def test_skin_is_the_one_the_bot_sent(server, bot):
    skin = server.get_player(bot.name).skin
    assert skin.id == SKIN_ID
    assert skin.image.shape == (SKIN_SIZE, SKIN_SIZE, 4)
    assert (skin.image == numpy.frombuffer(SKIN_PIXEL, dtype=numpy.uint8)).all()


def test_set_game_mode_is_seen_by_vanilla(env, server, bot):
    player = server.get_player(bot.name)
    try:
        player.game_mode = GameMode.ADVENTURE
        env.assert_game_mode(bot.name, GameMode.ADVENTURE)
    finally:
        player.game_mode = GameMode.CREATIVE


def test_vanilla_tag_is_listed(server, bot):
    try:
        assert server.dispatch_command(server.command_sender, f"tag {bot.name} add {TAG}")
        assert TAG in server.get_player(bot.name).scoreboard_tags
    finally:
        _remove_tag(server, bot)


def test_added_tag_is_seen_by_vanilla(env, server, bot):
    try:
        assert server.get_player(bot.name).add_scoreboard_tag(TAG)
        env.assert_tag_present(bot.name, TAG)
    finally:
        _remove_tag(server, bot)


def test_removed_tag_is_gone_for_vanilla(env, server, bot):
    try:
        assert server.dispatch_command(server.command_sender, f"tag {bot.name} add {TAG}")
        env.assert_tag_present(bot.name, TAG)
        assert server.get_player(bot.name).remove_scoreboard_tag(TAG)
        env.assert_tag_present(bot.name, TAG, is_present=False)
    finally:
        _remove_tag(server, bot)


def test_vanilla_score_is_read_back_for_the_player(server, bot):
    name = f"suite_{uuid.uuid4().hex[:8]}"
    server.scoreboard.add_objective(name, Criteria.DUMMY)
    try:
        assert server.dispatch_command(server.command_sender, f"scoreboard players set {bot.name} {name} 3")
        score = server.scoreboard.get_objective(name).get_score(server.get_player(bot.name))
        assert score.is_score_set
        assert score.value == 3
    finally:
        server.dispatch_command(server.command_sender, f"scoreboard objectives remove {name}")


def test_player_is_in_the_overworld(server, bot):
    assert server.get_player(bot.name).dimension.type == Dimension.Type.OVERWORLD


def test_close_form_runs_the_close_callback(server, bot):
    closed = []
    player = server.get_player(bot.name)
    player.send_form(MessageForm(on_close=lambda player: closed.append(player.name)))
    player.close_form()
    assert closed == [bot.name]
