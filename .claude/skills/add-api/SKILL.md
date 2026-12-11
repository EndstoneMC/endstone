---
name: add-api
description: Designs and adds a public API, event, enum, registry type or method to Endstone - shapes it against Paper's API and what BDS supports, gets the proposal approved, then builds it through the public header, src/bedrock, core, runtime hook and Python binding and proves it. Use when asked to "add a new event", "expose X on Player", "add an enum to Y", "implement <feature> in the API", "design an API for Z" or "how should X look".
---

# Add API

Read `rules/api.md`, `rules/core.md`, `rules/python.md` and `rules/api-docs.md` first; `rules/bedrock.md` and `rules/hooks.md` load when those layers are touched.

## Design the shape

1. If the branch is a released `vX.Y` line, stop and ask the user: new API lands on `develop` (`rules/git.md` "Release lines").
2. Collect the request and who hits it, and find related reports with `gh issue list --search "<terms>" --state all`.
3. Read Endstone's current surface for the area in `include/endstone/` and `endstone/**/*.pyi`.
4. Read Paper's API and server source for the feature (`paper-api/src/main/java/...`), and list the classes, methods and events to mirror.
5. Find what BDS exposes at the supported version: the gameplay events, packets and fields the feature needs. Invoke `ida` to decompile when a database exists, `capstone` when only the binaries do, and `abi` for a layout, vtable, enum, packet or event-variant question. Mark every BDS claim in the proposal unverified until binary evidence backs it.
6. Mark each change breaking or compatible for the release line it targets.
7. Write the proposal:
   - the problem and who has it;
   - the C++ declarations with one-line docs, and the Python names;
   - each event's trigger and cancel contract against Paper's;
   - any config, command or console change;
   - what is out of scope, and the CHANGELOG line;
   - every deviation from Paper with its BDS reason, and every open question.
8. Show the proposal to the user and revise it until approved. Build only the approved shape, and take design questions that come up while building back to the user.

## Build it through every layer

Work from the source of truth to the exposure, adding only the layers the feature needs: a pure data type and a read-only accessor stop before the hook, and a new `src/bedrock` accessor stops before the public API.

9. Add the public header under `include/endstone/<package>/` with its Doxygen, and its include in `include/endstone/endstone.hpp`.
10. Add the `src/bedrock` layer: an accessor over a member, a function declaration, or a reimplementation of a non-virtual BDS function. Invoke `abi` before declaring a virtual, a member or a by-value parameter, and `signatures` for each new symbol entry.
11. Add the core wrapper in `src/endstone/core/`. A registry type also gets its `EndstoneRegistry` specialisation in `registry.cpp` and its `registries_["X"]` line in `EndstoneServer::initRegistries` (`server.cpp`).
12. Add a runtime hook in `src/endstone/runtime/bedrock_hooks/` only when behaviour or an event needs one, with its symbol entry through `signatures`.
13. Add the Python binding and its docstrings in `src/endstone/python/`.
14. Add tests to the test plugin under `tests/plugin/src/endstone_test/tests/`: a test per new method in `on_enable/` or `on_player_join/`, and each event path through its listener (`rules/testing.md` says where each test goes).

## Prove and land it

15. Invoke `test`: it runs clang-format and ruff, then asks the user to run the build, the unit tests, the stub check (`rules/python.md` "Stubs") and the live server on Windows and Linux now or defer them.
16. Run `git diff v<last release>..HEAD -- include/endstone`, and add tests for any new API the diff shows untested.
17. Read every diff of the change yourself before it counts as done.
18. Add the CHANGELOG line under `### Added` (`rules/changelog.md`). Commit only when the user asked.
19. Report the `test` result on Windows and Linux, the open failures and the commit range, or that the user deferred `test` and what therefore stays unproven.
