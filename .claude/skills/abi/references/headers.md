# The headers

bedrock-headers is dwarf2cpp output of the Android client. This file says what it settles and how to read it; when the headers land during a bump, `upgrade-bds` gives the order of work.

## What the headers settle

### With the headers

1. bedrock-headers is generated from the Android client's arm64-v8a DWARF. Each dump is an orphan branch `android/r<NN>_u<N>`, one parentless commit holding the whole reconstructed tree of one binary, named after the BDS update line (`r<NN>_u<N>` is `1.<NN>.<N>x`). List the dumps with `git ls-remote --heads origin 'android/*'`. A missing branch is made as `ida` `references/symbol-files.md`, Making a missing bedrock-headers branch, says.
2. A dump is laid out under the build's source paths: `handheld/` holds the game code, and the top-level `src/base/` the shared `Core` library.
3. The headers inherit the Android DWARF's properties: client-only types and members, arm64 libc++ layout, and platform-conditional declarations that differ from the server's. They hold bare declarations, free of `static_assert`, `sizeof`, `#include` and vtable-index annotations. The same `r<NN>_u<N>` can name different builds in bedrock-headers and protocol-docs.
4. The headers omit: default arguments; `noexcept`, `constexpr` and `consteval`; friends and attributes, so `[[no_unique_address]]` is stripped; default member initializers and enumerator expressions, keeping only values; uninstantiated templates and unused member typedefs; members of classes no unit defines; `thread_local` on aarch64; `final`; `= default`, except on by-value special members; lambda columns.
5. The dumps are template-instantiated: infer a generic template from its instantiations.
6. The target build's binary or PDB settles member offsets, `sizeof`, the bodies of server-only enums, vtable contents and whether a function has an out-of-line body, and wins over the headers on each. The headers settle names, nesting, C++ types and member order.
7. Settle a name, member order, base class, virtual order, enum value or signature from the headers first, then `EndstoneMC/protocol-docs`, then `Mojang/bedrock-protocol-docs`. CloudburstMC and gophertunnel settle no name or layout; use them only to cross-check a wire encoding ([packet/wire.md](packet/wire.md), What changed on the wire). protocol-docs at the era's branch answers cereal encodings; a hand-written writer is decompiled in that build's database. When header access is missing, work as `ida`, Evidence and citing a find, says.
8. Take member names from the branch of the target build's update line (`r<NN>_u<N>` for `1.<NN>.<N>x`): an older branch can label a slot since renamed. Use an older branch only to look up a symbol removed in the target build, and name that branch when recording the result.

## A header diff between two versions

The input is the headers for the build Endstone targets and for the one before, and optionally the target's Windows PDB with type records.

### With the headers

1. Fetch the dumps as local branches, `git fetch origin 'refs/heads/android/*:refs/heads/android/*'`, and compare two with the two-argument form, `git diff --stat android/<old> android/<new>`, optionally `-- handheld/`: `A...B` needs a merge base, which orphan branches lack.
2. A file shown as deleted often only moved. Diff the explicit blob paths in both revisions before calling a type gone or new, because a path-limited diff shows a moved file as new and hides its changes.
3. Reduce the diff to the actionable set. A diff between two builds' headers touches thousands of files, and `src/bedrock` mirrors a few hundred of them. Intersect the changed headers with `src/bedrock` by normalised basename (lowercase, `_` and `-` stripped: `Mob.h` and `mob.h`, `BlockSource.h` and `block_source.h`), by interface spelling (Endstone's `<x>_interface.h` is usually the headers' `I<X>.h`) and by declared class name, which catches renamed generated files and classes moved into a `.cpp`. The intersection still holds false matches.
4. Scope the diff to `handheld/` and the top-level `src/base/`, skipping `handheld/src-client/`.
5. Read foundational types first, starting with the top-level `src/base/`, the shared `Core` library with `BinaryStream`: it sits outside `handheld/`, and a missed change there, such as a new `BinaryStream` virtual, silently shifts a vtable. Then read shared types, network, server and commands, entities, the other non-world code, actors, items, blocks, dimensions and biomes, and the rest of the world code, one stage at a time.
6. Strip dwarf2cpp noise before reading: versioned-namespace churn (a `vX_Y_Z` path segment that changes between builds), template-instantiation lists, file regrouping (a header shown fully deleted whose types moved elsewhere), lambda source-location churn, declaration reordering and parameter-name-only changes. In template-heavy utility headers the real diff is usually empty.
7. Diff virtual lists mechanically ([vtable/find-and-diff.md](vtable/find-and-diff.md), What changed in a vtable between two builds, With the headers). A class defined inside a `.cpp` lands in `bedrock-headers/src/.../<Name>.cpp`: grep both.
8. Leave these as they are: additive enum values beyond Endstone's declared subset with the width unchanged; virtuals or members added in the undeclared tail of a class truncated with `// ...`, while an insertion in the declared part still needs handling; internal changes of a type Endstone stubs empty (`struct X {};`); new free functions or non-virtual methods outside Endstone's declarations; a newly added `std::lock_guard`, which leaves every member in place ([layout/size-and-offsets.md](layout/size-and-offsets.md), A member's offset, and how a layout changed, With capstone 9).

## Endstone's declarations against the headers

The input is a port to check, a `src/bedrock` change to review, or a placeholder to settle.

### With the headers

1. Open the header declaration for every `src/bedrock` declaration a change adds, retypes, moves or reorders, existing members included, before saying it follows the headers. Confirm a candidate header's namespace and member list before trusting it: generic names (`Function.h`, `Result.h`, `Connector.h`, `*Data`) exist several times across subsystems, and versioned and versionless variants coexist.
2. Compare Endstone against the target header directly as well as through the version diff: pre-bump drift shows only there, and is common on inline getters and on interfaces nothing derives from.
3. A binary-only bump leaves three kinds of debt the headers settle in one pass: placeholders (`unknown<slot>()` virtuals, `unknown_<off>_` members, `std::byte x[N]` stand-ins and invented struct names, each marked `// TODO(fixme): check the name`), wrong guesses (a member order or slot the size assert let through) and missed changes (anything off the crash-driven loop's path). Sweep the whole diff, not the `TODO(fixme)` list, since the placeholders are the smallest part. A placeholder with a justification comment is still a placeholder (`rules/bedrock.md`, When a name is unknown).
4. Keep the scope. Report pre-existing drift in a base that another Endstone class overrides separately instead of fixing it in the sweep, since changing a base signature breaks the `override` below it. Port only what Endstone declares: narrow by omitting, and keep what stays exactly as the headers have it.
5. Fix what each change breaks, as `rules/bedrock.md`, Porting a declaration, lists, such as the derived class an added pure virtual makes abstract ([vtable/declare.md](vtable/declare.md), Vtable emission and abstract classes).
6. Cross-check at the end: every edited signature, vtable slot, member type and order and structural change in `src/bedrock` traces to a concrete hunk in the header diff. Revert anything unbacked: invented types, guessed members, signatures that only look right.
7. Before removing a declaration an audit calls invented, check the binary: a body recovered from it makes the declaration real.

### Confirm

1. Every layout fact in the port traces to the target build's binary or its PDB ([layout/size-and-offsets.md](layout/size-and-offsets.md)).
