---
name: ida
description: Builds, opens and queries BDS IDA databases through idalib, downloads BDS binaries, and says what each artifact (binary, PDB, .debug, Android .so, headers, protocol docs) gives and when it arrives. Use when asked to download a BDS build, build, open or recover an IDA database, check on a running analysis, fetch the official symbols, pair a PDB or .debug with its binary, read a PDB or DWARF, make a bedrock-headers branch, find a string's xrefs in IDA, name a crash frame, or cite BDS evidence.
---

# IDA

Read [references/build-database.md](references/build-database.md) to build a database, [references/recover-database.md](references/recover-database.md) to recover a database that fails to open, and [references/symbol-files.md](references/symbol-files.md) to fetch the symbols, pair a symbol file with its binary, read a PDB or DWARF outside IDA, or make a missing bedrock-headers branch.

## Where things live

- Binaries, symbol files and databases sit in the bedrock-symbols checkout, a sibling of the repository, in build folders `<arch>/<a.b.c.d>/` (`win32_server_x64/1.26.65.1/`). `<arch>` is `win32_server_x64` or `linux_server_x64` for BDS, `gamecore_x64_desktop` for the Windows client and `android_arm64_v8a_google` for the Android client.
- A build folder holds the binary, its symbol file once the symbols arrive, the `.i64` and `idat.log`. A named database is built with the PDB or `.debug` beside the binary, a nameless one without; when a build has both, the nameless one sits in `nameless/`.
- Resolve the sibling checkouts (bedrock-symbols, bedrock-headers, bedrock-dumper, bedrock-protocol, dwarf2cpp, protocol-docs, spyglass) from the repository root, and take the target build's `version` from `scripts/configs/windows.toml`.
- Open the previous build's named database from its build folder, whose name gives the build.

## What each artifact gives and when it arrives

Day 0 and hotfix are as `CLAUDE.md` Terms define them. A hotfix gets no symbols.

| Artifact | Arrives |
| --- | --- |
| Protocol docs for preview builds | weeks before day 0 |
| BDS zips for Windows and Linux; protocol docs for the stable build | day 0 |
| The symbols: Windows PDB, Linux `.debug`, Android `libminecraftpe.so` | day 0 to day 9 |
| The headers, a bedrock-headers branch | the day the symbols arrive |

| Artifact | Names | Types and layouts | Vtables | Line info |
| --- | --- | --- | --- | --- |
| Windows PDB | mangled publics for functions and data, plus module procedure records naming functions with no public | full MSVC x64 layouts with sizes and fields; source file and line of each class | `??_7` vftable publics for addresses; vftable offsets on introducing virtuals | yes, with inline sites |
| Linux `.debug` | `.symtab` only, Itanium mangled; the DWARF has short unqualified names | none for Minecraft, only third-party, libc++ and sysroot types | slot contents from `.symtab` `_ZTV` symbols plus the binary's `.rela.dyn`, not in DWARF | yes, with inline-call trees |
| Android `libminecraftpe.so` | `.symtab`, and DWARF methods carry linkage names | full, from the client build | `DW_AT_vtable_elem_location` on every virtual | yes |
| bedrock-headers | source-level declarations, unmangled, no addresses | member order and types; no sizes or offsets | virtual declaration order, no slot numbers | no |

- Without its PDB the Windows binary has no names: it exports 6 symbols. The shipped Linux binary has no `.symtab`, and its `.dynsym` holds undefined imports alone. About 97% of functions are local after LTO, so the `.debug` `.symtab` is the one Linux name source.
- The Linux `.debug` carries the shipped binary's build ID and describes its code: every allocated section is NOBITS, leaving `.comment`, the `.debug_*` sections, `.symtab`, `.strtab` and `.shstrtab`. It is DWARF 5; the Android `.so` is DWARF 4.
- The `.debug` and the PDB map a Minecraft function to its source file and line; the Android DWARF has the same line numbers for the same source revision.
- The `.debug`'s Minecraft compile units (CUs) hold subprograms, inlined subroutines and call sites: it gives names, and Linux layouts come from the Android DWARF or the headers (`abi` `references/layout/size-and-offsets.md`).
- The headers are the dwarf2cpp output of the Android `.so`, one bedrock-headers branch per update line (`abi` `references/headers.md`). Protocol docs, their branches and how to read them are in `abi` `references/packet/wire.md`.

## Fetching a build

- Before building a database, download both platforms in the foreground: `uv run --script scripts/fetch_bds.py --platform windows`, then `--platform linux`. The last stdout line is the binary's path, relative to the working directory in POSIX style, or absolute when it sits on another drive.
- `--version X.Y.Z` defaults to `version` in `scripts/configs/<platform>.toml`: before a bump, set `version` in the symbol config or pass `--version`. `--dest DIR` defaults to the build folder `<arch>/<a.b.c.d>/` in the bedrock-symbols checkout.
- The script extracts `bedrock_server.exe` or `bedrock_server` alone. Before any network call it returns an extracted binary, with no check of its build or hash, from `--dest`, or without `--dest` from the build folder `<arch>/<version>.*/` when exactly one holds it, so a build fetched once works offline: delete the binary to extract again.
- The script resolves the build through EndstoneMC/bedrock-server-data, `https://raw.githubusercontent.com/EndstoneMC/bedrock-server-data/v2/release/<version>/metadata.json`, fields `binary.<platform>.url` and `binary.<platform>.sha256`; `versions.json` there lists every build.
- The script caches the zip at `~/.bedrock_server/<platform>/<basename of the URL>`, named by the four-part build (`bedrock-server-1.26.70.3.zip`), and reuses it when its SHA-256 matches the metadata.
- On day 0 bedrock-server-data has no metadata yet: on the 404 the script falls back to Mojang's links API (`https://net-secondary.web.minecraft-services.net/api/v1.0/download/links`, types `serverBedrockWindows` and `serverBedrockLinux`) and accepts a link whose basename starts with `bedrock-server-<version>.`. The fallback checks no SHA-256 and reuses a cached zip as is.
- The links API serves Mojang's current build alone. Once a newer build replaces it, the fallback fails with `Mojang's current <platform> release is not version <v>`: wait for the metadata, or download on day 0 so the zip stays cached.
- After an interrupted download, delete `~/.bedrock_server/<platform>/<zip>`: the script writes straight to the cache path, and the next run fails with `BadZipFile` or extracts a truncated binary.
- The script reads release metadata. To fetch a preview build, download it by hand from `https://raw.githubusercontent.com/EndstoneMC/bedrock-server-data/v2/preview/<X.Y.Z-preview.N>/metadata.json`, check the zip against `binary.<platform>.sha256`, and extract the binary to its build folder (`1.27.0-preview.22` is build `1.27.0.22`).

## Building a database

Follow [references/build-database.md](references/build-database.md): find `idat`, put the symbol file beside the binary for a named database, launch one background job per platform, follow its progress and check that it is done.

## Opening a database

- The idalib tools are the ida-pro plugin's `mcp__plugin_ida-pro_idalib__*`; `list_instances` and `select_instance` are `mcp__plugin_ida-pro_gui__*`.
- Open the `.i64` once its `idat` has exited, one session per database named by platform and build: `idalib_open(<...>.i64, session_id:"windows-1.26.70", run_auto_analysis:false)`, and `"linux-1.26.70"` for the Linux one.
- Before each session run `idalib_list` and read `idb_path` to know which database is the target and which the previous build's named database. Reuse an open session through `idalib_switch` or the `database:` parameter.
- An idalib session runs one call at a time: issue idalib calls in sequence, and read and decide in parallel. Open one multi-GB database per worker at a time; several at once exhaust swap.
- Keep the previous build's named database open beside the target, as two idalib sessions or two GUI instances switched with `list_instances` and `select_instance`. While the target is still in auto-analysis, work in the named database.
- Before working in a named database, check that its `idat.log` has the symbol lines ([references/build-database.md](references/build-database.md)) and its functions carry real names. A database built without its PDB, or a Linux database whose `.debug` IDA missed, is nameless even with the symbol file beside it: take that build's names from the PDB publics and the `.debug` `.symtab`.
- The MCP supervisor recycles an idle worker after a few minutes, which unbinds the session (`idalib_switch <session>` "not found", "No database bound"): issue calls back to back, and after a pause check `idalib_current` or `idalib_list`, then reopen and rebind.
- Measure a worker's memory with `PrivateMemorySize`; `WorkingSetSize` reads near 0 for a memory-mapped database.
- Keep RE scratch under `build/re/<task>/`; other jobs overwrite `build/re/scripts`.

## Querying

- On a Windows database built without a current PDB, try `lookup_funcs` on the exact mangled name first: some methods carry demangled names, while constructors and vtables have none.
- `lookup_funcs` and `decompile` take the exact mangled name; `imports_query`, `func_query` and `list_globals` filters are globs; `find_regex` takes a regex.
- Search a string with `find_bytes` on its ASCII hex, built from `get_bytes(addr, N)` read past the visible end to the `00`: `get_string` can define the item shorter than the literal (`"1 startSleepIn"` for `"1 startSleepInBed"`).
- `func_profile(include_lists:true)` returns strings, callees, constants and `caller_count` in one call; `include_lists:false` gives `string_ref_count` alone. Triage candidates with `include_lists:false`, run `include_lists:true` on the non-zero ones, and decompile the ambiguous ones. `string_ref_count` 0 means the function has no string of its own: go indirect, through its callers or constants.
- `decompile` hides inlined `EventCoordinator::sendX` dispatches: find dispatchers with `xrefs_to` on the `_Func_impl_no_alloc` lambda vtable, MSVC's `std::function` storage, from `list_globals`.
- When `decompile` truncates, near 44 KB, reach the instruction with `disasm(func, offset, max_instructions)` paging, or with `xrefs_to` on the import thunk it calls.
- Where the plugin exposes `py_eval`, nest helpers inside one function: two top-level `def`s cannot call each other. When `xrefs_to` or `make_signature` time out on a busy database, use `find_bytes`, or xrefs through `py_eval`.
- Read `get_bytes` at an address `func_profile` calls "Not a function" before rejecting it: it can be an unanalysed region (a tail-call thunk reads `48 89 D1 E9 ... CC`, `mov rcx,rdx; jmp rel32; int3`).
- Walk vtables by reading qwords, since most vtable targets of a fresh database are still undefined. An address is a function start when `ida_funcs.get_func(ea).start_ea == ea`.
- On a database opened without auto-analysis, `decompile` returns `JUMPOUT` until code exists: create instructions over that one function's range. `enable_auto` and `auto_wait` start an hours-long whole-binary analysis.
- When Hex-Rays reports "call analysis failed" on such a database, at `_invoke_watson` calls or direct calls passing stack arguments, patch those calls to `nop` in a scratch copy.
- Treat a fresh database's auto-names and Hex-Rays prototypes as guesses, and decide by the body.
- `rename` each located helper to its full mangled name in the target database, so later `xrefs_to` and `func_profile` output reads by name; locating `SayCommand::_sendMessage` also names its caller `SayCommand::execute`.
- For a nameless build, the last build with a PDB gives the named database: its `??_7<Class>@@6B@` vftable symbols and named getters map slots to members, its constructors `??0Class@@` and destructors `??1Class@@` give member offsets, and its type records name sub-objects.
- Read Bedrock container types (`small_vector`, `dynamic_bitset`, registries) from a named Windows database's type library, or load its `.til` into a scratch database.
- A named Linux database built on a `.debug` with the shipped Linux binary's build ID has that binary's addresses: export its names through idalib and apply them to the stripped binary.
- Name a `??` crash frame at its build through the first source that build has: the PDB, through the named Windows database or the PDB publics; the named Linux database; or the `.pdata` bounds of the containing function (`capstone`, Function bounds), matched to a named build's function by its rip-relative strings and instruction shape.

## Evidence and citing a find

- Cite a find by address, RVA or mangled name, plus the database and build that settled it, and a fact the headers settled as "confirmed against the headers". `CLAUDE.md` says what a commit, PR or issue may carry and what a report to the user in the session may quote.
- When databases disagree, the target build's database wins.
- Pick the database by role: offsets and layout from the Windows binary of the build closest to the target, backed by Linux evidence; mechanism from a named database of the target.
- Recover a function body from the binary: a one-call body names its delegate by vtable slot, an ICF-folded address proves the bodies identical, a `lea` before `operator<<` gives the literal.
- Settle a fact from the source `abi` `references/headers.md` "What the headers settle" ranks first. Without header access, evidence comes from the binaries, a named older database, protocol-docs and `bedrock-protocol` for names and layout. Endstone's own `src/bedrock` and core code is a reconstruction: report where it differs from the binary.
- Community sources (public RE projects, Java-name extrapolation, third-party symbol-less decompiles, a neighbouring file) settle no name or layout (`abi` `references/headers.md` "What the headers settle"), and the presence of a string alone proves nothing.
- A past Endstone symbol table gives a Linux RVA for a build Endstone once supported: use it as a lead to a slot or function on that build, and accept it only when the slot or function start the binary itself has there matches.
- Confirm every behaviour a probe, a script or run that prints what the code does, shows in the source that produces it, cited as `path:line`; mark a claim absent from the source unconfirmed.
- When the sources leave a point open, report it as unverified with the reason, leave it out of the change, and ask the user to check names and layout against the headers.
