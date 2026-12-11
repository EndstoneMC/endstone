# CLAUDE.md

Endstone is a plugin API for Minecraft Bedrock Dedicated Server (BDS). It hooks the BDS binary and exposes a Paper-style API to C++ and Python plugins.

## Commands

- Windows: clang-cl and lld-link (LLVM 18+, the "C++ Clang tools for Windows" Visual Studio component) plus the MSVC toolchain for the Windows SDK and STL headers, run from a Visual Studio developer prompt (`VsDevCmd.bat -arch=amd64`).
- Linux: Clang 18+ with libc++.
- Both: CMake 3.29+ and Conan 2.0+ on PATH. Install CMake yourself: the shipped profile pulls only Ninja from Conan (`[tool_requires] ninja/[*]`).

```shell
conan install . --build=missing                            # after a clone or a conanfile.py change
source build/RelWithDebInfo/generators/conanbuild.sh       # Windows: conanbuild.ps1 or conanbuild.bat
cmake --preset conan-relwithdebinfo
cmake --build --preset conan-relwithdebinfo
ctest --test-dir build/RelWithDebInfo --output-on-failure -R <test>
uv pip install -U .                                        # build and install the wheel
pytest tests/<file>.py::<test>
uvx --from clang-format==20.1.8 clang-format --dry-run --Werror <files>
uvx ruff check <files> && uvx ruff format --check <files>
```

- Run clang-format and ruff on the touched files before every commit. Before a commit that touches code or build files, ask the user whether to run the `test` skill now or defer it.
- The `test` skill drives the live-server check through the test plugin; `tests/plugin/README.md` lists its suites and `/test` subcommands.
- In a worktree, run a Python script with `uv run --no-project` or `uv run --script`; a bare `uv run` builds the whole project.

## Gotchas

- Never run `conan profile detect` with this checkout's `.conan2` as the Conan home: it overwrites the shipped `.conan2/profiles/default`, a Jinja-templated profile that detects the host compiler and pins clang-cl on Windows, clang with libc++ on Linux and the Ninja generator.
- Let `conan install` write to its default output folder, `build/RelWithDebInfo`, which the preset expects; `-of build/conan_out` crosses it with the wheel's tree.
- The wheel builds in its own tree, `build/conan_out/build/RelWithDebInfo`, configured against the ephemeral uv venv of the PEP 517 build, to which `conan-py-build` pins `Python_EXECUTABLE`. Run `cmake --preset` only over `build/RelWithDebInfo`: a later configure of the wheel's tree fails in pybind11's `find_package(Python)`.
- When `CMakeUserPresets.json` points into `build/conan_out`, the two trees are crossed: delete it and rerun `conan install .`.
- Only `build/RelWithDebInfo`, the tree you drive by hand, builds the GTest suite; the wheel configures with `BUILD_TESTING=OFF`.
- `pytest` imports the installed wheel: reinstall after changing the bindings or `endstone/`, or the tests import a stale `endstone`.
- With pip, install as `pip install -U . -C build-dir=./build`; without a build dir the backend rebuilds the C++ tree from scratch. uv reads the build dir from `[tool.uv] config-settings` in `pyproject.toml`, so pass `-C build-dir` to pip only: given twice, it reaches `conan-py-build` as a list and fails with `TypeError: argument should be a str or an os.PathLike object ... not 'list'`.
- `build/package`, the wheel staging tree, is never pruned: a module deleted from `endstone/` stays packaged, and an old `*.dist-info` makes pip reject the build with a version mismatch. After deleting or renaming anything under `endstone/`, run `rm -rf build/package` before reinstalling.
- Change generated files only through their sources: the `.pyi` stubs and `lazy_loader` lists under `endstone/`, and `src/bedrock/symbols/*.h`. `rules/symbols.md` holds the one hand-edit exception.
- bedrock-headers content, PDB type records, DWARF dumps, generated dumps, decompiler output and header diffs are under NDA, and not every collaborator may see them. Never copy header bodies, declarations, class definitions, member lists, layouts, type records, dumps, symbol listings, decompiled code or diffs into the repository, a commit, a PR, an issue, a proposal, a doc, a log, a skill or a rule.
- Cite BDS in commits, PRs and issues by address, RVA and mangled name; names, sizes and general ABI technique may appear there too. A report to the user in the session may quote one decompiled line. `ida` "Evidence and citing a find" gives the citation format.

## Code map

- `include/endstone/`: the header-only public C++ API; plugins link `endstone::endstone`.
- `src/endstone/core/`: the API implemented over BDS types, in subsystem folders such as `command/`, `inventory/` and `level/`, and top-level files such as `server.cpp` and `player.cpp`.
- `src/bedrock/`: BDS types reconstructed to its ABI, in Endstone's own naming; `symbols/` holds the generated symbol tables.
- `src/endstone/runtime/bedrock_hooks/`: detours into BDS through funchook.
- `src/endstone/python/`: the pybind11 bindings. `endstone/`: the Python package with the CLI, plugin loader and metrics.
- `tests/`: the GTest suite (`tests/*.cpp`, target `endstone_test`) and the pytest suite (`tests/*.py`); `tests/plugin/`: the test plugin.
- `scripts/`: the symbol configs `configs/{windows,linux}.toml`, `dump_symbols.py`, `fetch_bds.py`, `stubgen.py` and `repair_wheel.py`. `recipes/`: custom Conan recipes. `Dockerfile`, `.github/docker/Dockerfile`, `docker/` and `docker-compose.yml`: the images.
- C++ plugins are `endstone_*` shared libraries built with `endstone_add_plugin()` (`include/CMakeLists.txt`); Python plugins subclass `endstone.plugin.Plugin` and load through `endstone.plugin.plugin_loader`.

## Terms

- BDS: Bedrock Dedicated Server, Mojang's server: `bedrock_server.exe` on Windows, `bedrock_server` on Linux.
- Build: one BDS release as Mojang ships it, stable or preview, named by its four-part number; `ida` "Where things live" gives its folders. One platform's file is the Windows binary or the Linux binary.
- Version: the three-part `version` in `scripts/configs/<platform>.toml`, which names the release a branch targets.
- Day 0: the day Mojang ships a stable build's binaries.
- Update line: the versions that share `1.<NN>.<N>x`, with one protocol-docs branch `r<NN>_u<N>` and one bedrock-headers branch `android/r<NN>_u<N>`.
- Hotfix: a later version in the update line Endstone already supports.
- New line: the first version of the next update line.
- Binaries, symbols, headers: what arrives for a build, in this order. The binaries come on day 0; the symbols and headers come for a new line only, and a hotfix gets none. The symbols are the official symbol files in EndstoneMC/bedrock-symbols: the Windows PDB, the Linux `.debug` and the Android `libminecraftpe.so`. The headers are the bedrock-headers branch generated from the Android `.so`, under NDA.
- Named database: an IDA database built with the symbols loaded, so functions carry their names.
- Symbol config: `scripts/configs/<platform>.toml`, one symbol entry, a `[[signatures]]` table, per BDS symbol Endstone uses, with the signature or recipe that locates it. Symbol table: `src/bedrock/symbols/<platform>.h`, the names and decimal offsets `scripts/dump_symbols.py` resolves from the config.
- Signature: the byte pattern in a symbol entry that finds a function or data global in a build without names.
- Declaration: a class, function or member in `src/bedrock` written to match BDS's ABI.
- Paper parity: Endstone's API matches Paper's names, behaviour and events for the same feature unless Bedrock evidence says otherwise.
- Test plugin: `tests/plugin`, the `endstone-test` plugin that runs pytest inside a live server.
- The user: the person driving the session.

## Where things live

- Rules live in `.claude/rules/`; `rules/claude-config.md` says when each loads and how to add to this config.
- Task skills hold the order of work: `upgrade-bds`, `test`, `release` (user-only), `spark`, `add-api`, `fix-issue`, `review-pr`, `add-dependency`.
- Knowledge skills hold technique for BDS work: `capstone`, `ida`, `signatures`, `abi`.
