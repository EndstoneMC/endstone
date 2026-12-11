# Building a database

## Before the launch

1. Find `idat.exe` with `shopt -s nullglob; printf '%s\n' "/c/Program Files/"IDA*/idat.exe "/c/Program Files (x86)/"IDA*/idat.exe "$HOME/AppData/Local/Programs/"IDA*/idat.exe | sort -uV` plus `command -v idat`. With one hit, use it; with none or several, ask the user which to use. Quote that path in every later command. IDA 9+ has one `idat.exe` for both bitnesses, writing `.i64`; `ida.exe` is the GUI.
2. For a named database, put the symbol file beside the binary: `bedrock_server.pdb` beside `bedrock_server.exe`, and `bedrock_server.debug`, the name the Linux binary's `.gnu_debuglink` gives, beside `bedrock_server`. IDA finds the PDB at `<exe dir>/<pdb basename>`, and the `.debug` at `<dir>/<debuglink>`, `<dir>/.debug/<debuglink>`, `/usr/lib/debug/<dir>/<debuglink>` or `/usr/lib/debug/.build-id/<aa>/<rest>.debug`.
3. Keep symbol files in their build folder, outside the Endstone repository, as `CLAUDE.md` requires of PDB type records.
4. Before building the named database of a build that already has a nameless one, move the nameless `.i64` and its `idat.log` into `nameless/` in the build folder: `-c` deletes the existing database, and `idat.log` appends across runs.
5. Check that IDA picks up the symbol file: `S=$(mktemp -d); printf 'import ida_pro\nida_pro.qexit(0)\n' > $S/exit.py; idat -A -c -o$S/x.i64 -L$S/ida.log -S$S/exit.py <dir>/bedrock_server.exe; grep '^PDB' $S/ida.log`, or grep `DWARF:` for the Linux binary.
6. When no `.pdb` sits beside the Windows binary, add `-Opdb:off`, which also makes IDA skip a local PDB: `pdbs=("<DIR>"/*.pdb); PDBOFF="-Opdb:off"; [ ${#pdbs[@]} -gt 0 ] && PDBOFF=""`.

## The launch

- Launch one background job per platform from the repository root. `-A` runs without dialogs, `-c` creates a fresh database and deletes an existing one, `-L` writes the log, `-S` runs `make_idb.py`, which waits for the analysis, saves and exits. The result is `<BIN>.i64`.

  ```bash
  "<IDAT>" -A -c [-Opdb:off] -L"<DIR>/idat.log" -S".claude/skills/ida/scripts/make_idb.py" "<BIN>"
  ```

- Run one `idat` per database path. When `idat -c` fails to delete the old database, an idalib session holds it: close or unbind that session first.
- Expect hours of analysis per binary of a few hundred MB, and a `.i64` of a few GB to about 10 GB plus a few GB of unpacked `.id0`, `.id1`, ... while it runs, with the binary in memory. A named database is larger than a nameless one: about 1.5 times on Windows and 3 times on Linux.
- With the RAM and disk for both, build both databases in parallel; otherwise build Linux after Windows. Report the expected time before starting.
- Never pause a background `idat` with SIGSTOP: Claude Code's background-task runner then reports it exited and reaps its process group, losing hours of analysis. Work in another database meanwhile.

## While it runs

- When `idat` sits near 0% CPU and `idat.log` ends at a PDB prompt, the launch is waiting on a hidden "browse for the pdb file on disk?" dialog: kill it and relaunch with `-Opdb:off`.
- To check progress, sample each `idat` PID's `TotalProcessorTime` 8 s apart: a running analysis adds about 8 s, one full core; near zero is a stall such as the PDB prompt.
- Read `idat.log` from its last `Loading file` header, since it appends across reruns. Phases read `Reading ... directory` and `Parsing .pdata ...`, and Linux soon reaches `[make_idb] load complete; waiting for auto-analysis...`.
- Judge progress by CPU and the log: the `.id1` size changes on save, when IDA flushes its memory-mapped b-tree.
- With the symbols, IDA logs on Windows `PDB: loading ...\bedrock_server.pdb`, `PDB: loaded <N> types` and `total <N> symbols loaded`, and on Linux `Found companion file ...bedrock_server.debug` and `DWARF: Functions: <N> symbols applied`. Without them, Linux logs `Looking for GNU DWARF file at ...bedrock_server.debug... no.` and Windows `Parsing .pdata and creating <N> functions`.
- These log lines are harmless: `Syntax error near: <END>` around import or `ws2_32` types; `IDAPython: version mismatch between pinned libpython (3.11) and virtual environment (3.13) ... Falling back to 3.11` with the repository's `.venv` active; on a DWARF 5 `.debug`, thousands of `DWARF: unknown rangelistptr form=35` and `FAILED[...]` type lines, after which the analysis finishes and saves.

## When it ends

- A database is done when `idat` exited 0, `idat.log` ends `[make_idb] saved; exiting.` and `bedrock_server[.exe].i64` exists; leftover `.id*` files are fine. Open it in idalib after that.
- Report both `.i64` paths and sizes.
- On a non-zero exit, or a log that stops mid-phase, report the log tail and ask the user before rerunning.
- To resume a database, drop `-c` and pass the `.i64` in place of the binary.
