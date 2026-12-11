---
paths:
  - "scripts/configs/**"
  - "scripts/dump_symbols.py"
  - "src/bedrock/symbol.h"
  - "src/bedrock/symbols/**"
---

# Symbol entries

## Writing an entry

- `BEDROCK_CALL(fp, ...)` and `BEDROCK_CTOR(type, ...)` look up the `__FUNCDNAME__` of the enclosing Endstone definition. `BEDROCK_VAR(type, "key")` looks up a string key.
- `get_symbol` is `consteval`, so a key missing from the symbol table fails the compile where it is named (clang: `call to consteval function ... is not a constant expression`; MSVC: `C7595`).

| Top-level key | Value | Read by |
| --- | --- | --- |
| `version` | the three-part version the patterns were cut against (`"1.26.70"`) | `scripts/dump_symbols.py` (the dumper), to download that version's zip, and the symbol table's first line |
| `platform` | `"windows"` or `"linux"` | the dumper, to pick the binary |
| `executable` | `"bedrock_server.exe"` or `"bedrock_server"` | `--pdb`, to find the exe beside the PDB |
| `filename` | `"bedrock_server"` | unused |

- Each `[[signatures]]` table has `name`, `pattern`, `relative`, `extra` and optional `offsets`, `rip_relative`, `rip_offset`. Put notes in `#` comments: any other key aborts the whole run with a `TypeError`.
- Keep configs ASCII: the dumper opens them in the locale encoding, cp1252 on Windows.
- The dumper applies the fields in this order:
  1. `pattern`, space-separated hex with `?` for one wildcard byte, becomes a regex over the `.text` section; the first match is taken.
  2. `offsets` follows a pointer chain, reading a little-endian u32 at `addr + o` per step.
  3. `rip_relative` reads the signed disp32 at `match + rip_offset` and resolves `addr + rip_offset + disp + 4`.
  4. `extra` is added: positive to land inside an instruction (`cache_cap`, `extra = 6`), negative to step back (`MinecraftWorkerPool::ASYNC`, `extra = -16`).
  5. `relative = false`, set on every entry, adds the `.text` virtual address, giving an RVA (on the PIE ELF, the address from load base 0).
- `rip_offset` is the distance from the pattern start to the disp32. Recompute it whenever the pattern changes. When a pattern becomes a prologue, delete `rip_relative` and `rip_offset`.

| Pattern starts with | `rip_offset` |
| --- | --- |
| `E8` or `E9` | 1 |
| `FF 15` | 2 |
| REX + opcode + ModRM (`48 8D 05/0D`, `4C 8D 05/0D`, `48 8B 05/0D/1D`, `4C 8B 05/0D`, `48 89 05/0D`, `48 8D 3D`, `48 39 0D`) | 3 |
| a pre-call anchor (`lea r8,[rip]`, `mov r9d,<imm>`) | the call's address minus the pattern start, plus 1 |

| Comment right above `pattern =` | Entry kind |
| --- | --- |
| `# function prologue` | `extra = 0` and no `rip_relative`; the match is the function start |
| `# function prologue (<reason>)` | the same, saying why the pattern is longer, such as `(grown to unique)` or `(unique; the call site is longer)` |
| `# call site in <Caller> (unique)` | an `E8` entry that resolves its callee |
| `# rip-relative load in <Caller>` | a data global |

## Choosing the key

- Both configs describe the same targets: MSVC `?...` names in `windows.toml`, Itanium `_Z...` names in `linux.toml`, and one plain `Class::member` key on both for a data global or byte-patch site, read with `BEDROCK_VAR` (`BlockState::StateListNode::mHead`, `MinecraftWorkerPool::ASYNC`, `DBChunkStorage::_hasChunk::cache_cap`). When one platform inlines a target, key its caller there once that binary's symbol table confirms the inlining: the Linux `.symtab` has no `BedrockLog::LogDetails::_log`, so `windows.toml` hooks `?_log@LogDetails@BedrockLog@@AEAAXW4LogAreaID@@IV?$basic_string_view@DU?$char_traits@D@std@@@std@@HHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@5@@Z` and `linux.toml` hooks `_ZN10BedrockLog10LogDetails7log_fmtE9LogAreaIDjNSt3__117basic_string_viewIcNS2_11char_traitsIcEEEEiiN3fmt3v1117basic_string_viewIcEENS8_17basic_format_argsINS8_7contextEEE`, the `log_fmt` that inlines it.
- `name` equals the `__FUNCDNAME__` of Endstone's declaration: write the declaration first (`rules/bedrock.md`), then set `name` to its mangling. A change of `const`, of `class` against `struct` on a forward declaration, of access, of static against member, or of a parameter type changes the key while the offset stays; fix the declaration and both names together.
- Use the target's real mangled name, confirmed from the PDB, the `.symtab` or the compiled declaration: `--pdb` matches the undecorated name and picks among overloads by the mangled one, and grep finds it.
- For a target with no name of its own (a lambda body, a compiler thunk, an anonymous-namespace function), use an arbitrary unique key and name the real target in the recipe: `?executeWorldInteraction@InventoryTransaction@@...` hooks the `$_5` lambda of `InventoryTransaction::getExecuteFunction`.
- A key spliced from another function's `__FUNCDNAME__` needs its back-references renumbered: MSVC counts them from the start of each name, so a copy constructor's `const T &` is `AEBV0@` where its factory's is `AEBV1@`.
- After re-cutting entries, check each hooked entry's exact mangled string against the PDB publics: `--pdb` matches by undecorated name, so a wrong key can still resolve.
- Read a mangling back from the compiled declaration with `llvm-nm`: compile it with `clang-cl /c` for MSVC or `clang++ --target=x86_64-unknown-linux-gnu` for Itanium. On Linux, compile an MSVC mangling with `clang++ --target=x86_64-pc-windows-msvc -nostdinc` over stub std templates and read it with `llvm-nm-22`.
- Linux keys use libc++'s `NSt3__1`: replace `__ndk1` with `__1` in names read off the Android `.so`.

## Writing the recipe

- Every entry in both configs has a numbered locate recipe in the `#` block above it, as plain `# 1.`, `# 2.` steps that cite the version on the file's `version =` line and anchor on bytes, strings or calls:
  - Step 1 names the anchor by its exact bytes, trailing `00` included, with its decoded text (`"63 6F 6E 64 69 74 69 6F 6E 61 6C 5F 62 69 74 00" = "conditional_bit\0"`) and how you checked it is unique.
  - Each later step names the call site it follows.
  - A drift you expect gets its own step.
  - The last step checks identity independently, naming the target's byte-identical siblings when it has any: against the previous named database until the symbols exist for the version, then as an `identity:` step naming the PDB public or function symbol at the resolved Windows RVA and the `.symtab` symbol at the Linux address. Then delete the steps that served only a build without names (shape matching, RTTI anchors on a build without RTTI).

## Regenerating the symbol tables

- Run `uv run --script scripts/dump_symbols.py` for both configs, or `uv run --script scripts/dump_symbols.py scripts/configs/<platform>.toml` for one; paths resolve from the script's location. `uv run --script scripts/dump_symbols.py scripts/configs/windows.toml --pdb <dir>/bedrock_server.pdb` resolves the Windows config by name (`signatures` `references/with-the-symbols.md` "Windows"). Given the Linux config, `--pdb` logs `--pdb applies only to a windows config` and scans by signature.
- A miss is left out of the symbol table, so a run with misses writes a smaller table; read the run's log with `signatures` "1. Read the dumper's warnings".
- Every change to `src/bedrock/symbols/*.h` comes from the dumper, with its `configs/*.toml` change; resolve a merge conflict in a symbol table, the array-size line included, by rerunning the dumper after the merge.
- The one hand edit: when the PDB is older than the exe, hand-patch the one verified offset into the symbol table and update the pattern so the next regeneration reproduces it.
- To compile a port before every entry resolves, comment out `if offset == 0: continue` in `write_symbols_header` so zeros land in the symbol table, and restore it before committing: a committed zero hides a missing symbol until runtime.

## Adding and deleting entries

- Every entry resolves on the target build: resolve a missing symbol and keep its use. A bump re-cuts or deletes entries; a new entry comes with a feature, through the ladder in `rules/hooks.md`.
- Delete an entry when its last consumer is gone (a live hook, a `BEDROCK_CALL` in a `src/bedrock` definition, a `BEDROCK_VAR`), together with that `BEDROCK_CALL` definition, keeping the declaration. A hook is live when its detour is in the runtime library's export table (`rules/hooks.md`). Search for uses through `BEDROCK_CTOR` and member pointers too.
- After merging `vX.Y` into `develop`, diff the configs against the first parent and drop the entries `develop` had deleted.

To read a dumper warning, locate a function or data global, or cut, replay and record an entry, invoke `signatures`.
