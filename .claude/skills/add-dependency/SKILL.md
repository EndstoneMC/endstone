---
name: add-dependency
description: Adds a Conan recipe for a third-party C or C++ CMake library under recipes/, validates it on Windows and Linux, uploads it recipe-only to the endstone Cloudsmith remote and wires it into the build. Use when a dependency is missing from conancenter or needs project patches, or when asked to "add a recipe for X", "package X for conan", "add a dependency" or "replace the X FetchContent".
---

# Add dependency

Read `rules/build.md` first. Model a new recipe on `recipes/funchook/all/`.

## Steps

1. Collect the name, version, source tarball URL and upload scope, recipe-only by default. If the library builds with something other than CMake, stop and tell the user.
2. Scaffold the layout, hash the sources, and write `conanfile.py`, the patches and `test_package` as the sections below say.
3. Ask the user to run the validation builds of this step and step 4 now or defer them; the upload waits until both pass. Validate on Windows from a Visual Studio developer prompt with `conan create recipes/<name>/all --version=<v> -pr default --build=missing`, repeated with `-o '<name>/*:<opt>=<value>'` for each non-default option, until `Testing the package: Executing test` prints the expected output.
4. Validate on Linux in `ubuntu:20.04` (glibc 2.31, the floor of Endstone's `manylinux_2_31` wheels), with the repository mounted at `/work` and a throwaway Conan home, `HOME=/work/.linux-home`. Run from a working directory outside `/work`, so Conan ignores the repository's `.conanrc` and `conan profile detect` writes only to the throwaway home:

   ```shell
   apt-get update && apt-get install -y build-essential ninja-build python3 python3-pip ca-certificates
   pip3 install "cmake>=3.29" "conan>=2.0"
   conan profile detect --force
   conan create /work/recipes/<name>/all --version=<v> --build=missing | grep -E "<test-success-marker>|ERROR|Built target"
   ```

   For funchook the marker is `hooked add`. Delete `.linux-home` afterwards.
5. Commit only when the user asked, as `build: add <name> conan recipe` (`rules/git.md`). Stage `recipes/<name>/` and the consuming changes only: `.conan2/remotes.json` if a remote was added, `conanfile.py`, the `CMakeLists.txt` changes, any deleted `third_party/` files, and README badge or CONTRIBUTING edits. `recipes/.gitignore` already excludes `**/test_package/build/` and `**/test_package/CMakeUserPresets.json`; leave pre-existing untracked files alone.
6. Write the commit body as one short paragraph on what the recipe wraps and which platforms passed, then the quirks: bundled dependencies, patches, a non-default `cpp_info`.
7. Export from the committed tree with LF line endings: `git -c core.autocrlf=false archive HEAD recipes/<name>/all | tar -x -C <scratch>`, then `conan export <scratch>/recipes/<name>/all --version=<v>`. The export reads `HEAD`, so when the recipe is still uncommitted, ask the user to approve the commit first.
8. Stop and confirm the upload scope with the user, and have the user run `conan remote login endstone <username>` in their own shell. Upload auth is HTTP Basic with a personal Cloudsmith API key; entitlement tokens are read-only. Never ask for the key in chat, where it would stay in the transcript.
9. Upload recipe-only to the `endstone` remote named in the tracked `.conan2/remotes.json`: `conan upload "<name>/<v>" --only-recipe -r=endstone -c`. Consumers and CI build the binaries from source.
10. Check with `conan list "<name>/*" -r=endstone`. Cloudsmith indexes about 30 seconds after the upload, so when the list is empty, retry once after 30 seconds. For an end-to-end check, ask the user to run it now or defer it, then run `conan remove "<name>/*" -c` and `conan install --requires=<name>/<v> -r=endstone --build=missing`.
11. Wire the consumer as `rules/build.md` says, delete the replaced `FetchContent` block, and ask the user to run `conan install . --build=missing` now or defer it.
12. Invoke `test`: it runs the per-file checks and asks the user to run the build and tests now or defer them.
13. Report the recipe path, the platforms and options validated, the upload result, and whether `test` ran or was deferred.

## Layout and metadata

- Lay a recipe out as `recipes/<name>/config.yml` plus `recipes/<name>/all/{conandata.yml,conanfile.py,patches/,test_package/}`. The layout mirrors conan-center-index, so a recipe can be upstreamed with little change.
- `config.yml` maps each version to its folder: `versions: "<v>": folder: all`.
- `patches/` exists only when upstream needs patching.
- `test_package` holds `CMakeLists.txt`, `conanfile.py` and `test_package.<c|cpp>`.
- Name recipes in lowercase kebab-case.
- Set `license` to the SPDX identifier of upstream's LICENSE, `url` to `https://github.com/EndstoneMC/endstone`, `homepage` to upstream, plus `description`, `topics` and `package_type = "library"`. Set `exports_sources = "patches/*"` when patching.

## Sources

- Pin sources by URL and sha256 in `conandata.yml`, preferring the GitHub release archive `https://github.com/<owner>/<repo>/archive/refs/tags/v<version>.tar.gz`. Hash with `curl -sL -o <scratch>/src.tar.gz "<URL>"`, then `sha256sum <scratch>/src.tar.gz`.
- GitHub archives omit submodules. Add one named source per upstream submodule: take the commit `git ls-tree HEAD <submodule-path>` shows, fetch `https://github.com/<owner>/<repo>/archive/<sha>.tar.gz`, and unpack it with `get(..., destination=os.path.join(self.source_folder, "<submodule>"))`.
- With several sources, name each `conandata.yml` entry, as funchook's `funchook:` and `distorm:` entries are named.

## conanfile.py

- Offer `shared` and `fPIC` options, and drop `fPIC` on Windows in `config_options`.
- For a pure C library, call `rm_safe("compiler.cppstd")` and `rm_safe("compiler.libcxx")` in `configure()`, or `package_id` carries spurious C++ fields.
- List only Conan packages in `requirements()`. Handle bundled upstream dependencies (submodules, configure-time downloads) in `source()` and `package()`, copying a bundled static lib from `build_folder` by pattern when upstream's install skips it.
- Reject unsupported architectures or OSes in `validate()` with `ConanInvalidConfiguration`.
- Use `cmake_layout(self, src_folder="src")`, `CMakeToolchain` and `CMakeDeps`. In `generate()`, set upstream's cache variables to disable tests, force install on and pick the install dirs.
- `source()` calls `get(self, **self.conan_data["sources"][self.version], ...)`, then `apply_conandata_patches(self)` when there are patches. `build()` is `cmake.configure()` then `cmake.build()`.
- In `package()`, run `cmake.install()`, copy `LICENSE` to `licenses/`, and remove `lib/cmake`, `lib/pkgconfig` and `share`.
- In `package_info()`, declare `cpp_info.libs`, the `cmake_file_name` and `cmake_target_name` properties, `system_libs` per upstream's link line, as funchook declares `psapi` on Windows and `dl` on Linux, and `cpp_info.requires`.
- Set `cpp_info.requires = ["<dep>::<dep>"]` for each Conan dependency, or consuming the package as static leaves unresolved symbols.
- When `conan create` reports `Library '<name>-static' not found in package`, upstream's `OUTPUT_NAME` differs from `cpp_info.libs`: read the installed package's `lib/` folder (`.conan2/p/b/<name>*/p/lib`) and fix the recipe.

## Patches

- Patch an upstream `FetchContent` or `ExternalProject_Add` to try `find_package` first and fall back to the bundled path, as `recipes/funchook/all/patches/1.1.3-external-capstone.patch` does.
- Check that `find_package(<dep> CONFIG QUIET)` sets `<dep>_FOUND`, because `QUIET` hides the miss. A silent miss shows as a test executable that crashes silently, from an ABI mismatch between two builds of the same library.
- Keep `patches/` flat, name each patch `<version>-<short>.patch`, and select patches per version in `conandata.yml`.
- Apply a patch that only one option value needs in `build()`, since `source()` runs once for every configuration of the recipe.
- Write patches against an upstream tree extracted outside the repository, and run `git apply` on it from outside the repository's work tree: inside a subfolder of the work tree, git silently skips every path outside that folder.

## test_package

- Write a `test_package` with `test_type = "explicit"` that requires `self.tested_reference_str` and runs the built executable through `self.run(exe, env="conanrun")` inside `can_run(self)`. Its `CMakeLists.txt` uses `find_package(<name> CONFIG REQUIRED)` and links `<name>::<name>`.
- Exercise a real entrypoint end to end, so a clean exit proves the package works beyond linking. When an end-to-end test is impossible, stop and ask the user for a snippet that exercises the main entrypoint.
- For a hooking library, mark the hook target `NOINLINE` and its locals `volatile`, as funchook's `test_package.c` does: compiler inlining breaks function hooking and pointer comparisons.
