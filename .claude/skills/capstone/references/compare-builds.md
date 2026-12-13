# Comparing two builds

Run these checks to prove a hotfix ABI-free, and on every table resolved by signature alone: they catch a signature that matched a different function.

## Whole binary

- lief alone proves a hotfix off the current stable build ABI-free in minutes. When `.pdata` and `.eh_frame` are byte-identical, every section keeps its size and address, and `.text` differs in rip-relative displacements and version or build constants alone, no offset moved.
- Otherwise prove it with the checks below, and run them even when every entry resolved, since a hotfix can move one entry whose loose signature then matches elsewhere:
  1. Every code entry's body matches the previous build's (Body comparison).
  2. Every entry's delta fits the bands, and data entries move by one consistent delta (RVA-delta bands).
  3. Linux `.data.rel.ro` stays index-aligned pointer for pointer, and the Windows `.rdata` code-pointer count is unchanged (Vtable-invariant sweep).
  4. The network protocol version is unchanged, or its new value is recorded (`abi` `references/packet/wire.md` "The network protocol version").

## RVA-delta bands

- Sort every resolved offset by RVA and print `new - old` against the previous committed symbol table. A rebuild with a few insertions gives a small set of deltas that step up with RVA. A negative delta, an outlier or a flipped relative order is a signature that matched the wrong place.
- A symbol's delta is section shift plus intra-section shift: compare the `.text` and `.bss` virtual addresses of both binaries before calling a delta anomalous. When Linux `.text` itself moved by `S`, an insertion of `I` bytes inside it reads `S + I`.
- PE sections are page-aligned: `.text` growing within its page count leaves `.data` in place, so a global's delta of exactly 0 while code shifted is correct.
- Local non-monotonic shifts under 1 MB are linker noise. After a link-order reshuffle, correct answers move by megabytes, same-class functions in opposite directions: treat the bands as a hint and decide by the body.

## Body comparison

- Read about 256 bytes at the new offset in the new binary and at the old offset in the old one, and require at least 90% byte equality; a signature that matched another function scores well below. When the build left the function unchanged, this comparison replaces decompiling.
- On a build with no PDB, a function at the same RVA as a named function of the previous build takes that name when the two bodies share at least 90% of their bytes, checked per function: code regions move even between patch builds.
- `.bss` data has no file content: check it as `signatures` `references/data.md` describes under Confirm.

## Vtable-invariant sweep

- Linux: walk `.data.rel.ro` as a qword array and compare index by index, allowing the known section shifts. Index-aligned end to end means no pointer was inserted or removed.
- Residual differences in an aligned Linux `.data.rel.ro` are plain data: counters, build hashes and a packed version constant `0x0001_00<patch>_00<minor>_0001` (major, minor and patch, in hex) whose patch byte changes every build.
- Windows: `.rdata` interleaves vtables with string and float blobs, so classify each qword (into `.text`, into `.rdata`, zero, plain data) and compare the total count of code pointers. Equal counts mean no slot was added or removed.
- When the counts differ on a Linux binary with RTTI, key every vtable by its typeinfo name (`_ZTS` to typeinfo to address points with an unrelocated `offset_to_top == 0`), record each class's slot-run lengths and compare the two maps. Template instantiations that appear or vanish are routine, whole classes included, such as a cereal constraint helper and `__shared_ptr_emplace<T>` control-block vtables.
- A vanished `__shared_ptr_emplace<T>` is a lead for a member that changed from `shared_ptr<T>` to `unique_ptr<T>`: check it as `abi` `references/layout/size-and-offsets.md` describes.
