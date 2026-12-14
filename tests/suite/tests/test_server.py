import pytest

from endstone.cli import _properties as properties
from endstone.level import Dimension


@pytest.mark.parametrize(
    "name, dimension_type",
    [
        ("overworld", Dimension.OVERWORLD),
        ("nether", Dimension.NETHER),
        ("the_end", Dimension.THE_END),
    ],
)
def test_vanilla_dimension_is_found_by_name(server, name, dimension_type):
    dimension = server.level.get_dimension(name)
    assert dimension is not None
    assert dimension.type == dimension_type


def test_unknown_dimension_is_none(server):
    assert server.level.get_dimension("not_a_dimension") is None


def test_setmaxplayers_command_sets_max_players(server):
    original = server.max_players
    wanted = 5 if original != 5 else 6
    try:
        assert server.dispatch_command(server.command_sender, f"setmaxplayers {wanted}")
        assert server.max_players == wanted
    finally:
        assert server.dispatch_command(server.command_sender, f"setmaxplayers {original}")


def test_server_matches_its_server_properties(server):
    with open("server.properties", encoding="utf-8", newline="") as f:
        doc = properties.load(f)
    assert server.online_mode == doc.get_bool("online-mode")
    assert server.port == int(doc["server-port"])
    assert server.port_v6 == int(doc["server-portv6"])


def test_get_player_finds_the_joined_bot_by_name_and_not_an_unknown_name(server, bot):
    player = server.get_player(bot.name)
    assert player is not None
    assert player.name == bot.name
    assert server.get_player("nobody_by_this_name") is None


def test_level_lists_the_vanilla_dimensions(server):
    names = {dimension.name.lower() for dimension in server.level.dimensions}
    assert {"overworld", "nether", "theend"} <= names
