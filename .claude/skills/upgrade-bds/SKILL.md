---
name: upgrade-bds
description: Moves Endstone to a new Bedrock Dedicated Server version - downloads both binaries, ports the symbol config entries and src/bedrock to the new ABI, proves the port on a live server and checks it against the official symbols and headers. Use when asked to bump BDS, add support for BDS X.Y.Z, port a new BDS release or hotfix, check a port against late symbols or headers, or resume a partial bump branch.
---

# Upgrade BDS

Read `rules/symbols.md`, `rules/bedrock.md` and `rules/hooks.md` first.

## Pick the path

- New line: stages 0 to 11. Preview: stage 0.
- Hotfix: stage 1, steps 3.1 to 3.4, 3.8 and 3.10, then stages 5 to 7. If step 3.4 finds a change, run stages 2 to 4 in full: a hotfix can change a class size, a wire detail, the network protocol version, an enum or the function a loose pattern matches.
- No RTTI, when the Linux binary has no `_ZTS` names for game classes: run steps 3.6 and 3.7 in stage 4, since a vtable is reached only through a located constructor. Re-anchor each recipe that starts from a `_ZTS` name (`signatures` "6. Write the recipe").
- Symbols on day 0: build named databases in stage 2, add `--pdb` to step 3.2, take stage 4's declarations from the headers, and run stages 9 and 10 within stages 3 and 4.
- Resumed branch: treat every earlier step as unfinished, since a partial commit can leave `.cpp` files on the old shape. Ask the user to run `test` now or defer it, rerun `dump_symbols.py`, merge `vX.Y` in and merge the configs three ways.

## 0. During the previews (optional)

1. When protocol-docs has a preview branch for the next line, diff it against the supported line's branch: `abi` `references/packet/wire.md` "What changed on the wire".
2. List bedrock-dumper's version gates with `grep -rn BEDROCK_VERSION src` in the bedrock-dumper checkout beside the repository. Each gate's commit body gives a Linux declaration change and its measurement: port it to both platforms. A gate names the first build with the change, so a stable build carries every change gated on its line's previews.
3. If the next line's previews break bedrock-dumper, protocol-docs has no branch for them: start at stage 1 on day 0.

## 1. Download both binaries (day 0)

1. Check out the branch `rules/git.md` "Branches and merges" gives a BDS bump.
2. Set `version = "<X.Y.Z>"` in `scripts/configs/windows.toml` and `scripts/configs/linux.toml`; `fetch_bds.py` and `dump_symbols.py` read it.
3. Run `uv run --script scripts/fetch_bds.py --platform windows`, then `--platform linux` (`ida` "Fetching a build").

## 2. Start both databases (day 0, hours)

1. Start a nameless database per platform: `ida` `references/build-database.md`. Only stage 4 needs them.

## 3. Meanwhile, on the raw binaries (day 0)

Work with `capstone` and the named database, in the "With capstone" section of each reference below; `capstone` "What capstone settles and what waits for IDA" says what waits for stage 4. Start porting `src/bedrock` now, since vtable and layout work is most of a bump. Port one class at a time and compile its header's translation unit (`rules/bedrock.md` "Adding a header") before the next, so each size-assert failure points to one edit.

1. Bump `MajorVersion`, `MinorVersion` and `PatchVersion` in `src/bedrock/shared_constants.h` and the `minecraft-vNN.NN_(Bedrock)` badge in `README.md`. The stubs regenerate `__minecraft_version__` in `endstone/__init__.pyi`, step 3.2 rewrites the symbol tables' first line, and `/release` checks Endstone's version in `include/CMakeLists.txt`.
2. Run `uv run --script scripts/dump_symbols.py scripts/configs/windows.toml`, then `scripts/configs/linux.toml`, and read every warning with `signatures` "1. Read the dumper's warnings".
3. Read the network protocol version and set `NetworkProtocolVersion` in `shared_constants.h`: `abi` `references/packet/wire.md` "The network protocol version".
4. If a hotfix, compare the two builds: `capstone` `references/compare-builds.md`. If it clears the build, run steps 3.8 and 3.10 and go to stage 5.
5. Re-cut every stale entry that has a string, a constant or an already located caller, one entry at a time: `signatures` "2. Locate", "4. Cut" and "6. Write the recipe". Diff each re-cut prologue's argument marshalling: `abi` `references/parameters/changes.md` "A declaration that changed behind its name".
6. If the Linux binary has RTTI, diff the vtable of every `src/bedrock` class that declares a virtual: `abi` `references/vtable/find-and-diff.md` "What changed in a vtable between two builds".
7. Sweep `sizeof` of every asserted class and diff the constructor and destructor stores of each class whose size changed: `abi` `references/layout/size-and-offsets.md`.
8. Map the protocol-docs diff onto the packets and enums Endstone declares: `abi` `references/packet/wire.md` "What changed on the wire" and `references/enum.md` "Enumerator values and order". If the branch README's `Minecraft Version` does not name the new build after bedrock-dumper's daily `Dump` run (18:30 UTC), ask the user to run `gh workflow run dump.yml --repo EndstoneMC/bedrock-dumper -f version=X.Y.Z.W -f channel=stable`, which publishes to public repositories.
9. If step 3.3 changed the network protocol version, add it to the bedrock-protocol checkout by its `.claude/rules/protocol/workflow.md` "Adding a protocol version"; EndstoneMC/endweave pins a bedrock-protocol release, so the renumber is a breaking change there. Decide whether to keep accepting the previous protocol. To keep it, rewrite the declared version in `_receivePacket`, before `LoginPacket::_read` discards a connection request whose version differs from the server's: a rewrite at the dispatcher leaves old clients hanging.
10. Run the checks in [references/re-check.md](references/re-check.md) "With capstone".

## 4. When the databases are done (day 0 to 1)

Work in the "In IDA" section of each reference below.

1. Once a platform's `idat` has exited (`ida` `references/build-database.md` "When it ends"), switch that platform's work to IDA: open the named database and the new one as separate sessions (`ida` "Opening a database", or `ida` `references/recover-database.md` when one fails to open). Keep `capstone` only for the platform still building and for whole-binary sweeps: the per-class vtable diff and section-wide counts.
2. Locate each string-less function: `signatures` `references/function.md`.
3. Decompile every located function, the stage-3 re-cuts included, to confirm it, and write each new recipe: `signatures` "3. Confirm" and "6. Write the recipe".
4. Settle each change with `abi`:
   - vtable boundaries: `references/vtable/find-and-diff.md` "What changed in a vtable between two builds";
   - changed parameters and return shapes: `references/parameters/changes.md`;
   - packet bodies: `references/packet/payload.md` "A packet's payload layout";
   - event variants: `references/event-variant.md` "A gameplay event variant".
5. When the bump changes a hooked function's parameters or return type, port the hook before the release: a disabled hook drops its feature.
6. Grep `TODO(fixme)`: every invented name carries it (`rules/bedrock.md` "When a name is unknown").
7. Rerun `dump_symbols.py` for both configs until each prints `N/N items successful` with no `Ambiguous pattern` and no `not divisible by 8` on a function entry. To compile before every entry resolves, use the temporary dumper change in `rules/symbols.md` "Regenerating the symbol tables".
8. Run the checks in [references/re-check.md](references/re-check.md) "In IDA".

## 5. Build, start and stop the server (day 0 to 1)

1. Ask the user to run `test` "Build and offline checks" and "Before a release: the full suite" now or defer it.
2. When `hook::install()` throws at startup, fix the hook as `rules/hooks.md` "Declaring and binding a hook" says.
3. On a crash, find the cause with `abi` "Read the crash first", then return to stage 3 or 4.
4. If the startup log shows a line that starts `Unexpected`, fix the item in [references/re-check.md](references/re-check.md) that names it.

## 6. Join with a client (day 0 to 1)

1. Ask the user to run `test` "Join and test" on Windows and Linux now or defer it.
2. On a crash or hang during the join, find the cause with `abi` "Read the crash first", then return to stage 3 or 4.

## 7. Prune, commit, release and merge forward

1. Delete the entries with no consumer left (`rules/symbols.md` "Adding and deleting entries").
2. Draft the `### Added` line for the `docs(changelog):` commit after the bump merges (`rules/changelog.md`). When the user asks, commit the bump and land it on `vX.Y` as `rules/git.md` says.
3. Ask the user to release the port with `/release` once every gate in `release` "Steps" passes, the bedrock-server-data metadata check included.
4. After the release, merge `vX.Y` forward into `develop` as `rules/git.md` says, and settle the configs and symbol tables as `rules/symbols.md` "Regenerating the symbol tables" and "Adding and deleting entries" say. Re-cut the entries only `develop` has with `signatures`: a pattern cut on the older build can resolve to the wrong function with no warning.

## 8. Fetch the symbols (day 0 to 9, new lines only)

Run stages 8 to 11 in their own commits, on the branch `rules/git.md` "Branches and merges" gives them.

1. Fetch the symbols and pair each file with its binary: `ida` `references/symbol-files.md` "Fetching the official symbols" and "Pairing a symbol file with its binary".
2. Rebuild the named databases in the background: `ida` `references/build-database.md`.

## 9. Check the port against the symbols

Work in the "With the symbols" section of each reference below, and run the checks in [references/re-check.md](references/re-check.md) "With the symbols".

1. Run the `--pdb` command in `rules/symbols.md` "Regenerating the symbol tables", and settle each difference from the pattern run with `signatures` `references/with-the-symbols.md` "Windows".
2. Check each Linux address against the `.debug` `.symtab`: `signatures` `references/with-the-symbols.md` "Linux".
3. Diff the Windows keys against the PDB publics to find return-type changes: `abi` `references/parameters/changes.md` "Mangling that hides or fakes a change".
4. Give every recipe its `identity:` step and delete the steps that serve only a build without names (`rules/symbols.md` "Writing the recipe").
5. Replace every placeholder and `TODO(fixme)` name with what the symbols give (`rules/bedrock.md` "When a name is unknown"), through the `abi` reference for each kind.
6. Diff every reimplemented body in `src/bedrock` against its named decompile and fix what differs (`rules/bedrock.md` "Reimplementing a body").

## 10. Check the port against the headers

Work in the "With the headers" section of each reference; the headers arrive with the symbols.

1. If bedrock-headers has no `android/r<NN>_u<N>` branch for the line, make it: `ida` `references/symbol-files.md` "Making a missing bedrock-headers branch". Push it when the user asks.
2. Read `abi` `references/headers.md`, then diff the two versions' branches in bedrock-headers as its "A header diff between two versions" says. Check every declaration the port guessed and fix what differs, in batches with disjoint files, and review each batch read-only before it is committed.

## 11. Prove the check and ship it

1. Repeat stages 5 and 6, ship the check in the next patch release, and fix each recipe or knowledge file the check proved wrong.

## Report

- One row per symbol config entry: name, address per platform, kept, re-cut or unfound, and the evidence, citing mangled names and addresses only (CLAUDE.md).
- One row per `src/bedrock` edit with its source: header path, PDB record or binary address.
- For an ABI-free bump, the expected changed files: `README.md`, `endstone/__init__.pyi`, both configs, `shared_constants.h` and both symbol tables.
- What remains unverified, deviations from this order, and each recipe or knowledge file changed.
