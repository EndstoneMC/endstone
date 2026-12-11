---
name: test
description: Proves an Endstone change - clang-format and ruff on the touched files, then, when the user chooses, the build, the GTest suite, the installed wheel's pytest run and the stub check, a live BDS that starts and stops with no crash, and a client join on Windows and Linux with the test plugin. Use when asked to test, verify, check or validate a change, before a commit that touches code or build files, after a refactor that keeps behaviour, or at the live-server stages of a BDS bump.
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

## Live server: starts and stops with no crash

Run this section when `src/bedrock`, the hooks or the symbol tables changed, or the change has a run-time path. A `static_assert` proves a layout; only a live run proves that a reconstructed read path returns the right value.

9. Install the wheel and the test plugin into the repository venv: `uv pip install -U .`, then `uv pip install -e tests/plugin`. Endstone loads every plugin installed in that venv through its entry point. To overlay a locally built binary onto the venv instead, unlink the venv's file first, or install with `uv pip install --no-cache --link-mode=copy`: on Windows uv hard-links from its cache, so an overlay writes through into the cache.
10. Back up `bedrock_server/{worlds,plugins,logs,crash_reports,endstone.toml}` into a scratch directory outside any repository.
11. When bedrock-server-data lacks the build's metadata, as on day 0, install BDS by hand, since the CLI downloads only from there. Run `uv run --script scripts/fetch_bds.py --platform <windows|linux>`, which falls back to Mojang's links API and caches the zip (`ida` "Fetching a build"). Unzip that zip into the server folder, replacing the binary, `behavior_packs/`, `definitions/` and `resource_packs/`, and write the wheel's `__minecraft_version__` from `endstone/__init__.pyi` into its `version.txt`, so the CLI skips the download.
12. Set `server-port` in `bedrock_server/server.properties` to a free port: any free port on a local machine, and on the test host a port in the QA range 20132-21131 other than 20132. NetherNet is the only transport: with `server-udp-ports` unset, that one port carries HTTP signaling over TCP and every player's media over UDP. Another BDS may hold 19132; stop only a server you started. When the port is taken, the server logs `Port [<port>] may be in use by another process` and exits.
13. Start one server at a time from the repository root: `PYTHONSAFEPATH=1 endstone -s bedrock_server -y`. When `version.txt` is missing or older than the wheel's `__minecraft_version__`, the CLI downloads that build from bedrock-server-data, checks its SHA-256 and writes `version.txt`; when `version.txt` is newer, it raises. A Windows firewall prompt means BDS ran from a new path. Keep whole-drive `find` and other heavy scans for after the server stops: they starve the `MC_SERVER` thread and the client, and cause timeouts.
14. Read the server log: the `tests/on_enable` pytest summary passes. Search the log for `Could not pass event`, `Could not execute task`, `Unhandled exception`, a traceback and a crash banner; each one is a failure. If the test plugin fails to import, check the edited test files for stray NUL bytes. When a background job overwrites the log, check its mtime before trusting a grep: an old run's log passes early.
15. Stop the server with `stop`. If it crashes, follow `abi` "Read the crash first" and its symptom table.

## Join and test

16. Start the server again as in step 13.
17. Ask the user to join with a client of the targeted version: only a person with a client can join or run `/test`. `tests/on_player_join` runs on each join. A boot alone exercises little of the ABI; take a crash on join to `abi`'s symptom table.
18. Have the user trigger the events and run the `/test` probes the change touches (`rules/testing.md` "The test plugin").
19. Stop the server as in step 15.
20. For Linux, repeat steps 10 to 19 in a `python` container with the repository and a server folder mounted, and `server-port` published over both TCP and UDP (`docker run -p <port>:<port>/tcp -p <port>:<port>/udp`). Make the folder from the Linux zip as step 11 says, and set `-s` to it.
    - Install the test plugin and the manylinux wheel there. Take the wheel from `build.yml`'s `wheels` job for HEAD: it runs on a tag, a dispatch, and a push to `main`, `develop` or `v*` that changes code paths, so otherwise dispatch it with `gh workflow run build.yml --ref <branch>`, or build it as `rules/build.md` "The wheel" says.
    - To test a published Endstone release, `pip install endstone==<X.Y.Z>` in the container gives a clean venv with no other plugins.
    - To override the bundled allocator, preload a file whose name contains `malloc` (`libmimalloc-<variant>.so`); otherwise `endstone/cli/linux.py` appends the bundled `libmimalloc.so` to `LD_PRELOAD`.
21. Restore the backup into `bedrock_server`, and delete anything the run created outside the scratch directory.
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
