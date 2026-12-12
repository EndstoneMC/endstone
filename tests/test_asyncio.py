import asyncio

import pytest

import endstone.asyncio

HANG_GUARD_SECONDS = 30


def test_submitted_coroutines_run_concurrently():
    count = 3

    async def run_all():
        started = 0
        all_started = asyncio.Event()

        async def worker(n: int):
            nonlocal started
            started += 1
            if started == count:
                all_started.set()
            await all_started.wait()
            return n

        return await asyncio.gather(*[worker(n) for n in range(count)])

    future = endstone.asyncio.submit(run_all())

    assert future.result(timeout=HANG_GUARD_SECONDS) == list(range(count))


def not_a_coroutine():
    yield 1


@pytest.mark.parametrize("value", [123, "text", None, not_a_coroutine()])
def test_submit_rejects_non_coroutines(value):
    with pytest.raises(TypeError):
        endstone.asyncio.submit(value)


def test_coroutine_exception_reaches_the_future():
    async def raise_error():
        await asyncio.sleep(0)
        raise ValueError("boom")

    future = endstone.asyncio.submit(raise_error())

    with pytest.raises(ValueError, match="boom"):
        future.result(timeout=HANG_GUARD_SECONDS)


def test_many_submitted_tasks_all_return_their_results():
    count = 100

    async def square(i: int):
        await asyncio.sleep(0)
        return i * i

    futures = [endstone.asyncio.submit(square(i)) for i in range(count)]
    results = [future.result(timeout=HANG_GUARD_SECONDS) for future in futures]

    assert results == [i * i for i in range(count)]
