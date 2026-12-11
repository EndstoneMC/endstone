---
name: capstone
description: Reads BDS binaries with no IDA database, through lief, capstone and numpy: function bounds from .pdata and .eh_frame_hdr, string and rip-reference scans, an E8 call index, Linux relocations and RTTI walks. Use while no database exists yet, as on day 0, or when asked whether an address is a function start, what references a string, what calls a function, whether a hotfix moved any offset, or what changed between two BDS builds.
---

# Capstone

What a vtable, size or offset read means is in `abi`: `references/vtable/find-and-diff.md` and `references/layout/size-and-offsets.md`. Comparing two builds is in [references/compare-builds.md](references/compare-builds.md).

## What capstone settles and what waits for IDA

In the Tool column, "capstone" finishes on the raw binaries; "capstone, then IDA" finds with capstone and confirms in IDA once the database exists; "IDA" needs the database; "protocol-docs" needs no binary. Until the target's database exists, use the scans below and the call index.

| Task | Tool | How |
| --- | --- | --- |
| Find which entries broke | capstone | `scripts/dump_symbols.py` is a lief regex over `.text`; read its warnings (`signatures`) |
| Read the network protocol version | capstone | `cmp` immediates of `_validateLoginPacket` (`abi` `references/packet/wire.md`) |
| Check whether a hotfix moved any offset | capstone | [references/compare-builds.md](references/compare-builds.md) |
| Check a function start | capstone | `.pdata` `BeginAddress`, `.eh_frame_hdr` FDE |
| Find a function by a string, constant or anchored caller | capstone, then IDA | reverse string scan, constant intersection, caller-set intersection, `E8` call index |
| Find a string-less function | IDA | decompile candidates (`signatures`) |
| Re-cut a signature | capstone, then IDA | cut from the `.pdata` or FDE start with `insn.encoding`, replay, count matches; `make_signature` once the database exists (`signatures`) |
| A vtable slot, Linux with RTTI | capstone, then IDA | RTTI walk below; IDA confirms the vtable boundary |
| A vtable slot, Windows | capstone, then IDA | getter-stub runs, walking back from a `.rdata` qword, the previous build's named database |
| A vtable slot with no RTTI | IDA | a located constructor's vptr store, an inferred route (`abi` `references/vtable/find-and-diff.md`) |
| A struct size | capstone | Linux deleting-destructor sweep, `operator new` immediates (`abi` `references/layout/size-and-offsets.md`) |
| A member offset | capstone, then IDA | `this`-relative store tracker over the constructor or destructor |
| A changed declaration | capstone, then IDA | prologue argument-marshalling diff (`abi` `references/parameters/changes.md`) |
| An enum value or width; a packet's wire | protocol-docs | protocol-docs diff (`abi` `references/enum.md`, `references/packet/wire.md`) |
| A packet's members; an event variant's discriminant | IDA | `abi` `references/packet/payload.md`, `references/event-variant.md` |

## The binaries

- After `scripts/dump_symbols.py` or `scripts/fetch_bds.py`, the old and new zips of each platform sit in the zip cache `ida` "Fetching a build" names; unzip them side by side for a whole-binary comparison.
- The Windows binary is stripped. `abi` `references/vtable/find-and-diff.md` covers its missing RTTI, and `signatures` "6. Write the recipe" re-anchors a recipe that starts from a `.?AV` type descriptor.
- The Linux binary is stripped, with no `.symtab` and a tiny `.dynsym`. Before an RTTI walk, check that `_ZTS` names exist: a Linux binary without RTTI for game classes has vtables with a zero `offset_to_top` and a null typeinfo.
- clang-cl builds BDS on Windows, so `__PRETTY_FUNCTION__` and assert literals are byte-identical on both platforms apart from the source-path prefix: `/mnt/vss/_work/1/s/...` on Linux, `D:\a\_work\1\s\...` on Windows.
- PE raw file offsets differ from RVAs by a per-section delta: convert before scanning file bytes.

## Function bounds

- Windows: `.pdata` gives each function's start and extent. Parse the exception directory (data directory 3) as 12-byte `RUNTIME_FUNCTION` records, index it once per binary and cache it.
- A function starts at a `BeginAddress`: check every resolved entry against one first.
- A `.pdata` entry whose unwind-info flags (`byte0 >> 3` of the unwind info) carry `UNW_FLAG_CHAININFO` (`0x4`) is a cold or outlined chunk: its trailing `RUNTIME_FUNCTION` names the primary, and the chunk begins where the record before it ends (`next.Begin == cur.End`). Follow the chain to the owner before any string or size check; a plain lookup returns the chunk as its own function.
- Tiny tail-call thunks (an argument shuffle plus `jmp`) and leaf getters have no `.pdata` record. For an entry with none, check that the previous known-good build also lacked one, then follow the `jmp` and compare the target.
- Linux: `.eh_frame_hdr` is the `.pdata` equivalent. Its binary-search table is a sorted `(initial_location i4, fde_ptr i4)` array encoded `datarel|sdata4`, relative to the header's address; one `struct.iter_unpack` yields about 500k function starts in seconds.
- Read a Linux function's exact extent from its FDE: `pc_begin` pc-relative at fde+8, `pc_range` at fde+12. Assert that `pc_begin` equals the table value to validate the decode.

## Strings and references

- Search from the string: find it in `.rdata` or `.rodata`, scan the executable sections for rip-relative references to it, and map each hit to its function through `.pdata` or the FDE index. One good string usually yields one candidate.
- Find every rip reference in one linear pass without disassembling. A disp32 ending an instruction at section offset `p` targets `p + 4 + sext(v32)`, so test `(v32 + p) mod 2^32 == (target - 4) mod 2^32`.
  - Windows form: `disp + offset_of_disp == target_rva - section_va - 4`; test `- 8` too, for an instruction with a trailing imm32.
  - Linux form: test `u32(p) + p == (T - text_lo - 4 - imm_len) mod 2^32` for `imm_len` 0, 1, 2 and 4, and re-decode each hit with capstone.
  - Compute it with numpy in chunks; checking for a preceding `E8` byte in the same pass gives the direct callers.
  - The same test finds direct `call rel32` sites, and an absolute 8-byte scan of `.rdata` finds vtable slots holding a function.
- On Windows, reach a vtable's start from a slot hit in `.rdata` by walking back while the preceding qword points into an executable section.
- Match both reference forms. `lea` is `48/4C 8D <modrm> disp32`. A literal short enough for a `std::string` SSO buffer is loaded with `movups xmm0,[rip+disp32]` (`0F 10 05 ...`, no REX) and stored with `movups [reg],xmm0` (`0F 11 ...`); longer literals arrive in 16-byte `movups` chunks. The scanner regex is `[REX] <opcode> [\x05\x0d\x15\x1d\x25\x2d\x35\x3d] (disp32)`, the eight rip-relative ModRM bytes.
- The disp32 starts after the ModRM byte and any SIB byte. Take a displacement's width from ModRM, 4 for rip-relative or mod 2, 1 for mod 1: Capstone 5 reports `disp_size` 2 for a 66-prefixed instruction.
- Short localisation keys and enum or command names are built in the SSO buffer as `mov rcx,<8 ASCII bytes>` or `movabs` immediates, and the immediate bytes are the search key: `48 B9 'item.air'` in `GiveCommand::execute`'s `getI18n().get("item.air.name", ...)`. Search an aggregate literal, such as a 16-byte `CommandParameterData` constant, as `movabs` immediates (`48 B8 imm64`).
- Validate a scanner on the previous binary until it reproduces `scripts/dump_symbols.py` exactly, and confirm a "no reference" result with IDA xrefs once the database exists; trust the scanner's negative result after both. A scanner that matches `lea` alone, or folds the ModRM byte into the disp32, reports referenced strings (`%multiplayer.player.left`, `Resource Repository Async Group`, `Failed to resolve block "`) as unreferenced.

## The call index

- Build a direct-call graph of a nameless binary: scan `.text` for `E8`, compute `pos + 5 + rel32`, and keep the targets that are function starts (`.pdata` `BeginAddress`, Linux FDE), which removes the false `E8` bytes.
- Index `E9` rel32 too, so thunk-only reachability shows; thunks map one to one across builds.
- When idalib is unavailable for a build, a rip-relative and `E8` scan of the Windows binary plus the PDB publics finds the callers of a data global or a function. Validate the scan on a known global first; a caller with no public shows under the nearest public symbol.
- Cap call-closure walks at about 32 KB of code per function, and cache derived lists in place of capstone instruction objects: capstone detail costs 1-2 KB per instruction, and one giant function pulls gigabytes.

## Linux relocations and RTTI

- The Linux binary is a PIE: `.data.rel.ro` is mostly zero on disk, and the real pointers are `R_X86_64_RELATIVE` addends. Rebuild the section as the raw bytes overwritten by the addends. `lief`'s `Binary.relocations` is empty on the stripped Linux binary: parse `.rela.dyn` as 24-byte `(offset, info, addend)` records and keep those with `info & 0xffffffff == 8`.
- Read vtables from the rebuilt section: `offset_to_top` is unrelocated and delimits the sub-vtables, so addends alone lose the boundaries and raw bytes alone read zero pointers.
- Walk Itanium RTTI to a class's vtable by name: find the mangled name `_ZTS<len><Class>` in `.rodata` (nested names as `N...E`; `6Player`), find the `.data.rel.ro` qword pointing at it (the qword before that is the `type_info` object), and take each vtable as the run of code pointers after a slot equal to that `type_info` address.
- Search a `_ZTS` name by its trailing NUL and validate the candidate by the typeinfo object that points at it: linker string packing can put another string's tail right before the name.

## Comparing two builds

Read [references/compare-builds.md](references/compare-builds.md) to check whether a hotfix moved any offset or to check a table resolved by signature alone: RVA-delta bands, body comparison and the vtable-invariant sweep.
