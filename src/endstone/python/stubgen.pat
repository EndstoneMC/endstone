# Stub pieces with no pybind11 counterpart. Because they live here rather than
# in the committed .pyi files, generation never consumes its own output.
#
# Queries are re.search, so anchor every one.

^endstone\.__prefix__$:
    \import typing
    \from ._version import __version__
    \export __version__, Identifier, Registry
    _T = typing.TypeVar("_T")

# The three concrete registries are presented as one generic Registry below.
^endstone\.(BlockType|Enchantment|ItemType)Registry$:

^endstone\.Identifier$:

^endstone\.Server\.get_registry$:
    def get_registry(self, type: typing.Type[_T]) -> Registry[_T]:
        \doc

^endstone\.__suffix__$:
    class Identifier(typing.Generic[_T]):
        """
        Represents a string based identifier which consists of two components - a namespace and a key.
        """
        @typing.overload
        def __init__(self, id: str) -> None:
            """
            Create an identifier from a string such as `namespace:key`, using the `minecraft` namespace when none is given.
            """
        @typing.overload
        def __init__(self, namespace_: str, key: str) -> None:
            """
            Create an identifier in a specific namespace.
            """
        @property
        def namespace(self) -> str:
            """
            The namespace of this identifier.
            """
        @property
        def key(self) -> str:
            """
            The key of this identifier.
            """
        def __eq__(self, other: object) -> bool: ...
        def __ne__(self, other: object) -> bool: ...
        def __hash__(self) -> int: ...
    class Registry(typing.Generic[_T]):
        """
        Presents a registry
        """
        def get(self, key: Identifier[_T] | str) -> _T | None:
            """
            Get the object by its key.
            """
            ...
        def get_or_throw(self, key: Identifier[_T] | str) -> _T:
            """
            Get the object by its key or throw if missing.
            """
            ...
        def __getitem__(self, key: Identifier[_T] | str) -> _T: ...
        def __iter__(self) -> typing.Iterator[_T]: ...
        def __contains__(self, key: Identifier[_T] | str) -> bool: ...

^endstone\.PlayerSet$:
^endstone\.command\.CommandSenderSet$:
^endstone\.permissions\.PermissionMap$:
^endstone\.permissions\.(KeysView|ValuesView|ItemsView)$:
