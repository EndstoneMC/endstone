import pytest
from endstone_test import Environment, environment


@pytest.fixture
def env():
    return Environment()


@pytest.fixture
def server():
    return environment.plugin.server


@pytest.fixture
async def bot(env):
    bot = await env.join_bot()
    yield bot
    await env.leave_bot(bot)
