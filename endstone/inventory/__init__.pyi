"""Classes relating to player inventories and item interactions."""

import collections.abc
import enum
import typing

from endstone import Identifier
from endstone.enchantments import Enchantment
from endstone.map import MapView
from endstone.nbt import CompoundTag

__all__ = [
    "BlastingRecipe",
    "BookMeta",
    "CampfireRecipe",
    "CookingRecipe",
    "CraftingRecipe",
    "CrossbowMeta",
    "EquipmentSlot",
    "FurnaceRecipe",
    "Inventory",
    "ItemFactory",
    "ItemMeta",
    "ItemStack",
    "ItemType",
    "MapMeta",
    "PlayerInventory",
    "Recipe",
    "RecipeChoice",
    "ShapedRecipe",
    "ShapelessRecipe",
    "SmokingRecipe",
    "WritableBookMeta",
]

class ItemStack:
    """Represents a stack of items."""
    def __init__(self, type: Identifier[ItemType] | str, amount: int = 1, data: int = 0) -> None: ...
    @property
    def type(self) -> ItemType:
        """Gets or sets the type of this item."""

    @type.setter
    def type(self, arg1: str) -> None: ...
    @property
    def amount(self) -> int:
        """Gets or sets the amount of items in this stack."""

    @amount.setter
    def amount(self, arg1: int) -> None: ...
    @property
    def data(self) -> int:
        """Gets or sets the data for this stack of items."""

    @data.setter
    def data(self, arg1: int) -> None: ...
    @property
    def translation_key(self) -> str:
        """Get the translation key for this item."""

    @property
    def max_stack_size(self) -> int:
        """Get the maximum stack size for this item."""

    def is_similar(self, other: ItemStack) -> bool:
        """
        Checks if the two stacks are equal, but does not consider stack size (amount).
        """

    @property
    def item_meta(self) -> ItemMeta | None:
        """
        Gets a copy of the ItemMeta of this ItemStack, or sets it and raises if it is not applicable.
        """

    @item_meta.setter
    def item_meta(self, arg1: ItemMeta | None) -> None: ...
    def set_item_meta(self, meta: ItemMeta | None) -> bool:
        """Set the ItemMeta of this ItemStack."""

    @property
    def nbt(self) -> CompoundTag:
        """Gets or sets the NBT compound tag of this item stack."""

    @nbt.setter
    def nbt(self, arg1: CompoundTag) -> None: ...
    def __eq__(self, arg0: ItemStack) -> bool: ...
    def __ne__(self, arg0: ItemStack) -> bool: ...
    def __str__(self) -> str: ...

class EquipmentSlot(enum.Enum):
    HAND = 0
    OFF_HAND = 1
    FEET = 2
    LEGS = 3
    CHEST = 4
    HEAD = 5
    BODY = 6
    """Only for certain entities such as horses and wolves."""

class ItemType:
    """Represents an item type."""
    def __str__(self) -> str: ...
    def __repr__(self) -> str: ...
    def __hash__(self) -> int: ...
    @typing.overload
    def __eq__(self, arg0: ItemType) -> bool: ...
    @typing.overload
    def __eq__(self, arg0: str) -> bool: ...
    @typing.overload
    def __eq__(self, arg0: Identifier) -> bool: ...
    @typing.overload
    def __ne__(self, arg0: ItemType) -> bool: ...
    @typing.overload
    def __ne__(self, arg0: str) -> bool: ...
    @typing.overload
    def __ne__(self, arg0: Identifier) -> bool: ...

    AIR = "minecraft:air"
    """The identifier of the air item type."""

    @property
    def id(self) -> Identifier[ItemType]:
        """Return the identifier of this item type."""

    @property
    def translation_key(self) -> str:
        """Get the translation key, suitable for use in a translation component."""

    def get_translation_key(self, data: int = 0) -> str:
        """Get the translation key, suitable for use in a translation component."""

    @property
    def max_stack_size(self) -> int:
        """Gets the maximum amount of this item type that can be held in a stack."""

    @property
    def max_durability(self) -> int:
        """Gets the maximum durability of this item type"""

    def create_item_stack(self, amount: int = 1) -> ItemStack:
        """Constructs a new ItemStack with this item type."""

    @staticmethod
    def get(name: Identifier[ItemType] | str) -> ItemType | None:
        """Attempts to get the ItemType with the given name."""

class RecipeChoice:
    """
    Represents a potential item match within a recipe.

    All choices within a recipe must be satisfied for it to be craftable.
    """
    def test(self, item: ItemStack) -> bool:
        """
        Checks whether an item satisfies this choice, ignoring its name and lore.

        A choice read from one of the server's cooking recipes accepts a stack with enchantments or an item lock; every
        other choice rejects it.
        """

    class ItemTypeChoice(RecipeChoice):
        """
        Represents a choice that will be valid if the item type matches any of the item types in the set.
        """
        def __init__(self, item_types: list[Identifier[ItemType] | str]) -> None: ...
        @property
        def item_types(self) -> list[Identifier[ItemType]]:
            """Gets the item types which satisfy this choice."""

    class ExactChoice(RecipeChoice):
        """
        Represents a choice that will be valid only if one of the stacks is matched by item type and data.

        The NBT of these stacks is ignored.
        """
        def __init__(self, choices: list[ItemStack]) -> None: ...
        @property
        def choices(self) -> list[ItemStack]:
            """Gets the items which satisfy this choice."""

    class PredicateChoice(RecipeChoice):
        """
        Represents a choice that will be valid only if an item matches the predicate of a server recipe, such as a
        Molang expression.
        """

class Recipe:
    """Represents some type of crafting recipe."""
    @property
    def result(self) -> ItemStack:
        """Get the result of this recipe."""

class CraftingRecipe(Recipe):
    """Represents a shaped or shapeless crafting recipe."""
    @property
    def id(self) -> Identifier[Recipe]:
        """Get the identifier of this recipe."""

class ShapedRecipe(CraftingRecipe):
    """Represents a shaped (ie normal) crafting recipe."""
    def __init__(self, id: Identifier[Recipe] | str, result: ItemStack) -> None: ...
    @property
    def shape(self) -> list[str]:
        """
        Gets or sets the rows of the shape.

        Each character represents a different ingredient; excluding space characters, which must be empty, exactly
        what each character represents is set separately.

        Raises:
            ValueError: If the rows are not 1 to 3 rows of 1 to 3 characters, all of the same length.
        """

    @shape.setter
    def shape(self, arg1: list[str]) -> ShapedRecipe: ...
    def set_ingredient(self, key: str, ingredient: RecipeChoice) -> ShapedRecipe:
        """
        Sets the `RecipeChoice` that a character in the recipe shape refers to.

        Args:
            key: The character that represents the ingredient in the shape.
            ingredient: The ingredient.

        Returns:
            The changed recipe, so you can chain calls.

        Raises:
            ValueError: If the key is a space character or does not appear in the shape.
        """

    @property
    def choice_map(self) -> dict[str, RecipeChoice | None]:
        """Get a copy of the choice map."""

class ShapelessRecipe(CraftingRecipe):
    """
    Represents a shapeless recipe, where the arrangement of the ingredients on the crafting grid does not matter.
    """
    def __init__(self, id: Identifier[Recipe] | str, result: ItemStack) -> None: ...
    def add_ingredient(self, ingredient: RecipeChoice) -> ShapelessRecipe:
        """
        Adds the specified ingredient.

        Args:
            ingredient: The ingredient to add.

        Returns:
            The changed recipe, so you can chain calls.

        Raises:
            ValueError: If the recipe already has 9 ingredients.
        """

    @property
    def choice_list(self) -> list[RecipeChoice]:
        """Get the list of ingredient choices."""

class CookingRecipe(Recipe):
    """Represents a cooking recipe."""
    @property
    def id(self) -> Identifier[Recipe]:
        """Get the identifier of this recipe."""

    @property
    def input_choice(self) -> RecipeChoice:
        """Get the input choice."""

class FurnaceRecipe(CookingRecipe):
    """Represents a furnace recipe."""
    def __init__(self, id: Identifier[Recipe] | str, result: ItemStack, input: RecipeChoice) -> None: ...

class BlastingRecipe(CookingRecipe):
    """Represents a blasting recipe."""
    def __init__(self, id: Identifier[Recipe] | str, result: ItemStack, input: RecipeChoice) -> None: ...

class SmokingRecipe(CookingRecipe):
    """Represents a smoking recipe."""
    def __init__(self, id: Identifier[Recipe] | str, result: ItemStack, input: RecipeChoice) -> None: ...

class CampfireRecipe(CookingRecipe):
    """Represents a campfire recipe."""
    def __init__(self, id: Identifier[Recipe] | str, result: ItemStack, input: RecipeChoice) -> None: ...

class ItemMeta:
    """Represents the metadata of a generic item."""
    def clone(self) -> ItemMeta:
        """Creates a clone of the current metadata."""

    @property
    def has_display_name(self) -> bool:
        """Checks for existence of a display name."""

    @property
    def display_name(self) -> str:
        """Gets or sets the display name."""

    @display_name.setter
    def display_name(self, arg1: str | None) -> None: ...
    @property
    def has_lore(self) -> bool:
        """Checks for existence of lore."""

    @property
    def lore(self) -> list[str]:
        """Gets or sets the lore for this item."""

    @lore.setter
    def lore(self, arg1: list[str] | None) -> None: ...
    @property
    def has_damage(self) -> bool:
        """Checks to see if this item has damage."""

    @property
    def damage(self) -> int:
        """Gets or sets the damage."""

    @damage.setter
    def damage(self, arg1: int) -> None: ...
    @property
    def has_enchants(self) -> bool:
        """Checks for the existence of any enchantments."""

    def has_enchant(self, id: Identifier[Enchantment] | str) -> bool:
        """Checks for existence of the specified enchantment."""

    def has_conflicting_enchant(self, id: Identifier[Enchantment] | str) -> bool:
        """
        Checks if the specified enchantment conflicts with any enchantments in this ItemMeta.
        """

    def get_enchant_level(self, id: Identifier[Enchantment] | str) -> int:
        """Checks for the level of the specified enchantment."""

    @property
    def enchants(self) -> dict[Enchantment, int]:
        """Returns a copy the enchantments in this ItemMeta."""

    def add_enchant(self, id: Identifier[Enchantment] | str, level: int, force: bool = False) -> bool:
        """Adds the specified enchantment to this item meta."""

    def remove_enchant(self, id: Identifier[Enchantment] | str) -> bool:
        """Removes the specified enchantment from this item meta."""

    def remove_enchants(self) -> None:
        """Removes all enchantments from this item meta."""

    @property
    def has_repair_cost(self) -> bool:
        """Checks to see if this item has a repair penalty."""

    @property
    def repair_cost(self) -> int:
        """Gets or sets the repair penalty."""

    @repair_cost.setter
    def repair_cost(self, arg1: int) -> None: ...
    @property
    def is_unbreakable(self) -> bool:
        """
        Gets or sets the unbreakable tag. An unbreakable item will not lose durability.
        """

    @is_unbreakable.setter
    def is_unbreakable(self, arg1: bool) -> None: ...

class MapMeta(ItemMeta):
    """Represents the metadata for a map item."""
    @property
    def has_map_id(self) -> bool:
        """Checks for existence of a map ID number."""

    @property
    def map_id(self) -> int:
        """
        Gets or sets the map ID. This is used to determine what map is displayed.
        """

    @map_id.setter
    def map_id(self, arg1: int) -> None: ...
    @property
    def has_map_view(self) -> bool:
        """Checks for existence of an associated map."""

    @property
    def map_view(self) -> MapView | None:
        """Gets or sets the map view that is associated with this map item."""

    @map_view.setter
    def map_view(self, arg1: MapView | None) -> None: ...

class WritableBookMeta(ItemMeta):
    """Represents the metadata for a writable book."""
    @property
    def has_pages(self) -> bool:
        """Checks for the existence of pages in the book."""

    def get_page(self, page: int) -> str:
        """Gets the specified page in the book."""

    def set_page(self, page: int, data: str) -> None:
        """Sets the specified page in the book."""

    @property
    def pages(self) -> list[str]:
        """Gets or sets all the pages in the book."""

    @pages.setter
    def pages(self, arg1: list[str]) -> None: ...
    def add_page(self, *args) -> None:
        """Adds new pages to the end of the book."""

    @property
    def page_count(self) -> int:
        """Gets the number of pages in the book."""

class BookMeta(WritableBookMeta):
    """Represents the metadata for a written book."""
    class Generation(enum.Enum):
        """Represents the generation (or level of copying) of a written book."""

        ORIGINAL = 0
        """Book written into a book-and-quill. Can be copied."""

        COPY_OF_ORIGINAL = 1
        """Book that was copied from an original."""

        COPY_OF_COPY = 2
        """Book that was copied from a copy. Can't be copied."""

    @property
    def has_title(self) -> bool:
        """Checks for the existence of a title in the book."""

    @property
    def title(self) -> str | None:
        """
        Gets or sets the title of the book. Raises ValueError for a title longer than 16 bytes.
        """

    @title.setter
    def title(self, arg1: str | None) -> None: ...
    @property
    def has_author(self) -> bool:
        """Checks for the existence of an author in the book."""

    @property
    def author(self) -> str | None:
        """Gets or sets the author of the book."""

    @author.setter
    def author(self, arg1: str | None) -> None: ...
    @property
    def has_generation(self) -> bool:
        """Checks for the existence of generation level in the book."""

    @property
    def generation(self) -> Generation | None:
        """Gets or sets the generation of the book."""

    @generation.setter
    def generation(self, arg1: Generation | None) -> None: ...

class CrossbowMeta(ItemMeta):
    """Represents the metadata for a crossbow."""
    @property
    def has_charged_projectile(self) -> bool:
        """Returns whether the crossbow has a charged projectile."""

    @property
    def charged_projectile(self) -> ItemStack | None:
        """Gets or sets the charged projectile. Set to None to clear."""

    @charged_projectile.setter
    def charged_projectile(self, arg1: ItemStack | None) -> None: ...

class ItemFactory:
    def get_item_meta(self, type: Identifier[ItemType] | str) -> ItemMeta | None:
        """This creates a new item meta for the item type."""

    def is_applicable(self, meta: ItemMeta | None, type: Identifier[ItemType] | str) -> bool:
        """
        This method checks the item meta to confirm that it is applicable (no data lost if applied) to the specified ItemStack
        """

    def equals(self, meta1: ItemMeta | None, meta2: ItemMeta | None) -> bool:
        """This method is used to compare two ItemMeta objects."""

    def as_meta_for(self, meta: ItemMeta, type: Identifier[ItemType] | str) -> ItemMeta | None:
        """Returns an appropriate item meta for the specified item type."""

class Inventory:
    """Interface to the various inventories."""
    @property
    def size(self) -> int:
        """Returns the size of the inventory"""

    @property
    def max_stack_size(self) -> int:
        """Returns the maximum stack size for an ItemStack in this inventory."""

    def get_item(self, index: int) -> ItemStack | None:
        """Returns the ItemStack found in the slot at the given index"""

    def set_item(self, index: int, item: ItemStack | None) -> None:
        """Stores the ItemStack at the given index of the inventory."""

    def add_item(self, *args) -> dict[int, ItemStack]:
        """
        Stores the given ItemStacks in the inventory.
        This will try to fill existing stacks and empty slots as well as it can.

        The returned map contains what it couldn't store, where the key is the index, and the value is the ItemStack.
        If all items are stored, it will return an empty dict.
        """

    def remove_item(self, *args) -> dict[int, ItemStack]:
        """
        Removes the given ItemStacks from the inventory.
        It will try to remove 'as much as possible' from the types and amounts you give as arguments.

        The returned HashMap contains what it couldn't remove, where the key is the index, and the value is the ItemStack.
        If all the given ItemStacks are removed, it will return an empty dict.
        """

    @property
    def contents(self) -> list[ItemStack | None]:
        """Returns all ItemStacks from the inventory"""

    @contents.setter
    def contents(self, arg1: list[ItemStack | None]) -> None: ...
    @typing.overload
    def contains(self, item: ItemStack, amount: int) -> bool:
        """
        Checks if the inventory contains at least the minimum amount specified of exactly matching ItemStacks.
        An ItemStack only counts if both the type and the amount of the stack match.
        """

    @typing.overload
    def contains(self, item: ItemStack) -> bool:
        """
        Checks if the inventory contains any ItemStacks with the given ItemStack.
        This will only return true if both the type and the amount of the stack match.
        """

    @typing.overload
    def contains(self, type: Identifier[ItemType] | str) -> bool:
        """
        Checks if the inventory contains any ItemStacks with the given ItemType.
        """

    @typing.overload
    def contains_at_least(self, item: ItemStack, amount: int) -> bool:
        """
        Checks if the inventory contains ItemStacks matching the given ItemStack whose amounts sum to at least the minimum amount specified.
        """

    @typing.overload
    def contains_at_least(self, type: Identifier[ItemType] | str, amount: int) -> bool:
        """
        Checks if the inventory contains any ItemStacks with the given ItemType, adding to at least the minimum amount specified.
        """

    @typing.overload
    def all(self, item: ItemStack) -> dict[int, ItemStack]:
        """
        Finds all slots in the inventory containing any ItemStacks with the given ItemStack.
        This will only match slots if both the type and the amount of the stack match
        The returned map contains entries where, the key is the slot index, and the value is the ItemStack in that slot. If no matching ItemStack is found, an empty dict is returned.
        """

    @typing.overload
    def all(self, type: Identifier[ItemType] | str) -> dict[int, ItemStack]:
        """
        Finds all slots in the inventory containing any ItemStacks with the given ItemType.
        The returned map contains entries where, the key is the slot index, and the value is the ItemStack in that slot. If no matching ItemStack is found, an empty dict is returned.
        """

    @typing.overload
    def first(self, item: ItemStack) -> int:
        """
        Returns the first slot in the inventory containing an ItemStack with the given stack.
        This will only match slots if both the type and the amount of the stack match
        The returned map contains entries where, the key is the slot index, and the value is the ItemStack in that slot. If no matching ItemStack is found, an empty dict is returned.
        """

    @typing.overload
    def first(self, type: Identifier[ItemType] | str) -> int:
        """
        Finds the first slot in the inventory containing an ItemStack with the given ItemType.
        The returned map contains entries where, the key is the slot index, and the value is the ItemStack in that slot. If no matching ItemStack is found, an empty dict is returned.
        """

    @property
    def first_empty(self) -> int:
        """Returns the first empty Slot."""

    @property
    def is_empty(self) -> bool:
        """
        Check whether this inventory is empty. An inventory is considered to be empty if there are no ItemStacks in any slot of this inventory.
        """

    @typing.overload
    def remove(self, item: ItemStack) -> None:
        """
        Removes all stacks in the inventory matching the given stack.
        This will only match a slot if both the type and the amount of the stack match
        """

    @typing.overload
    def remove(self, type: Identifier[ItemType] | str) -> None:
        """Removes all stacks in the inventory matching the given ItemType."""

    @typing.overload
    def clear(self, index: int) -> None:
        """Clears out a particular slot in the index."""

    @typing.overload
    def clear(self) -> None:
        """Clears out the whole Inventory."""

    def __len__(self) -> int:
        """Returns the size of the inventory"""

    def __getitem__(self, index: int) -> ItemStack | None:
        """Returns the ItemStack found in the slot at the given index"""

    def __setitem__(self, index: int, item: ItemStack | None) -> None:
        """Stores the ItemStack at the given index of the inventory."""

    def __iter__(self) -> collections.abc.Iterator:
        """Iterates over every slot of the inventory. Empty slots are `None`."""

    @typing.overload
    def __contains__(self, item: ItemStack) -> bool:
        """
        Checks if the inventory contains any ItemStacks with the given ItemStack.
        """

    @typing.overload
    def __contains__(self, type: Identifier[ItemType] | str) -> bool:
        """
        Checks if the inventory contains any ItemStacks with the given ItemType.
        """

class PlayerInventory(Inventory):
    """
    Interface to the inventory of a Player, including the four armor slots and any extra slots.
    """
    @property
    def helmet(self) -> ItemStack | None:
        """Gets or sets the ItemStack in the helmet slot"""

    @helmet.setter
    def helmet(self, arg1: ItemStack | None) -> None: ...
    @property
    def chestplate(self) -> ItemStack | None:
        """Gets or sets the ItemStack in the chestplate slot"""

    @chestplate.setter
    def chestplate(self, arg1: ItemStack | None) -> None: ...
    @property
    def leggings(self) -> ItemStack | None:
        """Gets or sets the ItemStack in the leg slot"""

    @leggings.setter
    def leggings(self, arg1: ItemStack | None) -> None: ...
    @property
    def boots(self) -> ItemStack | None:
        """Gets or sets the ItemStack in the boots slot"""

    @boots.setter
    def boots(self, arg1: ItemStack | None) -> None: ...
    @property
    def item_in_main_hand(self) -> ItemStack | None:
        """
        Gets or sets the item the player is currently holding in their main hand.
        """

    @item_in_main_hand.setter
    def item_in_main_hand(self, arg1: ItemStack | None) -> None: ...
    @property
    def item_in_off_hand(self) -> ItemStack | None:
        """
        Gets or sets the item the player is currently holding in their off hand.
        """

    @item_in_off_hand.setter
    def item_in_off_hand(self, arg1: ItemStack | None) -> None: ...
    @property
    def held_item_slot(self) -> int:
        """Gets or sets the slot number of the currently held item"""

    @held_item_slot.setter
    def held_item_slot(self, arg1: int) -> None: ...
