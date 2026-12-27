"""Classes relevant to attributes."""

import enum
import uuid

from endstone import Identifier

__all__ = [
    "Attribute",
    "AttributeInstance",
    "AttributeModifier",
]

class Attribute:
    """All attribute types."""

    HEALTH = "minecraft:health"
    """Health of an entity."""

    FOLLOW_RANGE = "minecraft:follow_range"
    """Range at which an entity will follow others."""

    KNOCKBACK_RESISTANCE = "minecraft:knockback_resistance"
    """Resistance of an entity to knockback."""

    MOVEMENT_SPEED = "minecraft:movement"
    """Movement speed of an entity."""

    UNDERWATER_MOVEMENT_SPEED = "minecraft:underwater_movement"
    """Movement speed of an entity underwater."""

    LAVA_MOVEMENT_SPEED = "minecraft:lava_movement"
    """Movement speed of an entity in lava."""

    ATTACK_DAMAGE = "minecraft:attack_damage"
    """Attack damage of an entity."""

    ABSORPTION = "minecraft:absorption"
    """Absorption of an entity."""

    LUCK = "minecraft:luck"
    """Luck bonus of an entity."""

    JUMP_STRENGTH = "minecraft:jump_strength"
    """Strength with which an entity will jump."""

    PLAYER_HUNGER = "minecraft:player.hunger"
    """Hunger level of a player."""

    PLAYER_SATURATION = "minecraft:player.saturation"
    """Saturation level of a player."""

    PLAYER_EXHAUSTION = "minecraft:player.exhaustion"
    """Exhaustion level of a player."""

    PLAYER_LEVEL = "minecraft:player.level"
    """Experience level of a player."""

    PLAYER_EXPERIENCE = "minecraft:player.experience"
    """Progress toward the next experience level of a player."""

    ZOMBIE_SPAWN_REINFORCEMENTS = "minecraft:zombie.spawn_reinforcements"
    """Chance of a zombie to spawn reinforcements."""

class AttributeModifier:
    """Represents an attribute modifier."""
    def __init__(self, name: str, amount: float, operation: Operation) -> None: ...

    class Operation(enum.Enum):
        """Operation to be applied."""

        ADD = 0
        """Adds (or subtracts) the specified amount to the base value."""

        MULTIPLY_BASE = 1
        """
        Multiplies the current value of the attribute by (1 + x), where x is the sum of the modifiers' amounts.
        """

        MULTIPLY = 2
        """
        For every modifier, multiplies the current value of the attribute by (1 + x), where x is the amount of the particular modifier.
        """

    ADD = Operation.ADD
    """Adds (or subtracts) the specified amount to the base value."""

    MULTIPLY_BASE = Operation.MULTIPLY_BASE
    """
    Multiplies the current value of the attribute by (1 + x), where x is the sum of the modifiers' amounts.
    """

    MULTIPLY = Operation.MULTIPLY
    """
    For every modifier, multiplies the current value of the attribute by (1 + x), where x is the amount of the particular modifier.
    """

    @property
    def unique_id(self) -> uuid.UUID:
        """Get the unique ID for this modifier."""

    @property
    def name(self) -> str:
        """Get the name of this modifier."""

    @property
    def amount(self) -> float:
        """Get the amount by which this modifier will apply the operation."""

    @property
    def operation(self) -> Operation:
        """Get the operation this modifier will apply."""

class AttributeInstance:
    """
    Represents a mutable instance of an attribute and its associated modifiers and values.
    """
    @property
    def type(self) -> Identifier[Attribute]:
        """The attribute type pertaining to this instance."""

    @property
    def base_value(self) -> float:
        """Base value of this instance before modifiers are applied."""

    @base_value.setter
    def base_value(self, arg0: float) -> None: ...
    @property
    def value(self) -> float:
        """
        Get the value of this instance after all associated modifiers have been applied.
        """

    @property
    def modifiers(self) -> list[AttributeModifier]:
        """Get all modifiers present on this instance."""

    def add_modifier(self, modifier: AttributeModifier) -> None:
        """Add a modifier to this instance."""

    def remove_modifier(self, modifier: AttributeModifier) -> None:
        """Remove a modifier from this instance."""
