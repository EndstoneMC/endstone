import pytest

from endstone.boss import BarColor, BarStyle


@pytest.mark.parametrize("progress", [-1.0, -0.01, 1.01, 2.0])
def test_progress_outside_zero_to_one_is_rejected(server, progress):
    boss_bar = server.create_boss_bar("title", BarColor.GREEN, BarStyle.SOLID)
    with pytest.raises(ValueError):
        boss_bar.progress = progress
