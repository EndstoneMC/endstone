---
name: test
description: Proves an Endstone change - clang-format and ruff on the touched files, then, when the user chooses, the build, the GTest suite, the installed wheel's pytest run and the stub check, a live BDS that starts and stops with no crash, and the live `tests/suite` run on Windows and Linux with a client join. Use when asked to test, verify, check or validate a change, before a commit that touches code or build files, after a refactor that keeps behaviour, or at the live-server stages of a BDS bump.
---

# Test

Read `rules/build.md` and `rules/testing.md` first, and `rules/python.md` when the bindings or `endstone/` changed. The commands are CLAUDE.md's.

## Per-file checks

1. Run CLAUDE.md's clang-format command on the touched C++ files and its ruff commands on the touched Python files.
2. Ask the user whether to run the build, the offline checks and the live server now, or defer them. If the user defers, stop and report the change as unbuilt and untested.

## Build and offline checks

3. When `build/RelWithDebInfo` is missing or `conanfile.py` changed, run CLAUDE.md's `conan install` and configure commands from the repository root.
4. Build, then run `ctest` without `-R` (`rules/testing.md` "GTest").
5. When the bindings or `endstone/` changed, reinstall the wheel and run `pytest`.
6. Check the regenerated stubs as `rules/python.md` "Stubs" says.
7. When the `src/bedrock` layout changed, build both platforms, and report the other platform's size asserts unverified until its CI job passes (`abi` `references/layout/size-asserts.md` "Setting or re-deriving an assert", Confirm 1).
8. On a failure, fix it and restart from step 4.

## Prepare and run the suite

Run it when `src/bedrock`, the hooks or the symbol tables changed, or the change has a run-time path: a `static_assert` proves a layout, and only a live run proves that a reconstructed read path returns the right value. The suite never touches the repository's `bedrock_server/`. `<platform>` is `windows` or `linux`; Linux runs the same steps in a `python` container.

9. Keep the venv and the BDS zip under `build/suite/<platform>/`, and make the venv once: `uv venv build/suite/<platform>/venv`. Keep the path short: BDS ships paths of about 150 characters.
10. Get the zip with `uv run --script scripts/fetch_bds.py --platform <platform>`, which caches it (`ida` "Fetching a build"), or with the CLI download.
11. Delete the previous `build/suite/<platform>/server/` and unzip a fresh one. The previous run's folder stays until then, for reading after a failure.
12. Copy `tests/suite/server.properties` and `tests/suite/endstone.toml` into `server/` and set `server-port` and `server-portv6` to the same free port: any free port locally, and on the test host a port in the QA range 20132-21131 other than 20132. `rules/network.md` "Transport" says which traffic that port carries. A taken port makes the server log `Port [<port>] may be in use by another process` and exit.
13. Install the wheel, then `tests/suite` in editable mode, into the venv: `uv pip install --python build/suite/<platform>/venv -U .` and `uv pip install --python build/suite/<platform>/venv -e tests/suite`. To overlay a locally built binary, add `--no-cache --link-mode=copy` to the first: on Windows uv hard-links from its cache, so an overlay writes through into the cache.
    - On Linux, take the manylinux wheel from `build.yml`'s `wheels` job for HEAD, dispatch it with `gh workflow run build.yml --ref <branch>`, or build it as `rules/build.md` "The wheel" says.
    - To test a published release, install `endstone==<X.Y.Z>` in place of the wheel.
14. Start BDS with `PYTEST_ADDOPTS="--junitxml=<server folder>/results.xml" PYTHONSAFEPATH=1 build/suite/<platform>/venv/<Scripts|bin>/endstone -s build/suite/<platform>/server -y` from the repository root, under a wall-clock timeout of 600 seconds. Under Git Bash, give the `--junitxml` path as a drive path (`D:/...`), because a `/d/...` path is not converted inside the variable. The runner starts pytest on the first server tick, and always stops the server when pytest ends. When the timeout runs out, kill the BDS process tree you started and nothing else: another BDS may hold 19132. Keep whole-drive `find` and other heavy scans for after the run, since they starve the server thread.
    - On Linux, run it in a `python` container with the repository mounted and the port published with `-p <port>:<port>/tcp -p <port>:<port>/udp`.
    - To override the bundled allocator, preload a file whose name contains `malloc`; otherwise `endstone/cli/linux.py` appends the bundled `libmimalloc.so` to `LD_PRELOAD`.
15. Read `results.xml`. The run passes when the file exists, has at least one test, and has zero failures and zero errors; a missing file fails the run. The verdict is final, with no rerun and no override. Report each `Could not pass event`, `Could not execute task`, `Unhandled exception`, traceback and crash banner in `server/logs/`.
16. On a hang or a crash, the last test name in the log identifies the test. Take a file in `server/crash_reports/` to `abi` "Read the crash first" and its symptom table.

## Before a release: the full suite

17. Run "Prepare and run the suite" on Windows and on Linux with no test selection. The release waits until both runs pass.

## After a change: the feature's tests

18. Run "Prepare and run the suite" with `-k <feature>` added to `PYTEST_ADDOPTS` to select the tests in `tests/suite/tests/test_<feature>.py`. Run it on the platforms the change touches, and report it as proving only the selected tests.

## A person checks with a real client

19. Start the repository's own `bedrock_server`, which never has the suite installed: `PYTHONSAFEPATH=1 endstone -s bedrock_server -y`.
20. A person joins with a client of the targeted version. Take a crash on join to `abi`'s symptom table.
21. They trigger what the change touches, then stop the server with `stop`.
22. When a change needs more real clients than the user has locally, start a QA server from the developer's `ghcr.io/endstonemc/remote-dev` container on the test host on port 20132, reached as `qa.endstone.dev` through `test.endstone.dev:19132`, and stop it when done.

## Report

23. Report each command with its result, and what was verified and what stays unverified. Call a path verified only when a test or live run exercised it: a vtable one slot off or a member at the wrong offset still compiles, links and passes the suite.

## Drive a repro from the console

- A console repro starts a server: ask the user to run it now or defer it.
- Drive it from Bash by piping commands into `PYTHONSAFEPATH=1 endstone -s bedrock_server -y --no-interactive`.
- Build the scene in the project's own `bedrock_server` with a fresh `level-type=FLAT` world, `online-mode=false`, `allow-list=false` and unused ports. Apply the reporter's `server.properties` changes before testing the symptom.
- Load chunks with `tickingarea add`, build with `fill` or `setblock`, and fire projectiles with `summon` or a powered dispenser.
- Read results with `testforblock` or `testfor @e[...,x=,y=,z=,dx=,dy=,dz=]`.
- Pipe the same console script into the bare `bedrock_server` for a vanilla baseline.
- Drive a headless server from its console before forming a theory.
