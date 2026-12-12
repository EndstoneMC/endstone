import pytest
from endstone_test import Environment


@pytest.fixture
def env():
    return Environment()


@pytest.fixture
async def bot(env):
    bot = await env.join_bot()
    yield bot
    await env.leave_bot(bot)
