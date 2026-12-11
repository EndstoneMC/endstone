---
name: signatures
description: Takes one BDS symbol entry in scripts/configs/*.toml from a dump_symbols.py warning to a confirmed, re-cut and recorded signature: locate, confirm, cut, replay, write the recipe. Use when dump_symbols.py reports Pattern not found, an ambiguous pattern or an offset not divisible by 8, when a signature broke after a BDS update, to re-cut or refresh a signature, to add an entry for a hook or BEDROCK_CALL, or to check one entry against the official symbols.
---

# Signatures

Read `rules/symbols.md` first: the symbol config format, the meaning of each field, the `rip_offset` table, the recipe format and key naming.

## 1. Read the dumper's warnings

- Run the dumper, `scripts/dump_symbols.py`, per platform: `uv run --script scripts/dump_symbols.py scripts/configs/windows.toml`, then `scripts/configs/linux.toml`, and list every warning. It logs `Found signature: <name> => 0x..` per hit and an ERROR `Pattern not found: <pattern> for <name>` per miss, and exits 0 even when entries fail.
- Read the warnings as well as the summary `Finished signature scanning: <found>/<total> items successful`: two WARNING lines are hard failures that leave the run going.
  - `Ambiguous pattern for <name>: N matches resolving to M distinct addresses; taking 0x.., rejecting ...`: `dump_symbols.py` took the first of every match. Treat the entry as unresolved, and tighten the signature or anchor it on a call site. Matches that all resolve to one address, such as several call sites of one callee or many loads of one global, log nothing and are harmless.
  - `Offset 0x.. is not divisible by 8.`: on a function entry, a prologue signature still carrying `rip_relative` and `rip_offset`, or a match inside the function. On a byte-patch entry with `extra`, and on most data globals, it is expected.
- `rip_relative is set for <name> but the bytes at rip_offset ... are not a rip-relative instruction` means a prologue signature kept `rip_relative`: delete `rip_relative` and `rip_offset`. `dump_symbols.py` skips this check when `offsets` is set; check such an entry by hand, since a wrong non-zero address builds green and crashes when the server calls it.
- Read a miss by platform. A prologue miss means the function's own codegen changed; a call-site miss means a caller changed.

| Miss on | Means | Then |
| --- | --- | --- |
| Both platforms | the function or its callers changed; a declaration change when the Windows mangled name changed | `abi` `references/parameters/changes.md` |
| Windows, under `--pdb` | a changed mangled name: parameters, return type, `const` or access (`abi` `references/parameters/changes.md`, Mangling that hides or fakes a change) | fix the `src/bedrock` declaration, since the key derives from `__FUNCDNAME__` |
| Linux, or a Windows fallback hit on an ordinary name | a stale signature or a different function | re-cut (step 4) |

- To tell a signature stale at this build from one already wrong, run `dump_symbols.py` against the previous build: copy the symbol config, set the old `version`, and afterwards `git checkout src/bedrock/symbols/`, since the run overwrites it. A signature that matches the previous binary and misses the new one went stale now; one missing both was already wrong.
- To check every entry at once in IDA, widen each `?` in the symbol config to `??` and pass every entry in one `find_bytes(patterns:[...], limit:2)` call: 1 match keeps the entry, 0 or 2 (two or more) mark it stale. Re-run a `Tool timed out` entry alone to get its count. When every entry reads stale, run `get_bytes(VA, 16)` on one known-good entry: a wrong database or a syntax slip fails every entry at once.
- Run steps 2 and 3 on every entry, hits included: a stale signature can land on a similar prologue, match a different function of the old shape, and fail when the code runs. Until the symbols arrive, every entry is signature-resolved and unverified by name: check the whole symbol table against the previous build's and both binaries.

## 2. Locate

- Check that each hooked and `BEDROCK_CALL` function still exists in the target, and re-derive its declaration against it: an old signature keeps matching a sibling of a split or inlined function.
- Treat a recipe step that no longer matches as drift: the code moved or changed shape, and the function can still exist. Decompile the candidate and judge it by what it does.
- Pick the technique by target, capstone first on day 0 (`capstone`, What capstone settles and what waits for IDA):

| Target | You have | Read |
| --- | --- | --- |
| A function owning a unique string | binaries | [function.md](references/function.md): With capstone 1, In IDA 2 |
| A function beside a string-locatable neighbour (caller, callee, sibling, forwarder, virtual base) | binaries, the previous build's named database | [function.md](references/function.md): With capstone 2, In IDA 3 |
| A string-free function (constants, hashes, EnTT ids) | binaries | [function.md](references/function.md): With capstone 3-4, In IDA 6 |
| A function reachable through thunks alone | binaries | [function.md](references/function.md): With capstone 5 |
| A function whose anchor string was deleted | binaries, the previous build's named database | [function.md](references/function.md): With capstone 6 |
| A function for bedrock-dumper, at run time or across preview builds | the loaded image, the last build with RTTI | [function.md](references/function.md): With capstone 8-9 |
| A constructor, a function reached through a packet's vtable, or a static packet builder | binaries | [function.md](references/function.md): In IDA 5, 7-8 |
| A virtual function | its vtable located (`abi`) | [function.md](references/function.md): In IDA 9 |
| A Linux function with no names on either side | stripped Linux binaries | [function.md](references/function.md): In IDA 10 |
| The same function on the other platform | the function on one platform | [function.md](references/function.md): In IDA 11 |
| A function renamed, with a changed mangled name, or gone from the PDB | PDB | [function.md](references/function.md): With the symbols |
| A data global, list head or registry static | binaries | [data.md](references/data.md): With capstone 1-3, In IDA 1, 3, 6 |
| An array global | binaries | [data.md](references/data.md): In IDA 2 |
| A byte-patch site inside a function | binaries | [data.md](references/data.md): In IDA 4 |
| A command parse rule instance or type id | binaries | [data.md](references/data.md): In IDA 5 |
| A function inlined into its callers, everywhere or on one platform | both binaries | [inlined-and-folded.md](references/inlined-and-folded.md): With capstone 2, In IDA 1 |
| A function split, vanished or left as a dead copy | binaries | [inlined-and-folded.md](references/inlined-and-folded.md): With capstone 2, In IDA 2 |
| A byte-identical singleton accessor | binaries | [inlined-and-folded.md](references/inlined-and-folded.md): With capstone 1, In IDA 3 |
| Byte-identical twins differing in rel32s | binaries | [inlined-and-folded.md](references/inlined-and-folded.md): With capstone 1, In IDA 4 |
| A lambda body, thread proc or compiler thunk | binaries | [inlined-and-folded.md](references/inlined-and-folded.md): In IDA 5 |
| An ICF-folded body, or several names at one address | PDB or binaries | [inlined-and-folded.md](references/inlined-and-folded.md): In IDA 6, With the symbols |

## 3. Confirm

- Decompile every located, refreshed or reconstructed function: match its logic, distinctive constants, argument and return shape and call graph against the previous build's named database, and compare the body at the boundary in both databases.
- Check that the entry resolves to an exact function start, with match count 1 and the match at the start: `.pdata` `BeginAddress` or FDE `initial_location` (`capstone`, Function bounds), or `ida_funcs.get_func(ea).start_ea == ea`. A match inside the function is wrong: funchook hooks any address, so a prologue that gained a push makes the old signature match 2 bytes late on bytes that still decode as a prologue, and the epilogue pops a register the hook skipped, corrupting the stack on every call.
- For a table of 60 or more entries, prefilter: an entry at an exact start whose referenced-string set is a superset of the old named function's is confirmed. Decompile the string-less rest, triaged as `ida` Querying describes.
- On a hotfix, a body that matches the previous build's at 90% or more replaces decompiling (`capstone` `references/compare-builds.md`). Confirm a data global by its reference population ([data.md](references/data.md), Confirm).
- Each of these alone is triage: size, size ratio, string overlap, vtable slot index, address neighbourhood, the RVA at the old build, RVA-delta bands, callee-name overlap, Hex-Rays prototype, auto-name and signature uniqueness.
- Same-named overloads have different bodies (`sendPacket(string&, Reliability, Compressibility)` against `sendPacket(string&, Packet&, ...)`): match the body to what the hook expects.
- The same RVA can hold a different function in another build (the named database's `0x8e8a00` was `changeToValueType`, the new one's `RepositorySources::initializePackSource`): identify the new body by behaviour against the old named function.
- Check a unique prologue signature even when it resolved: it can move silently to a lookalike when the target's codegen changes. Check that the recipe's anchor-string xref falls inside the resolved `.pdata` or FDE extent.
- Report a hooked symbol as resolving once it lands on the intended function, not a twin, its mangled name matches the declaration, and its signature is unique.
- The checks that identify each kind of target, and the order for a whole table resolved by signature alone, are under Confirm in [function.md](references/function.md), [data.md](references/data.md) and, for families and twins, [inlined-and-folded.md](references/inlined-and-folded.md).

## 4. Cut

Follow [references/cut.md](references/cut.md): choose the form, cut with capstone or in IDA, and build hard call sites by hand.

## 5. Replay

- Re-run `dump_symbols.py` on both symbol configs until `N/N items successful` with no hard-failure warning. Report each entry as kept, re-cut (direct or rip, with any form change) or not found.
- Run every new signature against the previous binary too, and check that it lands on the old known-good offset. This checks the signature; step 3 checks the match in the new binary.
- When `windows.h` was generated with `--pdb` from the Windows binary's own PDB, run `uv run --script scripts/dump_symbols.py scripts/configs/windows.toml` without `--pdb`, then `git --no-pager diff src/bedrock/symbols/windows.h`: an empty diff means every signature resolves to the PDB's offset, and a CRLF warning is harmless. Then `git checkout src/bedrock/symbols/windows.h`, and run it once more after editing recipes to confirm the symbol config still parses and resolves.

## 6. Write the recipe

- Write the recipe from the previous build's named database; the new signature and its address check need the target database.
- Anchor the recipe on what the target has: a unique string with an xref (a validation label, a specific log or error message, a command or translation key, an NBT key; [function.md](references/function.md), With capstone 1); with generic strings alone, a call site in a named caller, a packet vtable or a vtable slot of a named virtual; with no string, a call from an already located function or a distinctive immediate.
- On Linux anchor steps on strings, immediates or vtable relocations, since a build can lack RTTI (`capstone`, The binaries). Use a typeinfo name as the identity check against an older build with RTTI.
- The recipe of a string-literal-anchored entry, or of one whose signature matches several sites of its one target, says so. The recipe of an entry whose target has byte-identical siblings names the family in its first step.

## 7. With the symbols

When the symbols arrive (`ida`, What each artifact gives and when it arrives), check every entry against them as [references/with-the-symbols.md](references/with-the-symbols.md) describes.
