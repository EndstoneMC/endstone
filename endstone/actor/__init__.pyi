"""
Classes relating to actors (entities) that can exist in a world, including all players, monsters, projectiles, etc.
"""

import typing

from endstone import Identifier
from endstone.command import CommandSender
from endstone.inventory import ItemStack
from endstone.level import Dimension, Level, Location
from endstone.potion import Effect, EffectType
from endstone.util import Vector

__all__ = [
    "Actor",
    "ActorType",
    "Item",
    "Mob",
]

class Actor(CommandSender):
    """Represents a base actor in the level."""
    @property
    def type(self) -> ActorType:
        """Gets the type of the actor."""

    @property
    def runtime_id(self) -> int:
        """Returns the runtime id for this actor."""

    @property
    def location(self) -> Location:
        """Gets the actor's current position."""

    @property
    def velocity(self) -> Vector:
        """Gets this actor's current velocity."""

    @property
    def is_on_ground(self) -> bool:
        """Returns true if the actor is supported by a block, i.e. on ground."""

    @property
    def is_in_water(self) -> bool:
        """Returns true if the actor is in water."""

    @property
    def is_in_lava(self) -> bool:
        """Returns true if the actor is in lava."""

    @property
    def level(self) -> Level:
        """Gets the current Level this actor resides in."""

    @property
    def dimension(self) -> Dimension:
        """Gets the current Dimension this actor resides in."""

    def set_rotation(self, yaw: float, pitch: float) -> None:
        """Sets the actor's rotation."""

    @typing.overload
    def teleport(self, location: Location) -> bool:
        """
        Teleports this actor to the given location.

        Args:
            location: New location to teleport this actor to.

        Raises:
            ValueError: If the location has no dimension.
        """

    @typing.overload
    def teleport(self, target: Actor) -> bool:
        """Teleports this actor to the target Actor."""

    @property
    def id(self) -> int:
        """Returns a unique id for this actor."""

    def remove(self) -> None:
        """Remove this actor from the level."""

    @property
    def is_valid(self) -> bool:
        """
        Returns false if the entity has died, been despawned for some other reason, or has not been added to the level.
        """

    @property
    def is_dead(self) -> bool:
        """Returns true if this actor has been marked for removal."""

    @property
    def scoreboard_tags(self) -> list[str]:
        """Returns a list of scoreboard tags for this actor."""

    def add_scoreboard_tag(self, tag: str) -> bool:
        """Adds a tag to this actor."""

    def remove_scoreboard_tag(self, tag: str) -> bool:
        """Removes a given tag from this actor."""

    @property
    def is_name_tag_visible(self) -> bool:
        """Gets or sets if the actor's name tag is visible or not."""

    @is_name_tag_visible.setter
    def is_name_tag_visible(self, arg1: bool) -> None: ...
    @property
    def is_name_tag_always_visible(self) -> bool:
        """Gets or sets if the actor's name tag is always visible or not."""

    @is_name_tag_always_visible.setter
    def is_name_tag_always_visible(self, arg1: bool) -> None: ...
    @property
    def name_tag(self) -> str:
        """Gets or sets the current name tag of the actor."""

    @name_tag.setter
    def name_tag(self, arg1: str) -> None: ...
    @property
    def score_tag(self) -> str:
        """
        Gets or sets the current score tag of the actor. Only players have one; setting it on any other actor has no effect.
        """

    @score_tag.setter
    def score_tag(self, arg1: str) -> None: ...

class Mob(Actor):
    """
    Represents a mobile entity (i.e. living entity), such as a monster or player.
    """
    @property
    def is_gliding(self) -> bool:
        """Checks to see if an actor is gliding, such as using an Elytra."""

    @property
    def is_swimming(self) -> bool:
        """Checks to see if an actor is swimming."""

    @property
    def health(self) -> int:
        """
        Gets or sets the entity's health from 0 to its max possible value, where 0 is dead.
        """

    @health.setter
    def health(self, arg1: int) -> None: ...
    @property
    def max_health(self) -> int:
        """Gets or sets the maximum health this entity has."""

    @max_health.setter
    def max_health(self, arg1: int) -> None: ...
    def add_effect(self, effect: Effect) -> bool:
        """
        Adds the given effect to this mob.

        Args:
            effect: Effect to be added.

        Returns:
            Whether the effect could be added.

        Raises:
            RuntimeError: If called from a thread other than the server thread.
        """

    def add_effects(self, effects: list[Effect]) -> bool:
        """
        Attempts to add all of the given effects to this mob.

        Args:
            effects: The effects to add.

        Returns:
            Whether all of the effects could be added.

        Raises:
            RuntimeError: If called from a thread other than the server thread.
        """

    def remove_effect(self, type: Identifier[EffectType] | str) -> None:
        """Removes any effects of the given type that are present on this mob."""

    def clear_active_effects(self) -> bool:
        """
        Removes all effects that are currently active on this mob, and returns whether any was removed.
        """

    def has_effect(self, type: Identifier[EffectType] | str) -> bool:
        """Checks whether this mob has an effect of the given type."""

    def get_effect(self, type: Identifier[EffectType] | str) -> Effect | None:
        """
        Returns the active effect of the specified type, or `None` if not present.
        """

    @property
    def active_effects(self) -> list[Effect]:
        """All currently active effects on this mob."""

class ActorType:
    """Represents an actor type."""
    def __str__(self) -> str: ...
    def __repr__(self) -> str: ...
    def __hash__(self) -> int: ...
    @typing.overload
    def __eq__(self, arg0: ActorType) -> bool: ...
    @typing.overload
    def __eq__(self, arg0: str) -> bool: ...
    @typing.overload
    def __eq__(self, arg0: Identifier) -> bool: ...
    @typing.overload
    def __ne__(self, arg0: ActorType) -> bool: ...
    @typing.overload
    def __ne__(self, arg0: str) -> bool: ...
    @typing.overload
    def __ne__(self, arg0: Identifier) -> bool: ...

    ALLAY = "minecraft:allay"
    ARMADILLO = "minecraft:armadillo"
    AXOLOTL = "minecraft:axolotl"
    BAT = "minecraft:bat"
    BEE = "minecraft:bee"
    CAMEL = "minecraft:camel"
    CAMEL_HUSK = "minecraft:camel_husk"
    CAT = "minecraft:cat"
    CHICKEN = "minecraft:chicken"
    COD = "minecraft:cod"
    COPPER_GOLEM = "minecraft:copper_golem"
    COW = "minecraft:cow"
    DOLPHIN = "minecraft:dolphin"
    DONKEY = "minecraft:donkey"
    FOX = "minecraft:fox"
    FROG = "minecraft:frog"
    GLOW_SQUID = "minecraft:glow_squid"
    GOAT = "minecraft:goat"
    HAPPY_GHAST = "minecraft:happy_ghast"
    HOGLIN = "minecraft:hoglin"
    HORSE = "minecraft:horse"
    IRON_GOLEM = "minecraft:iron_golem"
    LLAMA = "minecraft:llama"
    MOOSHROOM = "minecraft:mooshroom"
    MULE = "minecraft:mule"
    NAUTILUS = "minecraft:nautilus"
    OCELOT = "minecraft:ocelot"
    PANDA = "minecraft:panda"
    PARROT = "minecraft:parrot"
    PIG = "minecraft:pig"
    POLAR_BEAR = "minecraft:polar_bear"
    PUFFERFISH = "minecraft:pufferfish"
    RABBIT = "minecraft:rabbit"
    SALMON = "minecraft:salmon"
    SHEEP = "minecraft:sheep"
    SKELETON_HORSE = "minecraft:skeleton_horse"
    SNIFFER = "minecraft:sniffer"
    SNOW_GOLEM = "minecraft:snow_golem"
    SQUID = "minecraft:squid"
    STRIDER = "minecraft:strider"
    TADPOLE = "minecraft:tadpole"
    TRADER_LLAMA = "minecraft:trader_llama"
    TROPICALFISH = "minecraft:tropicalfish"
    TURTLE = "minecraft:turtle"
    WANDERING_TRADER = "minecraft:wandering_trader"
    WOLF = "minecraft:wolf"
    ZOMBIE_HORSE = "minecraft:zombie_horse"
    BLAZE = "minecraft:blaze"
    BOGGED = "minecraft:bogged"
    BREEZE = "minecraft:breeze"
    CAVE_SPIDER = "minecraft:cave_spider"
    CREAKING = "minecraft:creaking"
    CREEPER = "minecraft:creeper"
    DROWNED = "minecraft:drowned"
    ELDER_GUARDIAN = "minecraft:elder_guardian"
    ELDER_GUARDIAN_GHOST = "minecraft:elder_guardian_ghost"
    ENDERMAN = "minecraft:enderman"
    ENDERMITE = "minecraft:endermite"
    EVOCATION_ILLAGER = "minecraft:evocation_illager"
    FROSTBITE = "minecraft:frostbite"
    GHAST = "minecraft:ghast"
    GUARDIAN = "minecraft:guardian"
    HUSK = "minecraft:husk"
    MAGMA_CUBE = "minecraft:magma_cube"
    PARCHED = "minecraft:parched"
    PHANTOM = "minecraft:phantom"
    PIGLIN = "minecraft:piglin"
    PIGLIN_BRUTE = "minecraft:piglin_brute"
    PILLAGER = "minecraft:pillager"
    RAVAGER = "minecraft:ravager"
    SHULKER = "minecraft:shulker"
    SILVERFISH = "minecraft:silverfish"
    SKELETON = "minecraft:skeleton"
    SLIME = "minecraft:slime"
    SPIDER = "minecraft:spider"
    STRAY = "minecraft:stray"
    SULFUR_CUBE = "minecraft:sulfur_cube"
    VEX = "minecraft:vex"
    VINDICATOR = "minecraft:vindicator"
    WARDEN = "minecraft:warden"
    WITCH = "minecraft:witch"
    WITHER = "minecraft:wither"
    WITHER_SKELETON = "minecraft:wither_skeleton"
    ZOGLIN = "minecraft:zoglin"
    ZOMBIE = "minecraft:zombie"
    ZOMBIE_NAUTILUS = "minecraft:zombie_nautilus"
    ZOMBIE_PIGMAN = "minecraft:zombie_pigman"
    ZOMBIE_VILLAGER = "minecraft:zombie_villager"
    ZOMBIE_VILLAGER_V2 = "minecraft:zombie_villager_v2"
    VILLAGER = "minecraft:villager"
    VILLAGER_V2 = "minecraft:villager_v2"
    AGENT = "minecraft:agent"
    ARMOR_STAND = "minecraft:armor_stand"
    ENDER_DRAGON = "minecraft:ender_dragon"
    NPC = "minecraft:npc"
    PLAYER = "minecraft:player"
    TRIPOD_CAMERA = "minecraft:tripod_camera"
    AREA_EFFECT_CLOUD = "minecraft:area_effect_cloud"
    ARROW = "minecraft:arrow"
    BALLOON = "minecraft:balloon"
    BOAT = "minecraft:boat"
    BREEZE_WIND_CHARGE_PROJECTILE = "minecraft:breeze_wind_charge_projectile"
    CHEST_BOAT = "minecraft:chest_boat"
    CHEST_MINECART = "minecraft:chest_minecart"
    COMMAND_BLOCK_MINECART = "minecraft:command_block_minecart"
    CUSHION = "minecraft:cushion"
    DRAGON_FIREBALL = "minecraft:dragon_fireball"
    EGG = "minecraft:egg"
    ENDER_CRYSTAL = "minecraft:ender_crystal"
    ENDER_PEARL = "minecraft:ender_pearl"
    EVOCATION_FANG = "minecraft:evocation_fang"
    EYE_OF_ENDER_SIGNAL = "minecraft:eye_of_ender_signal"
    FALLING_BLOCK = "minecraft:falling_block"
    FIREBALL = "minecraft:fireball"
    FIREWORKS_ROCKET = "minecraft:fireworks_rocket"
    FISHING_HOOK = "minecraft:fishing_hook"
    HOPPER_MINECART = "minecraft:hopper_minecart"
    ICE_BALL = "minecraft:ice_ball"
    ICE_BOMB = "minecraft:ice_bomb"
    ITEM = "minecraft:item"
    LEASH_KNOT = "minecraft:leash_knot"
    LIGHTNING_BOLT = "minecraft:lightning_bolt"
    LINGERING_POTION = "minecraft:lingering_potion"
    LLAMA_SPIT = "minecraft:llama_spit"
    MINECART = "minecraft:minecart"
    OMINOUS_ITEM_SPAWNER = "minecraft:ominous_item_spawner"
    PAINTING = "minecraft:painting"
    SHULKER_BULLET = "minecraft:shulker_bullet"
    SMALL_FIREBALL = "minecraft:small_fireball"
    SNOWBALL = "minecraft:snowball"
    SPLASH_POTION = "minecraft:splash_potion"
    THROWN_TRIDENT = "minecraft:thrown_trident"
    TNT = "minecraft:tnt"
    TNT_MINECART = "minecraft:tnt_minecart"
    WIND_CHARGE_PROJECTILE = "minecraft:wind_charge_projectile"
    WITHER_SKULL = "minecraft:wither_skull"
    WITHER_SKULL_DANGEROUS = "minecraft:wither_skull_dangerous"
    XP_BOTTLE = "minecraft:xp_bottle"
    XP_ORB = "minecraft:xp_orb"
    @property
    def id(self) -> Identifier[ActorType]:
        """Return the identifier of this actor type."""

    @property
    def translation_key(self) -> str:
        """Get the translation key, suitable for use in a translation component."""

    @staticmethod
    def get(name: Identifier[ActorType] | str) -> ActorType | None:
        """Attempts to get the ActorType with the given name."""

class Item(Actor):
    """Represents a base actor in the level."""
    @property
    def item_stack(self) -> ItemStack:
        """Gets or sets the item stack associated with this item drop."""

    @item_stack.setter
    def item_stack(self, arg1: ItemStack) -> None: ...
    @property
    def pickup_delay(self) -> int:
        """
        Gets or sets the delay before this Item is available to be picked up by players.
        """

    @pickup_delay.setter
    def pickup_delay(self, arg1: int) -> None: ...
    @property
    def is_unlimited_lifetime(self) -> bool:
        """Gets or sets if this Item lives forever"""

    @is_unlimited_lifetime.setter
    def is_unlimited_lifetime(self, arg1: bool) -> None: ...
    @property
    def thrower(self) -> int | None:
        """Gets or sets the thrower of this item."""

    @thrower.setter
    def thrower(self, arg1: int | None) -> None: ...
