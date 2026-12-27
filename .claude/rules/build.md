---
paths:
  - "**/CMakeLists.txt"
  - "conanfile.py"
  - "recipes/**"
  - "pyproject.toml"
  - ".conan2/profiles/**"
  - ".conanrc"
  - "codecov.yml"
  - ".github/dependabot.yml"
  - ".github/workflows/**"
  - ".github/actions/**"
---

# Build and CI

## Conan

- The profile pins `&:build_type=RelWithDebInfo` for Endstone while dependencies build as `Release`, so the build tree is `build/RelWithDebInfo` and `conan-relwithdebinfo` is the only preset Conan generates. Which configurations check the size asserts is in `abi` `references/layout/size-asserts.md`.
- Run Conan from the repository root, so `.conanrc` (`conan_home=./.conan2`) selects the project cache.
- Keep the profile at `compiler.cppstd=20`.
- Keep every third-party dependency a Conan package, with a custom recipe under `recipes/` where conancenter has none or the project patches it. Add or change a recipe with the `add-dependency` skill.
- Wire a new dependency with three edits: `self.requires("<name>/<version>")` in `conanfile.py`, `find_package(<name> CONFIG REQUIRED)` in the consuming `CMakeLists.txt`, and `<name>::<name>` in its `target_link_libraries`. A dependency the hooks use goes in `src/endstone/runtime/CMakeLists.txt`.

## CMake

- Plugins and `test_plugin` build at the top-level C++20 default (`set(CMAKE_CXX_STANDARD 20)`; `endstone::endstone` requires `cxx_std_20`). Set `CXX_STANDARD 23` per target on `bedrock`, `endstone_core`, `endstone_runtime`, `endstone_test`, `_python` and `_detours`.
- Keep expected-lite on its own implementation: `endstone` defines `nsel_CONFIG_SELECT_EXPECTED=nsel_EXPECTED_NONSTD`.
- Pass the build type, or pin it in a preset, rather than writing an `if(NOT CMAKE_BUILD_TYPE)` guard.
- The numeric version and `ENDSTONE_API_VERSION` (major.minor) come from `project(endstone VERSION ...)` in `include/CMakeLists.txt`, which equals the release version. `conanfile.py` passes the full version as the cache variable `ENDSTONE_VERSION_FULL`, which falls back to `PROJECT_VERSION`. The wheel version comes from the git tag through setuptools-scm (`[tool.conan-py-build.version] provider = "setuptools_scm"`), so `pyproject.toml` has no `version =` field to edit.

## Local builds

- Without the Conan build environment `CLAUDE.md` activates, the toolchain is not found and `ninja` reports `no work to do`.
- Delete a stale `build/RelWithDebInfo` and reconfigure it in place; a sibling tree such as `build-ninja/` is a finding.
- Cap builds at 16 jobs (`CMAKE_BUILD_PARALLEL_LEVEL=16`, `tools.build:jobs=16`) at below-normal priority, one build at a time.

## The wheel

- Let `conan-py-build` inject the Python interpreter for the wheel.
- `[tool.conan-py-build].extra-arguments` is forwarded to `conan export-pkg`, so it holds only settings and confs, such as `-s=&:build_type=RelWithDebInfo` and `-c=tools.build:skip_test=True`.
- Build `_python`, `_detours`, `endstone_core` and `endstone_runtime` against the stable ABI of Python 3.12 (`STABLE_ABI`, `Py_LIMITED_API`), so one wheel serves 3.12 and later. All of them stay on it together: pybind11 keeps separate type registries for stable-ABI and version-specific modules, and a mix fails with `Unregistered type`. `pybind11/embed.h` is unavailable there.
- On Linux the runtime links `libpython` so the linker reports undefined symbols, `scripts/repair_wheel.py` drops that dependency from the published wheel, and the CLI preloads the running interpreter's `libpython`.
- Copy every built wheel into `wheelhouse/`, and bump `SETUPTOOLS_SCM_PRETEND_VERSION` between diagnostic builds, since pip skips a version already installed.
- To build a wheel of a project other than Endstone, run `uv build --no-config` from a directory outside this checkout, so Endstone's `[tool.uv]` `config-settings` (`build-dir = "./build"`) stay out of it.
- Linux wheels build in `ghcr.io/endstonemc/manylinux_2_31_x86_64_clang20`, set as `manylinux-x86_64-image` in `[tool.cibuildwheel.linux]`; its glibc 2.31 floor tags them `manylinux_2_31`.
- Run `cibuildwheel` from a copy of the source: mount the repository's `.conan2` at `/project/.conan2` through `CIBW_CONTAINER_ENGINE`'s `create_args`, and drop `.conanrc` from the copy.
- cibuildwheel tests each wheel with `pytest {package}/tests --ignore={package}/tests/suite` and repairs it with `uv run --script scripts/repair_wheel.py -o endstone -p endstone -w {dest_dir} {wheel}`.

## CI workflows

- `ci.yml` runs on pull requests (opened, synchronize, reopened, ready_for_review), on pushes to `main`, `develop` and `v*`, and on dispatch, filtered to code paths, never on tags. It builds RelWithDebInfo on `ubuntu-22.04` and `windows-2022`, checks the stubs (`rules/python.md`) and runs `ctest --preset conan-relwithdebinfo`. Its `coverage` job builds Endstone as Debug with Release dependencies on `ubuntu-22.04` and uploads to Codecov.
- `build.yml` builds one `cp312-abi3` wheel on `ubuntu-latest` as `manylinux_x86_64` and one on `windows-2022` as `win_amd64`; then `test`, which runs the pytest suite on that wheel under Python 3.12 to 3.15; `bundle` and `docker`, which both need `wheels`; and on a tag in `EndstoneMC/endstone`, `release`, which needs `wheels`, `test` and `bundle`, publishes to PyPI and creates the GitHub release from the version's CHANGELOG section (`rules/changelog.md`).
- `build.yml` runs on pushes to `main`, `develop` and `v*`, on `v*` tags and on dispatch. Outside tags and dispatch, `wheels` runs only when the `changes` job's `code` filter matches: `src/**`, `include/**`, `endstone/**`, `tests/**`, `recipes/**`, `scripts/**`, `CMakeLists.txt`, `conanfile.py`, `pyproject.toml`, `.conan2/**`, `.conanrc`, `.github/bundle/**`, `.github/docker/**`, `docker/**`, `.github/workflows/build.yml`, `.github/actions/**`.
- `docker.yml` builds the nightly image, `docs.yml` publishes the documentation on pushes to `develop` and on `v*` tags that touch its paths, and `stale.yml` marks issues and pull requests stale after 60 days and closes them 15 days later.
- CI builds with the committed symbol tables and runs `ctest`, so a missing key that code reads through `src/bedrock/symbols/<platform>.h` fails CI at compile time, while a detour whose key is missing and a wrong address pass CI and show only on a live server.
- Keep both Codecov statuses, project and patch, informational (`codecov.yml`). Dependabot (`.github/dependabot.yml`) bumps pip dependencies and actions weekly against `develop`.
- Tag releases from the local checkout: a tag created inside a workflow with `GITHUB_TOKEN` triggers no workflows.

## Conan cache in CI

- The cache key is `${{ runner.os }}-conan-<build-type>-<hash of conanfile.py and .conan2/profiles/*>` (`.github/actions/conan-cache/restore` and `save`). Only `build.yml`'s `wheels` job saves it, Release binaries per OS (the Linux ones built inside `manylinux_2_31`), on a push or dispatch that is not a tag, after a cache miss; every other job restores only.
- When a wheel build fails on a glibc symbol version that a host-built dependency pulled in, delete the affected cache entries: list them with `gh cache list --json id,key` and remove each with `gh cache delete <id>`.
