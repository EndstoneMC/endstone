import pytest
from endstone_test import run_command

from endstone.potion import Effect, EffectType


@pytest.fixture
def player(server, bot):
    yield server.get_player(bot.name)
    run_command(f"effect {bot.name} clear")


def test_an_added_effect_is_queried_and_vanilla_can_clear_it(player):
    effect = Effect(EffectType.SPEED, 600, 1)
    assert player.add_effect(effect)
    assert not player.add_effect(effect)
    assert player.has_effect(EffectType.SPEED)
    assert player.get_effect(EffectType.SPEED) == effect
    assert player.active_effects == [effect]
    assert run_command(f"effect {player.name} clear")
    assert player.active_effects == []


def test_removed_effects_are_gone_for_vanilla(player):
    assert player.add_effects([Effect(EffectType.SPEED, 600, 1), Effect(EffectType.HASTE, 600, 0)])
    player.remove_effect(EffectType.SPEED)
    player.remove_effect(EffectType.HASTE)
    assert player.active_effects == []
    assert not run_command(f"effect {player.name} clear")


def test_a_vanilla_effect_is_queried_and_cleared(player):
    assert run_command(f"effect {player.name} speed 30 1")
    assert player.get_effect(EffectType.SPEED).amplifier == 1
    assert player.clear_active_effects()
    assert player.get_effect(EffectType.SPEED) is None
    assert not run_command(f"effect {player.name} clear")
