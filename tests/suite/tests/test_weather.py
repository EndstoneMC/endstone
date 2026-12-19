import contextlib

from endstone_test import listen, run_command

from endstone.event import ThunderChangeEvent, WeatherChangeEvent

DURATION = 1000


@contextlib.asynccontextmanager
async def _clear_weather(env):
    assert run_command(f"weather clear {DURATION}")
    await env.until(lambda: env.assert_weather("clear"))
    try:
        yield
    finally:
        run_command(f"weather clear {DURATION}")


def _set_weather(weather):
    assert run_command(f"weather {weather} {DURATION}")


async def test_rain_fires_the_weather_change_event(env, server):
    changes = []

    async with _clear_weather(env):
        with listen(WeatherChangeEvent, lambda event: changes.append(event.to_weather_state)):
            _set_weather("rain")
            await env.until(lambda: env.assert_weather("rain"))
    assert changes == [True]


async def test_clear_fires_the_weather_change_event(env, server):
    changes = []

    async with _clear_weather(env):
        _set_weather("rain")
        await env.until(lambda: env.assert_weather("rain"))
        with listen(WeatherChangeEvent, lambda event: changes.append(event.to_weather_state)):
            _set_weather("clear")
            await env.until(lambda: env.assert_weather("clear"))
    assert changes == [False]


async def test_cancelled_weather_change_keeps_the_weather_clear(env, server):
    cancelled = []

    def cancel(event):
        event.cancel()
        cancelled.append(event)

    async with _clear_weather(env):
        with listen(WeatherChangeEvent, cancel):
            _set_weather("rain")
            await env.until(lambda: cancelled)
            await env.idle(20)
        env.assert_weather("clear")


async def test_thunder_fires_the_weather_change_event_then_the_thunder_change_event(env, server):
    fired = []

    async with _clear_weather(env):
        with (
            listen(WeatherChangeEvent, lambda event: fired.append(("weather", event.to_weather_state))),
            listen(ThunderChangeEvent, lambda event: fired.append(("thunder", event.to_thunder_state))),
        ):
            _set_weather("thunder")
            await env.until(lambda: env.assert_weather("thunder"))
    assert fired == [("weather", True), ("thunder", True)]


async def test_cancelled_thunder_change_keeps_the_weather_out_of_thunder(env, server):
    cancelled = []

    def cancel(event):
        event.cancel()
        cancelled.append(event)

    async with _clear_weather(env):
        with listen(ThunderChangeEvent, cancel):
            _set_weather("thunder")
            await env.until(lambda: cancelled)
            await env.until(lambda: env.assert_weather("rain"))
            await env.idle(20)
        env.assert_weather("rain")
