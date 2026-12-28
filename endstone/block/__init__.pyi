"""Classes relating to the blocks in a world, including special states."""

import collections.abc
import enum
import typing

from endstone import Identifier
from endstone.level import Dimension, Location

__all__ = [
    "Block",
    "BlockData",
    "BlockFace",
    "BlockList",
    "BlockState",
    "BlockType",
]

class Block:
    """Represents a block."""
    @property
    def type(self) -> BlockType:
        """Gets or sets the type of the block."""

    def set_type(self, type: Identifier[BlockType] | str, apply_physics: bool = True) -> None:
        """Sets the type of this block"""

    @property
    def data(self) -> BlockData:
        """Gets the complete data for this block"""

    def set_data(self, data: BlockData, apply_physics: bool = True) -> None:
        """Sets the complete data for this block"""

    @typing.overload
    def get_relative(self, offset_x: int, offset_y: int, offset_z: int) -> Block:
        """Gets the block at the given offsets"""

    @typing.overload
    def get_relative(self, face: BlockFace, distance: int = 1) -> Block:
        """Gets the block at the given distance of the given face"""

    @property
    def dimension(self) -> Dimension:
        """Gets the dimension which contains this Block"""

    @property
    def x(self) -> int:
        """Gets the x-coordinate of this block"""

    @property
    def y(self) -> int:
        """Gets the y-coordinate of this block"""

    @property
    def z(self) -> int:
        """Gets the z-coordinate of this block"""

    @property
    def location(self) -> Location:
        """Gets the Location of the block"""

    def capture_state(self) -> BlockState:
        """
        Captures the current state of this block. The returned object will never be updated, and you are not guaranteed that (for example) a sign is still a sign after you capture its state.
        """

    def __str__(self) -> str: ...

class BlockList:
    """A list of blocks that edits the list it was read from."""
    @typing.overload
    def __init__(self) -> None: ...
    @typing.overload
    def __init__(self, arg0: list[Block]) -> None:
        """Copy constructor"""

    @typing.overload
    def __init__(self, arg0: collections.abc.Iterable) -> None: ...
    def __eq__(self, arg0: list[Block]) -> bool: ...
    def __ne__(self, arg0: list[Block]) -> bool: ...
    def count(self, x: Block) -> int:
        """Return the number of times ``x`` appears in the list"""

    def remove(self, x: Block) -> None:
        """
        Remove the first item from the list whose value is x. It is an error if there is no such item.
        """

    def __contains__(self, x: Block) -> bool:
        """Return true the container contains ``x``"""

    def append(self, x: Block) -> None:
        """Add an item to the end of the list"""

    def clear(self) -> None:
        """Clear the contents"""

    @typing.overload
    def extend(self, L: list[Block]) -> None: ...
    @typing.overload
    def extend(self, L: collections.abc.Iterable) -> None:
        """Extend the list by appending all the items in the given list"""

    def insert(self, i: int, x: Block) -> None:
        """Insert an item at a given position."""

    @typing.overload
    def pop(self) -> Block:
        """Remove and return the last item"""

    @typing.overload
    def pop(self, i: int) -> Block:
        """Remove and return the item at index ``i``"""

    @typing.overload
    def __setitem__(self, arg0: int, arg1: Block) -> None: ...
    @typing.overload
    def __setitem__(self, arg0: slice, arg1: list[Block]) -> None:
        """Assign list elements using a slice object"""

    @typing.overload
    def __getitem__(self, s: slice) -> list[Block]:
        """Retrieve list elements using a slice object"""

    @typing.overload
    def __getitem__(self, arg0: int) -> Block: ...
    @typing.overload
    def __delitem__(self, arg0: int) -> None:
        """Delete the list elements at index ``i``"""

    @typing.overload
    def __delitem__(self, arg0: slice) -> None:
        """Delete list elements using a slice object"""

    def __iter__(self) -> collections.abc.Iterator[Block]: ...
    def __bool__(self) -> bool:
        """Check whether the list is nonempty"""

    def __len__(self) -> int: ...

class BlockFace(enum.Enum):
    DOWN = 0
    UP = 1
    NORTH = 2
    SOUTH = 3
    WEST = 4
    EAST = 5
    SELF = 6

class BlockType:
    """Represents a block type."""
    def __str__(self) -> str: ...
    def __repr__(self) -> str: ...
    def __hash__(self) -> int: ...
    @typing.overload
    def __eq__(self, arg0: BlockType) -> bool: ...
    @typing.overload
    def __eq__(self, arg0: str) -> bool: ...
    @typing.overload
    def __eq__(self, arg0: Identifier) -> bool: ...
    @typing.overload
    def __ne__(self, arg0: BlockType) -> bool: ...
    @typing.overload
    def __ne__(self, arg0: str) -> bool: ...
    @typing.overload
    def __ne__(self, arg0: Identifier) -> bool: ...

    AIR = "minecraft:air"
    """The identifier of the air block type."""

    @property
    def id(self) -> Identifier[BlockType]:
        """Return the identifier of this block type."""

    @property
    def translation_key(self) -> str:
        """Get the translation key, suitable for use in a translation component."""

    @property
    def has_item_type(self) -> bool:
        """Returns true if this BlockType has a corresponding ItemType."""

    def create_block_data(self) -> BlockData:
        """
        Creates a new BlockData instance for this block type, with all properties initialized to defaults.
        """

    @staticmethod
    def get(name: Identifier[BlockType] | str) -> BlockType | None:
        """Attempts to get the BlockType with the given name."""

class BlockData:
    """Represents the data related to a live block"""
    @property
    def type(self) -> BlockType:
        """Get the block type represented by this block data."""

    @property
    def translation_key(self) -> str:
        """Get the translation key, suitable for use in a translation component."""

    @property
    def block_states(self) -> dict[str, bool | str | int]:
        """Gets the block states for this block."""

    @property
    def runtime_id(self) -> int:
        """Gets the runtime id for this block."""

    def __str__(self) -> str: ...

class BlockState:
    """
    Represents a captured state of a block, which will not update automatically.
    """
    @property
    def block(self) -> Block:
        """Gets the block represented by this block state."""

    @property
    def type(self) -> BlockType:
        """Gets or sets the type of this block state."""

    @type.setter
    def type(self, arg1: Identifier[BlockType] | str) -> None: ...
    @property
    def data(self) -> BlockData:
        """Gets or sets the data for this block state."""

    @data.setter
    def data(self, arg1: BlockData) -> None: ...
    @property
    def dimension(self) -> Dimension:
        """
        Gets the dimension which contains the block represented by this block state.
        """

    @property
    def x(self) -> int:
        """Gets the x-coordinate of this block state."""

    @property
    def y(self) -> int:
        """Gets the y-coordinate of this block state."""

    @property
    def z(self) -> int:
        """Gets the z-coordinate of this block state."""

    @property
    def location(self) -> Location:
        """Gets the location of this block state."""

    def update(self, force: bool = False, apply_physics: bool = True) -> bool:
        """Attempts to update the block represented by this state."""

    def __str__(self) -> str: ...
