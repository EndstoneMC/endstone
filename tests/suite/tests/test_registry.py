import inspect

import pytest

import endstone
from endstone import Identifier
from endstone.actor import ActorType
from endstone.block import BlockType
from endstone.enchantments import Enchantment
from endstone.inventory import ItemStack, ItemType
from endstone.potion import EffectType


@pytest.mark.parametrize(
    "registry_type, key, expected",
    [
        (Enchantment, "minecraft:protection", {"id": "minecraft:protection", "start_level": 1, "max_level": 4}),
        (Enchantment, "sharpness", {"id": "minecraft:sharpness", "start_level": 1, "max_level": 5}),
        (ItemType, "minecraft:diamond", {"id": "minecraft:diamond", "max_stack_size": 64, "max_durability": 0}),
        (ItemType, "diamond_sword", {"id": "minecraft:diamond_sword", "max_stack_size": 1, "max_durability": 1561}),
        (ActorType, "minecraft:pig", {"id": "minecraft:pig", "translation_key": "entity.pig.name"}),
        (ActorType, "cushion", {"id": "minecraft:cushion"}),
    ],
)
def test_known_key_resolves_to_the_vanilla_entry(server, registry_type, key, expected):
    registry = server.get_registry(registry_type)
    assert key in registry
    entry = registry.get(key)
    assert entry is not None
    assert registry[key] == entry
    assert registry.get_or_throw(key) == entry
    for name, value in expected.items():
        assert getattr(entry, name) == value


@pytest.mark.parametrize(
    "registry_type, key",
    [
        (Enchantment, "not_an_enchantment"),
        (Enchantment, "minecraft:not_an_enchantment"),
        (ItemType, "not_an_item"),
        (ItemType, "minecraft:not_an_item"),
        (BlockType, "not_a_block"),
        (BlockType, "minecraft:not_a_block"),
        (ActorType, "not_an_actor"),
        (ActorType, "minecraft:not_an_actor"),
    ],
)
def test_unknown_key_is_missing(server, registry_type, key):
    registry = server.get_registry(registry_type)
    assert registry.get(key) is None
    assert key not in registry
    with pytest.raises(KeyError):
        registry[key]
    with pytest.raises(KeyError):
        registry.get_or_throw(key)


@pytest.mark.parametrize(
    "registry_type, short_name, other",
    [
        (ItemType, "diamond", "diamond_sword"),
        (BlockType, "stone", "dirt"),
        (Enchantment, "sharpness", "protection"),
        (ActorType, "pig", "cow"),
    ],
)
def test_registry_type_equals_and_hashes_like_its_id(registry_type, short_name, other):
    entry = registry_type.get(f"minecraft:{short_name}")
    assert entry == registry_type.get(f"minecraft:{short_name}")
    assert entry == f"minecraft:{short_name}"
    assert entry == short_name
    assert entry != f"minecraft:{other}"
    assert entry != registry_type.get(f"minecraft:{other}")
    assert hash(entry) == hash(f"minecraft:{short_name}")
    assert {f"minecraft:{short_name}": 1}[entry] == 1


def test_registry_type_id_is_an_identifier():
    entry = ItemType.get("minecraft:diamond")
    assert isinstance(entry.id, Identifier)
    assert entry.id.namespace == "minecraft"
    assert entry.id.key == "diamond"
    assert str(entry.id) == "minecraft:diamond"


def test_identifier_equals_and_hashes_like_its_string():
    identifier = Identifier("minecraft", "diamond")
    assert identifier == Identifier("diamond")
    assert identifier == "minecraft:diamond"
    assert identifier == "diamond"
    assert identifier != "minecraft:stone"
    assert identifier != Identifier("custom", "diamond")
    assert repr(identifier) == "Identifier(minecraft:diamond)"
    assert str(identifier) == "minecraft:diamond"
    assert hash(identifier) == hash("minecraft:diamond")
    assert {"minecraft:diamond": 1}[identifier] == 1


def test_registry_accepts_an_identifier(server):
    registry = server.get_registry(ItemType)
    identifier = Identifier("minecraft:diamond")
    assert identifier in registry
    assert registry.get(identifier) == ItemType.get("minecraft:diamond")
    assert registry[identifier] == registry.get_or_throw("diamond")
    assert Identifier("minecraft:not_an_item") not in registry


def test_item_stack_accepts_an_item_type():
    stack = ItemStack(ItemType.get("minecraft:diamond"), 3)
    assert stack.type == ItemType.get("minecraft:diamond")
    assert stack.amount == 3


def test_registry_type_equals_its_identifier_constant():
    air = ItemType.get("minecraft:air")
    assert air == ItemType.AIR
    assert ItemType.AIR == air
    assert air != Identifier("minecraft:diamond")
    assert BlockType.get("minecraft:air") == BlockType.AIR
    assert ActorType.get("minecraft:cushion") == ActorType.CUSHION


def test_registry_type_has_a_constant_for_every_registry_entry(server):
    modules = [endstone, *(module for _, module in inspect.getmembers(endstone, inspect.ismodule))]
    classes = [cls for module in modules for _, cls in inspect.getmembers(module, inspect.isclass)]
    listed, constants = set(), set()
    for registry_type in classes:
        if registry_type in (BlockType, ItemType):
            continue
        try:
            registry = server.get_registry(registry_type)
        except TypeError:
            continue
        name = registry_type.__name__
        listed |= {(name, str(entry.id)) for entry in registry}
        constants |= {(name, str(getattr(registry_type, attr))) for attr in dir(registry_type) if attr.isupper()}
    assert ("ActorType", "minecraft:pig") in listed
    assert listed == constants


def test_registry_lists_every_actor_type(server, bot):
    sent = {entry["id"].value for entry in bot.actor_identifiers["idlist"]}
    listed = {str(actor_type.id) for actor_type in server.get_registry(ActorType)}
    assert sent == listed


async def test_effect_type_has_a_constant_for_every_effect(env, server, bot):
    player = server.get_player(bot.name)
    player.is_op = True
    try:
        await env.until(
            lambda: (
                bot.available_commands is not None
                and any(enum.name == "Effect" for enum in bot.available_commands.enums)
            )
        )
        commands = bot.available_commands
    finally:
        player.is_op = False
    effects = next(enum for enum in commands.enums if enum.name == "Effect")
    sent = {f"minecraft:{commands.enum_values[index]}" for index in effects.values}
    assert sent == {str(getattr(EffectType, attr)) for attr in dir(EffectType) if attr.isupper()}
