# Checking entries against the symbols

The symbols arrive in EndstoneMC/bedrock-symbols (`ida`, What each artifact gives and when it arrives); fetch and pair them as `ida` `references/symbol-files.md` describes.

## Windows

- Run the `--pdb` command of `rules/symbols.md` "Regenerating the symbol tables" on Windows, since it reads the PDB through DbgHelp. It loads the `bedrock_server.exe` beside the PDB, or extracts the Windows binary of the symbol config's `version`.
- Read the log: a name with one address resolves by name (`Found symbol:`); an overload with no public logs `Ambiguous symbol with no public record: ... -- leaving for byte-pattern fallback`; the rest fall back to their signatures (`Byte-pattern fallback for N symbol(s)`, `Found signature (fallback):`).
- Keep the PDB's original file name beside the matching Windows binary, and check that `Found symbol:` lines outnumber the fallback lines: DbgHelp opens the PDB that the PE's CodeView record names, in the PDB's folder with `SYMOPT_EXACT_SYMBOLS`, so a renamed PDB or a GUID or age mismatch loads nothing and every entry falls back with no error.
- Keep the Windows binary and PDB of one build in its build folder, and check that the PDB's build equals the symbol config's `version`: `--pdb` resolves against whatever Windows binary sits beside the PDB and stamps the symbol table with the config `version` regardless.
- Compare the `--pdb` RVAs with the signature run's, and fix every entry where they differ.
- Under `--pdb` a key naming a real function resolves to that function, ignoring `extra` and the signature, so an arbitrary key whose signature targets something else (a lambda) resolves to the named function instead: rename such keys to their real target once the symbols show it.
- With a PDB older than the Windows binary (`ida` `references/symbol-files.md`, Pairing a symbol file with its binary), make the one hand edit `rules/symbols.md` "Regenerating the symbol tables" allows, since a `--pdb` run on that PDB returns old RVAs and undoes re-cuts. A Windows-only change leaves the Linux entry resolving: cross-check the function there.
- A Windows fallback hit for an ordinary named function means the PDB no longer has that name: the function was split, renamed or inlined, and the old signature can land on the replacement (`_loadMapData` bound to `_deserializeMapData`). Find what replaced it and bind that ([inlined-and-folded.md](inlined-and-folded.md)).
- Names with no PDB public stay on their signature (`ida` `references/symbol-files.md`, Names with no public).
- Confirm a mangled name and its body together: the mangled name against the PDB, the body against the signature's single `.text` hit, such as the argument registers in use, sret plus two arguments, or a 62-way jump table keyed on a `BlockType` byte.

## Linux

- Name-verify every Linux entry by reading the `.debug` `.symtab` symbol at the resolved address and its `st_size`: the `.symtab` names every defined function at exact addresses for the matching build ID.
- Locals carry LTO suffixes (`_ZZ7getI18nvE6result.llvm.4011187325883096242`).
- Linux aliases the Itanium C1 and C2 constructors at one address, so a C2 (base-object) constructor key can resolve to the address of the only C1 symbol.

## Every entry

- Copy keys from the PDB publics or the `.symtab` ([function.md](function.md), With the symbols).
- Rewrite each recipe's last step as `rules/symbols.md` "Writing the recipe" describes, and re-anchor recipes that started from RTTI names as [SKILL.md](../SKILL.md) step 6 says.
