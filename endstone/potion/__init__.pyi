"""Classes relating to potion effects."""

from endstone import Identifier

__all__ = [
    "Effect",
    "EffectType",
    "PotionType",
]

class EffectType:
    """All effect types."""

    SPEED = "minecraft:speed"
    SLOWNESS = "minecraft:slowness"
    HASTE = "minecraft:haste"
    MINING_FATIGUE = "minecraft:mining_fatigue"
    STRENGTH = "minecraft:strength"
    INSTANT_HEALTH = "minecraft:instant_health"
    INSTANT_DAMAGE = "minecraft:instant_damage"
    JUMP_BOOST = "minecraft:jump_boost"
    NAUSEA = "minecraft:nausea"
    REGENERATION = "minecraft:regeneration"
    RESISTANCE = "minecraft:resistance"
    FIRE_RESISTANCE = "minecraft:fire_resistance"
    WATER_BREATHING = "minecraft:water_breathing"
    INVISIBILITY = "minecraft:invisibility"
    BLINDNESS = "minecraft:blindness"
    NIGHT_VISION = "minecraft:night_vision"
    HUNGER = "minecraft:hunger"
    WEAKNESS = "minecraft:weakness"
    POISON = "minecraft:poison"
    WITHER = "minecraft:wither"
    HEALTH_BOOST = "minecraft:health_boost"
    ABSORPTION = "minecraft:absorption"
    SATURATION = "minecraft:saturation"
    LEVITATION = "minecraft:levitation"
    FATAL_POISON = "minecraft:fatal_poison"
    CONDUIT_POWER = "minecraft:conduit_power"
    SLOW_FALLING = "minecraft:slow_falling"
    BAD_OMEN = "minecraft:bad_omen"
    HERO_OF_THE_VILLAGE = "minecraft:village_hero"
    DARKNESS = "minecraft:darkness"
    TRIAL_OMEN = "minecraft:trial_omen"
    WIND_CHARGED = "minecraft:wind_charged"
    WEAVING = "minecraft:weaving"
    OOZING = "minecraft:oozing"
    INFESTED = "minecraft:infested"
    RAID_OMEN = "minecraft:raid_omen"
    BREATH_OF_THE_NAUTILUS = "minecraft:breath_of_the_nautilus"
    FREEZING = "minecraft:freezing"

class Effect:
    """Represents an effect that can be added to a `Mob`."""
    def __init__(
        self,
        type: Identifier[EffectType] | str,
        duration: int,
        amplifier: int,
        ambient: bool = True,
        particles: bool = True,
    ) -> None: ...

    INFINITE_DURATION = -1
    """A constant denoting infinite effect duration."""

    def __eq__(self, arg0: Effect) -> bool: ...
    def __ne__(self, arg0: Effect) -> bool: ...
    def __repr__(self) -> str: ...
    @property
    def type(self) -> Identifier[EffectType]:
        """The type of this effect."""

    @property
    def duration(self) -> int:
        """The duration of this effect in ticks, or `Effect.INFINITE_DURATION`."""

    @property
    def is_infinite(self) -> bool:
        """Whether this effect has an infinite duration."""

    @property
    def amplifier(self) -> int:
        """The amplifier of this effect."""

    @property
    def is_ambient(self) -> bool:
        """Whether this effect produces more, translucent, particles."""

    @property
    def has_particles(self) -> bool:
        """Whether this effect has particles."""

class PotionType:
    """All potion types."""

    WATER = "minecraft:potion_type:water"
    MUNDANE = "minecraft:potion_type:mundane"
    LONG_MUNDANE = "minecraft:potion_type:long_mundane"
    THICK = "minecraft:potion_type:thick"
    AWKWARD = "minecraft:potion_type:awkward"
    NIGHTVISION = "minecraft:potion_type:nightvision"
    LONG_NIGHTVISION = "minecraft:potion_type:long_nightvision"
    INVISIBILITY = "minecraft:potion_type:invisibility"
    LONG_INVISIBILITY = "minecraft:potion_type:long_invisibility"
    LEAPING = "minecraft:potion_type:leaping"
    LONG_LEAPING = "minecraft:potion_type:long_leaping"
    STRONG_LEAPING = "minecraft:potion_type:strong_leaping"
    FIRE_RESISTANCE = "minecraft:potion_type:fire_resistance"
    LONG_FIRE_RESISTANCE = "minecraft:potion_type:long_fire_resistance"
    SWIFTNESS = "minecraft:potion_type:swiftness"
    LONG_SWIFTNESS = "minecraft:potion_type:long_swiftness"
    STRONG_SWIFTNESS = "minecraft:potion_type:strong_swiftness"
    SLOWNESS = "minecraft:potion_type:slowness"
    LONG_SLOWNESS = "minecraft:potion_type:long_slowness"
    STRONG_SLOWNESS = "minecraft:potion_type:strong_slowness"
    WATER_BREATHING = "minecraft:potion_type:water_breathing"
    LONG_WATER_BREATHING = "minecraft:potion_type:long_water_breathing"
    HEALING = "minecraft:potion_type:healing"
    STRONG_HEALING = "minecraft:potion_type:strong_healing"
    HARMING = "minecraft:potion_type:harming"
    STRONG_HARMING = "minecraft:potion_type:strong_harming"
    POISON = "minecraft:potion_type:poison"
    LONG_POISON = "minecraft:potion_type:long_poison"
    STRONG_POISON = "minecraft:potion_type:strong_poison"
    REGENERATION = "minecraft:potion_type:regeneration"
    LONG_REGENERATION = "minecraft:potion_type:long_regeneration"
    STRONG_REGENERATION = "minecraft:potion_type:strong_regeneration"
    STRENGTH = "minecraft:potion_type:strength"
    LONG_STRENGTH = "minecraft:potion_type:long_strength"
    STRONG_STRENGTH = "minecraft:potion_type:strong_strength"
    WEAKNESS = "minecraft:potion_type:weakness"
    LONG_WEAKNESS = "minecraft:potion_type:long_weakness"
    WITHER = "minecraft:potion_type:wither"
    TURTLE_MASTER = "minecraft:potion_type:turtle_master"
    LONG_TURTLE_MASTER = "minecraft:potion_type:long_turtle_master"
    STRONG_TURTLE_MASTER = "minecraft:potion_type:strong_turtle_master"
    SLOW_FALLING = "minecraft:potion_type:slow_falling"
    LONG_SLOW_FALLING = "minecraft:potion_type:long_slow_falling"
    WIND_CHARGED = "minecraft:potion_type:wind_charged"
    WEAVING = "minecraft:potion_type:weaving"
    OOZING = "minecraft:potion_type:oozing"
    INFESTED = "minecraft:potion_type:infested"
    FREEZING = "minecraft:potion_type:freezing"
    LONG_FREEZING = "minecraft:potion_type:long_freezing"
