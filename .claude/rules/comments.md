# Comments

## Writing or touching a comment

- Write a comment only when the user asks for one, in new code and in code you touch; API docs follow `rules/api-docs.md`. When code seems to need a comment, rename or restructure the code instead.
- When your change makes an existing comment wrong, correct or delete it; leave the others as they are.
- Put reasoning, evidence and format decoding on the commit's Linear issue; a comment states only what the code cannot.
- A requested comment is one short plain clause, as dense as the surrounding or original code; a port stays as terse as its upstream. It names concrete things: a player, a console, a rented server.
- Write no parenthetical asides, `(e.g. ...)`, semicolon-joined clauses, trailing comments that explain the line, multi-line rationale, design narration, naming-convention comments, `BDS: <Type>` comments or `// +<offset>` field comments.
- Before trusting or keeping an existing `// +<offset>` comment in `src/bedrock`, check it against the binary: such a comment can stay stale for several BDS versions.
- Delete a comment block together with the dead code it describes, including the blank line above it.
- A comment in `endstone/config/endstone.default.toml` and similar config files says what the setting does; Conan recipes and CMake files stay comment-free.

## Markers in `src/bedrock`

- An invented name carries `// TODO(fixme): check the name` on the line above it.
- Mark only an Endstone-invented or Endstone-modified declaration with `// Endstone`, adding the change after a colon when there is one: trailing on its line, as `public:  // Endstone: protected -> public`, or as `// Endstone begins` and `// Endstone ends` around a block.
- An overload BDS inlined, which Endstone defines inline, carries `// Endstone: defined inline, BDS has no symbol for this overload` on the line above it.
- A truncated struct carries `// ...` where the omitted trailing members would be.
