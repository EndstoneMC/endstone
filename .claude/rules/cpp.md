---
paths:
  - "**/*.h"
  - "**/*.cpp"
---

# C++

## Formatting and naming

- Formatting, naming and include order come from `.clang-format` and `.clang-tidy` at the repository root.
- Format only the lines you change, with clang-format 20 as `CLAUDE.md` runs it: CI installs LLVM 20 (`.github/actions/setup-clang` defaults `llvm-version` to `'20'`), and a newer major reflows shipped code.
- Start every new file you author, in `src/bedrock` too, with the 13-line Apache-2.0 header copied from a sibling file, ending with the "limitations under the License." line. Diff it against the sibling: a header cut short after the license URL is the common defect. Vendored third-party files keep their own header.

## Writing new code

- Write the smallest faithful implementation: mirror BDS's structure, or Bukkit's where Endstone ports Bukkit API, with the same names, shapes and call paths. Add a limit, cache or abstraction only where BDS or Bukkit has one.
- Write for a human maintainer who reads and edits the code without AI: plain structure and few layers. Generate code only when the output reads well on its own and the generator is small and rerunnable by hand. Improve code by changing the existing design in place.
- Keep code that adds value; delete defensive code whose removal changes nothing a user relies on.
- Put logic where it is used or in the member that owns it; a small local lambda is fine. A free helper function, a `detail::` namespace or an exported parse or format helper is a finding; a hook file keeps its context in its anonymous namespace (`rules/hooks.md`).
- Add no free function to a core header: check the diff of `src/endstone/core/**.h` for new namespace-scope declarations.
- Inline a one-off value as a literal at its use.
- Fix the root cause, then grep the file and its siblings for the same mistake. A try/catch around a use-after-free, a null guard over a wrong offset or a delay that dodges an ordering problem leaves the bug in place. Report an adjacent problem and land it separately.
- In an `#if`, branch on the outer condition first and nest the inner `#if` in each branch.
- Bind a temporary to a local before a range-for over one of its members (`for (x : *f().member_)`); before C++23 the temporary dies before the body runs.
- In `endstone::` code, qualify a BDS type as `::X` wherever `endstone::X` also exists (`::Actor`, `::Player`, `::BlockType`), as `EndstoneRegistry<BlockType, ::BlockType>` in `server.cpp` does. Unqualified, the name resolves to `endstone::X`, which can compile and fail only at link.
- Convert an enum to its underlying value with `std::to_underlying` in the C++23 targets and with `static_cast` in `include/endstone`, which stays C++20 (`rules/build.md`).

## Adding or removing an include

- Include what you use: clang-cl pulls in standard headers only where you include them, so a missing include builds on one platform and fails on the other.
- When refactoring, find includes you no longer use by hand and remove them; the build runs no include-what-you-use check.
- Forward-declare a type a header uses only as a pointer or reference member, a parameter or return type, a `typedef` or `using` alias, a `friend` or an STL element type, and put the real `#include` in the `.cpp`. Keep a by-value member by value.
- Keep the full `#include` when the header inherits from the type, holds it by value, calls its members, takes `sizeof` or instantiates a template that needs it complete.
- Hold an incomplete type in `std::unique_ptr` or `std::shared_ptr` when the owner's destructor is declared in the header and defined in the `.cpp`, since `unique_ptr` needs the complete type where its deleter runs.
- Forward-declare in the type's real namespace, nested inside the file's existing outer namespace block; a wrong namespace silently declares a different type. `class PluginLoader;` sits inside the `namespace endstone {` block that also holds `namespace core { class EndstonePluginManager ... }`.
- On Windows the `endstone` target defines `NOMINMAX` and `WIN32_LEAN_AND_MEAN` (`include/CMakeLists.txt`), because `<winsock2.h>` and `<windows.h>` define `min` and `max` macros that clobber `std::min` and `std::max`. A header that includes either still guards the include itself, as `src/bedrock/network/network_identifier.h` does: `#ifdef _WIN32`, then `#ifndef`-guarded `WIN32_LEAN_AND_MEAN` and `NOMINMAX`, then the `#include`.

## Making a header cheaper to compile

- Declare constructors, destructors and non-trivial virtuals in the header and define or `= default` them in the `.cpp`; only cheap non-virtual getters and setters go inline. A class whose virtuals are all inline has no key function, so every TU that uses it emits its vtable and every inline virtual body. Forward-declare nested classes and define them in the `.cpp`.
- Keep `magic_enum::enum_name` on a large enum, `std::regex` and heavy `std::format` bodies out of widely included headers: declare a function there and define it once in a `.cpp`. Construct a `std::regex` only in a function defined in a `.cpp`, and match a suffix or glob with string compares.
- Measure before optimising: ask the user whether to run a `-ftime-trace` build now or defer it, and aggregate its traces as ClangBuildAnalyzer does, ranking headers by self-parse time times include count and template instantiations by total time. Trim or out-line a header to cut its own cost; forward-declare it out of a hub header to cut its inclusive cost. Measure again the same way.
- When a single-TU syntax check disagrees with the real build, the repository-root `compile_commands.json` is stale and misses defines such as `-DNOMINMAX` and `-DWIN32_LEAN_AND_MEAN`; take the flags from a `FAILED:` line in the build log.
