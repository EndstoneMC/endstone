# Cutting a signature

## Choose the form

- Prefer, in order: a unique `E8` call site at least a third shorter than the prologue; a minimal unique prologue; anything long. Take a call site over an xmm-save prologue (`44 0F 29` runs; `explode` about 90 bytes against a 25-byte call site) whenever it is unique.
- A prologue signature fails loudly, as a miss, but register allocation, frame size and inlining change it almost every build. A call-site signature survives the target's changes and breaks when the caller changes, so one build can break a whole cluster, and a later build can add a same-idiom call of another function, which `dump_symbols.py` reports as `Ambiguous pattern` ([SKILL.md](../SKILL.md), step 1).
- Accept a call-site signature with several matches only when every match resolves to the target, as the Linux `registerCommand` entry's 3 matches call one function.
- Keep direct and data-global signatures unique, counting matches that resolve to one address as one: a data-global signature's extra matches load other globals, and the first match wins.
- Keep a prologue signature when the target is virtual or thunk-only (all `data` xrefs, or a lone tiny `0x5` or `0x34` thunk caller), when every call site is followed by a generic idiom (shared_ptr or NonOwnerPointer release chains, the security-cookie epilogue, a bare member load plus `cmp`), and when the shortest unique call site is longer than the prologue. A virtual's xrefs are mostly vtable data; its few code xrefs are devirtualised direct calls, such as a derived forwarder.
- Call sites also stay ambiguous within 32 bytes when every caller sits in one giant function (`addEnumValues`, called from the `CommandRegistry` constructor alone), when a `void` function has generic post-call setup (`registerAlias`, `registerCommand`), or when tail-call thunks alone reach the target, so every unique signature starts `E9`.
- Prefer an `E8` signature with concrete anchor bytes after the call (recognisable register or stack operations, distinctive opcodes), and anchors on ASCII string immediates or enum or command literals over register-dependent bytes. Cap a call-site signature at 32 bytes.
- Keep every signature clear of all-wildcard call chains (`E8 ???? E8 ???? E8 ????`), `E9`-then-`CC` thunk padding and `CC` padding running into the next prologue.
- Pin signatures on distinctive constants and wildcard frame sizes: a signature pinned on a frame immediate or an argument shuffle drifts onto a lookalike (`_validateLoginPacket` pinned on `FE FF FF FF` resolved to the wrong function).
- Re-cut a rip entry as a rip entry first, since its prologue changes every build; fall back to a prologue when no call site resolves, deleting `rip_relative` and `rip_offset`.
- Set `rip_offset` per `rules/symbols.md`; for a `movabs` string anchor it is `(call_addr - movabs_addr) + 1`. Whenever the signature changes, recompute `E8` address + 5 + rel32 and compare it with the entry's VA: a unique call site can sit on a sibling call.
- `extra` rewinds a function signature anchored inside the body when a near-identical function follows it (Linux `_ZNK9Dimension13forEachPlayer...`, `extra = -331`).
- Cut each platform's signature from that platform's target binary.

## With capstone

- Cut from the function's `.pdata` `BeginAddress` (Linux: FDE `initial_location`). Disassemble forward and wildcard the displacement and immediate bytes at the offsets capstone's `insn.encoding` reports (`disp_offset`, `imm_offset`, `imm_size`), taking a displacement's width from ModRM (`capstone`, Strings and references); keep every opcode and ModRM byte.
- Grow one instruction at a time until a whole-binary scan returns one match, strip trailing wildcards, re-scan, then add one instruction past the minimal unique point so the signature ends on fixed bytes. Check both: match count 1, and match RVA equal to the start.
- Expect 40-70 bytes on Windows; Linux six-push plus `sub rsp` prologues go unique in about 20-27 bytes. Register-save order changes across builds: registers get added, `rbp` moves to the front, xmm saves come and go.
- Refresh a signature by masking: take the prologue or anchored call site in both builds, `?`-mask the bytes that differ (immediates, rip or stack displacements, frame sizes) keeping the opcode skeleton, and extend until it matches each build once. This masked signature holds across the next build too.
- When an insertion changed the bytes (a new `push r12` = `41 54`, xmm spills, `83 EC imm8` widening to `81 EC imm32`, reordered setup), cut a fresh signature from the new build alone.
- Scan as `find_signature` in `scripts/dump_symbols.py` does: tokens to `\xNN` and `?` to `.`, `re.finditer` over the `.text` content with `DOTALL`, every match resolved and the first taken. Report the match count and require the single match on the function start. Validate the scanner as `capstone` Strings and references describes.

## In IDA

- On a named Windows database, `make_signature_for_function(<mangled name>, format:"ida")` returns `addr` and a single-`?` signature for a direct entry. Pass the mangled name, so `addr` checks it: `addr` equals `0x140000000 + <RVA in src/bedrock/symbols/windows.h>`; when it differs, the name resolved wrong or `windows.h` is stale, so find which first. Copy the signature verbatim with `relative = false`, `extra = 0` and no rip fields. On a nameless database it fails by mangled name.
- For a call-site entry, start from `xrefs_to(target_VA, limit:6)`, skip `type:"data"` xrefs (vtable slots) and callers whose `fn.size` is `0x5` or another tiny forwarder, then `make_signature([call-site addrs], max_length:16)`.
- Retry a non-unique site at `max_length:32`, the cap, then take more sites with a higher `xrefs_to` limit.
- Start from `xrefs_to` in place of `find_xref_signatures`: it makes a signature for every caller before returning and stalls on hot, virtual or factory targets (instant at about 16 callers; `top` and `max_length` limit the output alone).
- `make_signature*` and `find_xref_signatures` scan the whole binary and can hit the 60 s timeout (cold worker, big stack frames, hot targets): run about 4 at a time, big functions alone, and retry a timeout once.
- Building the signature by hand is instant: `get_bytes` at the call site, write the signature from those bytes, then `find_bytes`.
- Work one function, or about 4, at a time, and save the symbol config after each.
- Keep the signature of an entry that matches and passes step 3 of [SKILL.md](../SKILL.md).
- When a signature is wrong and you cannot locate the function in this pass, replace it with the sentinel `0B 50 1E 7E DE CE A5 ED`, so it fails loudly as `Pattern not found`; keep its recipe for locating it later.

## Hard call sites

When every call site stays ambiguous within 32 bytes, build one with `make_signature_for_range(start, end, wildcard_operands:true)`, which builds without requiring uniqueness, and check it with `find_bytes` and a `dump_symbols.py` run. In order:

1. Pre-call anchoring on distinctive argument setup (a `lea r8,[rip]` string argument, a `mov r9d,<enum imm>`, a register shuffle), found by decoding back to an instruction-aligned start (as for `knockback`).
2. A `movabs rax,"<name>"` string literal building a core enum or command name (`"GameMode"`, `"RValueParam"`), more durable than a prologue. Trace which call the string feeds: stack slots are reused, and it can feed a sibling's call.
3. A `forEach` or `function_ref` call: anchor on `lea rax,[invoke_fn]; mov [rbp+a],rax; lea rax,[ctx]` before the call and extend one instruction past it.
4. A forward capture-all of many call sites, when the matched idiom is specific to the target's call sites and the first `.text` match is a true caller. Check every match's call target with `find_bytes`: the call target is the one thing unique to a function's calls, and a position-independent signature cannot encode it, so the generic setup `lea rdx,[rbp]; lea r8,[rbp]; mov rcx,[rbp]; call` matches any such call.
5. The direct prologue as the last resort, deleting `rip_relative` and `rip_offset`.
