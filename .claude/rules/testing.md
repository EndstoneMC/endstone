---
paths:
  - "tests/**"
---

# Testing

## Where a test goes

- Put offline value types and pure logic in the pytest or GTest suite, and anything that needs BDS in the test plugin. `testpaths = ["tests"]` and `addopts = ["--ignore=tests/plugin"]` in `pyproject.toml` make a bare `pytest` collect `tests/` and skip `tests/plugin`.
- Give every new method a pytest in `tests/`, or a test in the test plugin when it needs a live server. Update the tests in the same commit as an API change they read, such as an event becoming cancellable.
- Test a class through its real entry points.
- Add every new registry type to the `registry` parameter list in `tests/plugin/src/endstone_test/tests/on_enable/test_registry.py`, so its constants enumerate the registry.
- Give every lifetime fix a regression test that replays the exact crash sequence in the test plugin, plus a GTest where the code is core-only. Give each failure a `test` run finds a Paper-parity test, and land every fix's regression test in the same commit as the fix.
- Fix a wrong test so it asserts what the API promises.
- A test that promises output byte-equal to release X captures its expected values from a build of X.

## GTest

- Add each new GTest `.cpp` to the `add_executable(endstone_test ...)` list in `tests/CMakeLists.txt`. Name suites `<Thing>Test` and cases as a behaviour, as in `SchedulerTest.RunTaskLater`.
- `CppPluginLoaderTest.*` cases share the `plugins/.local` shadow-copy directory, so they stay serialized through `RESOURCE_LOCK cpp_plugin_loader_local`; every other GTest runs in parallel.
- `endstone_test` links `endstone::core`, asio and GTest but not the runtime, so a test can use only the inline or header-only parts of `src/bedrock`.
- Check interpreter behaviour on a live server; `endstone_test` links no Python interpreter.
- Give every new `Server` pure virtual an override in `MockServer` in `tests/mocks.h`, or the GTest binary does not build.
- Before trusting "all passed", find the new test's name in the `ctest` output: a missing name means the link failed and left a stale binary.

## pytest

- Run pytest from the repository venv (`.venv/bin/pytest`, `.venv/Scripts/pytest.exe` on Windows), which has the installed wheel `CLAUDE.md` describes. `python -m pytest` puts the source tree's `endstone/` first and fails on `endstone._python`.
- Write tests as plain functions that take fixtures, and use `pytest.mark.parametrize` for tables.
- Test a callback that depends on `PyGILState` by calling `PyGILState_GetThisThreadState` and using a `threading.local` from inside the callback.

## The test plugin

- `tests/on_enable` runs when the test plugin enables; `tests/on_player_join` runs each time a player joins. `FixtureInjection` in `test_helper.py` injects `server` and `plugin` into every test and `player` into `on_player_join` tests.
- Put a test that needs a connected player or a ticking chunk under `tests/plugin/src/endstone_test/tests/on_player_join/`. Remove what a test spawns or places.
- Assert on the game state the event changes.
- The listeners in `tests/plugin/src/endstone_test/listeners/` register an `@event_handler` per event and log the first time each fires; the boss bar counts tracked events against those fired. Give a new event a handler in the matching listener.
- Keep probes that need human eyes, such as forms, toasts and particles, behind `/test` subcommands in `command_executor.py`, and list them in `tests/plugin/README.md`.
- Leave a test that fails on an Endstone bug failing until the bug is fixed, with no edit, no widened timeout, no waiver and no reruns until green: a weakened test hides the bug from every later run. For a failure that passed on the previous release, ask the user whether to bisect it against the last tag now or defer it, then fix it.
