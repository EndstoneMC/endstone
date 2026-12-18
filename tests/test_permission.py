import pytest

from endstone.permissions import Permission


def test_children_edits_reach_the_permission() -> None:
    permission = Permission("test.parent")
    permission.children["test.child"] = True
    assert dict(permission.children) == {"test.child": True}
    del permission.children["test.child"]
    assert len(permission.children) == 0


def test_children_accepts_a_dict() -> None:
    permission = Permission("test.parent", children={"test.child": False})
    assert permission.children == {"test.child": False}


def test_children_raise_when_changed_during_iteration() -> None:
    permission = Permission("test.parent", children={"test.a": True, "test.b": False})
    with pytest.raises(RuntimeError, match="changed size during iteration"):
        for name in permission.children:
            del permission.children[name]


def test_children_items_raise_when_changed_during_iteration() -> None:
    permission = Permission("test.parent", children={"test.a": True, "test.b": False})
    with pytest.raises(RuntimeError, match="changed size during iteration"):
        for name, _ in permission.children.items():
            permission.children[name + ".new"] = True
