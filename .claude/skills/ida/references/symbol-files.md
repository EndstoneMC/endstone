# Symbol files

## Fetching the official symbols

- The official symbols are in EndstoneMC/bedrock-symbols. Install its CLI with `uv tool install git+ssh://git@github.com/EndstoneMC/bedrock-symbols.git` (Python 3.11 or newer).
- Fetch into the build folder, so the symbol file lands beside the binary. BDS takes the four-part build:
  - `bedrock-symbols fetch --product server --platform windows-x64 --version <a.b.c.d> --all -o win32_server_x64/<a.b.c.d>`
  - `bedrock-symbols fetch --product server --platform linux-x64 --version <a.b.c.d> --all -o linux_server_x64/<a.b.c.d>`
- Fetch the Android client with `bedrock-symbols fetch --product client --platform android-arm64 --distribution google --version <version> --module libminecraftpe.so -o android_arm64_v8a_google/<version>`, taking `<version>` as `bedrock-symbols list --releases --product client` prints it.
- A query matching several files exits 4 and lists them: narrow it with `--module`, `--format pdb|pe|elf` or `--arch`, or pass `--all`. `bedrock-symbols fetch --help` lists the other filters.
- When IDA has the file open on Windows, `fetch` exits 6 and keeps the old file: close the database first.

## Pairing a symbol file with its binary

- Pair every symbol file with its binary before using it: Linux by the GNU build ID (`llvm-readobj --notes`), Windows by the PE's CodeView (RSDS) GUID plus age.
- Use the PDB of the Windows binary's own build: a PDB from another build resolves moved symbols to their old RVAs.
- A BDS PDB has two ages: its info stream says 2, its DBI stream and the PE's RSDS record say 1. Match by the DBI age; `llvm-pdbutil dump -summary` prints the info-stream age, which looks like a mismatch.
- A BDS PDB ends its GUID with the 8 bytes `4C4C44205044422E` ("LLD PDB."), the mark of an lld-link PDB.
- In the PE's CodeView record, the basename `bedrock_server.pdb` carries the meaning; the rest of the path is a build-agent path.
- Read a multi-GB PDB's identity from its info and DBI streams alone.
- Check that a PDB carries type records by grepping it for a known member or enumerator name.

## Reading symbol files outside IDA

- The LLVM under the Visual Studio install, `VC/Tools/Llvm/x64/bin`, has `llvm-readobj` (`--elf-output-style=GNU` for readelf output), `llvm-nm`, `llvm-objdump`, `llvm-pdbutil` and `llvm-symbolizer`.
- Read DWARF through dwarf2cpp's LLVM, with the dwarf2cpp checkout's `.venv/Scripts/python.exe -I` and `from dwarf2cpp._dwarf import DWARFContext`, or through pyelftools, which inflates zlib itself: every `.debug_*` section of the `.debug` and the Android `.so` is zlib-compressed (`SHF_COMPRESSED`), and the Visual Studio LLVM fails with `failed to decompress '.debug_info', LLVM was not built with LLVM_ENABLE_ZLIB`.
- A compressed section's real size is in the 24-byte `Elf64_Chdr` at the section offset (`ch_type` 1 is zlib, `ch_size` the uncompressed bytes); `llvm-readobj -S` shows the stored size and the `C` flag.
- To scan a whole DWARF file through LLVM, walk each compile unit's (CU's) top-level children and recurse into `DW_TAG_namespace` alone (Android in 50 s, Linux in 9 s); re-parse the CUs you need with pyelftools, `ELFFile.get_dwarf_info().get_CU_at(offset)`.
- To find a type in the Android DWARF, prefilter CUs for the 4-byte `.debug_str` offset of the type's NUL-terminated name, then parse those CUs alone.
- pyelftools 0.33 keeps every parsed unit and DIE: after each CU run `cu._dielist.clear(); cu._diemap.clear(); d._cu_cache.clear(); d._cu_offsets_map.clear()`. With the clearing a full scan of the Linux `.debug` takes 464 s at about 1.4 GB; without it, memory reaches 24 GB within minutes.
- pyelftools resolves a DWARF 5 `DW_FORM_rnglistx` to its `.debug_rnglists` offset: pass the value as is to `range_lists().get_range_list_at_offset(value, cu=cu)`. Skip CUs that raise `ELFParseError`; they have no ranges.
- When the DWARF version is below 5 (Android), subtract 1 from line-table file and directory indices: they are 1-based, with 0 for the CU's own directory.
- Read PDB types with `llvm-pdbutil dump`, which reads a 3 GB PDB in seconds: `-summary`, `-streams`, `-type-stats`, `-id-stats`, `-udt-stats`, `-publics`, `-globals`, `-modules`, `-symbols -modi=N`, `-l -modi=N`; a full `dump -types` takes about 2 minutes. DbgHelp resolves the name, then fails every type query, and takes minutes to load a 2 GB PDB.
- Dump PDB publics with `pdbtool --quiet dump <pdb> psi`, about 25 s; install it with `cargo install pdbtool`.
- PowerShell `>` writes UTF-16, which ASCII patterns miss: capture a dump through a script subprocess or `iconv -f UTF-16 -t UTF-8`.
- To tell a class from a struct with no PDB-capable tool, read the `V` (class) or `U` (struct) letter in the PDB publics.
- Read class layouts from a PDB or the Android DWARF with `abi` `references/layout/size-and-offsets.md`, A class's size, With the symbols.

## Names with no public

- These have no Windows public and stay on their signature under `--pdb`: some function-local statics (`getI18n::result`), lambdas, some data, some overloads (`ItemStackBase::init(int,int,int,bool)`), ICF-folded names, inline-only constructors (the non-copy `CommandParameterData` constructors) and some private helpers (one in `CommandRegistry`).
- Other function-local statics have a public: `EnchantmentRegistry::instanceMutable::me`.
- A function can have a public in one PDB and a module procedure record alone in the next (`ChunkBuildOrderPolicy::updateInfluences`). The PDB's module procedure records name module-local functions by their demangled names (`Actor::Actor`).

## Making a missing bedrock-headers branch

bedrock-headers has one `android/r<NN>_u<N>` branch per update line (`abi` `references/headers.md`). When the line has none and the Android `libminecraftpe.so` has arrived:

1. In the bedrock-headers checkout, `git switch --orphan android/r<NN>_u<N>`, since every branch starts from its own parentless commit.
2. Run dwarf2cpp on the `libminecraftpe.so` in its build folder, writing into the checkout root: `dwarf2cpp <libminecraftpe.so> --base-dir D:/a/_work/1/s -o <bedrock-headers checkout>`, or `uvx dwarf2cpp` with the same arguments. `--base-dir` is the source root the Android `.so` was compiled from, the prefix of the DWARF's file paths, as the dwarf2cpp README gives it: dwarf2cpp writes the files relative to it.
3. `git add -A` and commit with the subject `Headers for <X.Y.Z> (Android arm64-v8a)` and a body naming the dwarf2cpp that generated the branch: its commit, `git -C <dwarf2cpp checkout> rev-parse --short HEAD`, or the release `uvx` ran.
4. Diff against the previous line with the two-argument form, `git diff origin/android/r<prev> android/r<new>`, and read it as `abi` `references/headers.md` "A header diff between two versions" says.
5. Build both sides of that diff with the same dwarf2cpp. When the previous branch's commit body names another one, regenerate the previous line from its own `libminecraftpe.so` into a local orphan branch and diff against that, so the diff shows BDS changes alone.
6. Keep the branch local until the user asks you to push it, as `CLAUDE.md` keeps the headers under NDA.
