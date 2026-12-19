import pytest

from endstone.inventory import ItemMeta, ItemStack, MapMeta


@pytest.mark.parametrize(
    "type_id, data, max_stack_size, zh_cn_name",
    [
        ("minecraft:diamond_sword", 0, 1, "钻石剑"),
        ("apple", 0, 64, "苹果"),
        ("minecraft:apple", 0, 64, "苹果"),
        ("minecraft:potion", 0, 1, "水瓶"),
        ("minecraft:potion", 7, 1, "隐身药水"),
    ],
)
def test_item_stack_matches_vanilla_item_values(server, type_id, data, max_stack_size, zh_cn_name):
    item = ItemStack(type_id, data=data)
    assert item.type == type_id
    assert item.max_stack_size == max_stack_size
    assert server.language.translate(item.translation_key, locale="zh_CN") == zh_cn_name


def test_unknown_item_type_raises():
    with pytest.raises(ValueError):
        ItemStack("non_existent_item")


@pytest.mark.parametrize("amount", [-1, 0, 256])
def test_amount_outside_one_to_255_raises(amount):
    with pytest.raises(ValueError, match=f"Item stack amount must be between 1 to 255, got {amount}."):
        ItemStack("minecraft:apple", amount)


@pytest.mark.parametrize(
    "type_id, meta_class",
    [
        ("minecraft:air", None),
        ("minecraft:apple", ItemMeta),
        ("minecraft:diamond_sword", ItemMeta),
        ("minecraft:filled_map", MapMeta),
    ],
)
def test_item_gets_the_meta_class_of_its_type(type_id, meta_class):
    meta = ItemStack(type_id).item_meta
    if meta_class is None:
        assert meta is None
    else:
        assert type(meta) is meta_class


def test_map_meta_with_a_map_id_is_not_applicable_to_a_sword():
    meta = ItemStack("minecraft:filled_map").item_meta
    meta.map_id = 1
    assert not ItemStack("minecraft:diamond_sword").set_item_meta(meta)
    assert ItemStack("minecraft:filled_map").set_item_meta(meta)


def test_assigning_item_meta_applies_it():
    item = ItemStack("minecraft:filled_map")
    meta = item.item_meta
    meta.map_id = 1
    item.item_meta = meta
    assert item.item_meta.map_id == 1


def test_assigning_item_meta_of_another_item_type_raises():
    meta = ItemStack("minecraft:filled_map").item_meta
    meta.map_id = 1
    item = ItemStack("minecraft:diamond_sword")
    with pytest.raises(ValueError, match="not applicable"):
        item.item_meta = meta
