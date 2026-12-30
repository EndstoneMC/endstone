from endstone.potion import Effect, EffectType


def test_an_effect_keeps_every_value_it_was_built_with():
    effect = Effect(EffectType.SPEED, 200, 1, False, False)
    assert effect.type == "minecraft:speed"
    assert effect.duration == 200
    assert effect.amplifier == 1
    assert effect.is_ambient is False
    assert effect.has_particles is False
    assert effect == Effect(EffectType.SPEED, 200, 1, False, False)
    assert effect != Effect(EffectType.SPEED, 200, 1)


def test_the_display_flags_default_to_a_visible_effect():
    effect = Effect(EffectType.POISON, 100, 0)
    assert effect.is_ambient is True
    assert effect.has_particles is True
    assert effect.is_infinite is False


def test_an_effect_with_an_infinite_duration_is_infinite():
    effect = Effect(EffectType.NIGHT_VISION, Effect.INFINITE_DURATION, 0)
    assert effect.duration == Effect.INFINITE_DURATION
    assert effect.is_infinite is True
