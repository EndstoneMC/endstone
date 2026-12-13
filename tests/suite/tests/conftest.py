import pytest
from endstone_test import Environment, environment


@pytest.fixture(scope="session", autouse=True)
def natural_mob_spawning_off():
    command = "gamerule domobspawning false"
    if not environment.run_command(command):
        raise RuntimeError(f"command failed: {command}")


@pytest.fixture
async def env():
    env = Environment()
    await env.kill_all_entities()
    yield env
    await env.kill_all_entities()


@pytest.fixture
def server():
    return environment.plugin.server


@pytest.fixture
async def bot(env):
    bot = await env.join_bot()
    yield bot
    await env.leave_bot(bot)
