import pytest

from endstone.level import Location


def test_unset_dimension_is_none() -> None:
    location = Location(None, 1, 2, 3)
    assert location.dimension is None
    assert not location.is_dimension_loaded


def test_assigning_none_to_the_dimension_keeps_the_components() -> None:
    location = Location(None, 1, 2, 3, 4, 5)
    location.dimension = None
    assert location.dimension is None
    assert (location.x, location.y, location.z, location.pitch, location.yaw) == (1, 2, 3, 4, 5)


def test_distance_to_a_location_without_a_dimension_raises() -> None:
    with pytest.raises(ValueError):
        Location(None, 0, 0, 0).distance(Location(None, 1, 1, 1))
