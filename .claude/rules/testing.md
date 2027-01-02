---
paths:
  - "tests/**"
---

# Testing

## Where a test goes

- Put offline value types and pure logic in the pytest or GTest suite, and anything that needs BDS in `tests/suite`. `testpaths = ["tests"]` and `addopts = ["--ignore=tests/suite"]` in `pyproject.toml` make a bare `pytest` collect `tests/` and skip `tests/suite`.
- Give every new method a pytest in `tests/`, or a test in `tests/suite` when it needs a live server. Update the tests in the same commit as an API change they read, such as an event becoming cancellable.
- Test a class through its real entry points.
- Give every new registry type a live test in `tests/suite` that enumerates its constants.
- Give every lifetime fix a regression test in `tests/suite` that replays the exact crash sequence, plus a GTest where the code is core-only. Give each failure a `test` run finds a Paper-parity test, and land every fix's regression test in the same commit as the fix.
- In a test of a handle kept past the destruction of the object behind it, assert `RuntimeError` in `tests/suite`, or `std::runtime_error` in a GTest.
- Fix a wrong test so it asserts what the API promises.
- A test that promises output byte-equal to release X captures its expected values from a build of X.

## GTest

- Add each new GTest `.cpp` to the `add_executable(endstone_test ...)` list in `tests/CMakeLists.txt`. Name suites `<Thing>Test` and cases as a behaviour, as in `SchedulerTest.RunTaskLater`.
- `CppPluginLoaderTest.*` cases share the `plugins/.local` shadow-copy directory, so they stay serialized through `RESOURCE_LOCK cpp_plugin_loader_local`; every other GTest runs in parallel.
- Own each `Object` under test with `std::make_shared`; a handle to one nothing shares throws `std::bad_weak_ptr`.
- `endstone_test` links `endstone::core`, asio and GTest but not the runtime, so a test can use only the inline or header-only parts of `src/bedrock`.
- Check interpreter behaviour on a live server; `endstone_test` links no Python interpreter.
- Give every new `Server` pure virtual an override in `MockServer` in `tests/mocks.h`, or the GTest binary does not build.
- Before trusting "all passed", find the new test's name in the `ctest` output: a missing name means the link failed and left a stale binary.

## pytest

- Run pytest from the repository venv (`.venv/bin/pytest`, `.venv/Scripts/pytest.exe` on Windows), which has the installed wheel `CLAUDE.md` describes. `python -m pytest` puts the source tree's `endstone/` first and fails on `endstone._python`.
- Write tests as plain functions that take fixtures, and use `pytest.mark.parametrize` for tables.
- Test a callback that depends on `PyGILState` by calling `PyGILState_GetThisThreadState` and using a `threading.local` from inside the callback.

## The live suite

- Take every name in the test API, and every fixture, marker, file, setting and run step in `tests/suite`, from a reference read in its source code or official docs: Bedrock's GameTest framework (`@minecraft/server-gametest`), Golem (PocketMine), Fabric's gametest module, pytest, pytest-qt, Gymnasium, DeepMind's dm_env, Sponge's gametests, mineflayer and PrismarineJS bedrock-protocol. Give internal helpers plain descriptive names. When no reference covers something, ask the user.
- Give a test the bot through the `bot` fixture, a `Bot` that joins before the test and disconnects after it. Name the bot's actions after the methods of Bedrock GameTest's `SimulatedPlayer` in snake_case, such as `break_block` and `disconnect`.
- Give a test its area through the `env` fixture, an `Environment`. Name its methods after Bedrock GameTest's `Test` in snake_case, such as `idle`, `until`, `set_block_type` and `assert_block_present`.
- Make every bot behaviour match the real client. Before adding or changing one, read the client's own code for it in IDA with bedrock-headers as context (invoke `ida`), and cite it on the Linear issue by build, address or RVA, and mangled name, as `CLAUDE.md` "Gotchas" allows. Where the bot and the client differ, change the bot.
- Check the result outside Endstone, with a vanilla command or the bot; reading a setter back proves nothing.
- Write tests in game terms: protocol versions appear only in the bot.
- Write each vanilla check once, as an `Environment` method in `tests/suite/src/endstone_test/environment.py`.
- Count waits in ticks, never in seconds. Give a slow test a higher tick limit with `@pytest.mark.max_ticks(n)` rather than a longer wait.
- Listen for an event with `with listen(EventType, listener):` and cancel or change it inside the listener.
- Clean up everything the test places or spawns, and write the test so it passes when run alone or in any order.
- Leave a test that fails on an Endstone bug failing until the bug is fixed, with no edit, no widened timeout, no waiver and no reruns until green: a weakened test hides the bug from every later run. For a failure that passed on the previous release, ask the user whether to bisect it against the last tag now or defer it, then fix it.
