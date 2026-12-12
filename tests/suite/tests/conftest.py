import pytest
from endstone_test import Environment


@pytest.fixture
def env():
    return Environment()
