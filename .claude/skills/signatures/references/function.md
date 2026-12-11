# Finding a function

Anchors in order of preference: a direct string; a string-locatable neighbour; a magic constant; a packet vtable reached through its name; a vtable slot map (`abi` `references/vtable/find-and-diff.md`); a data global through its initializer ([data.md](data.md)).

## With capstone

Run these on day 0 while the databases build, and confirm every candidate in IDA once its database exists. The scan mechanics are in `capstone`.

1. A function owning a unique string: find the string in the new binary, scan for rip references in the `lea` and the SSO `movups` forms, and map each hit to its `.pdata` or FDE function.
   - Judge the string first. Usable: self-naming validation labels (`"3 Player teleportTo"`, `"1 startSleepInBed"`), specific content log or error messages (`"No block descriptor to resolve during deferred resolution"`), command or translation keys (`commands.setmaxplayers.success.lowerbound`), NBT, DB or registry keys.
   - Skip boilerplate that hundreds of functions reference: `"Accessing a null NonOwnerPointer"`, the `D:\a\_work\1\s\...` source paths, `"%s"`, `"\n"` and `BinaryStream::writeString` field labels such as `"Data"`. A high `string_ref_count` is often all such boilerplate.
   - Search an exact key NUL-terminated: `"scoreboard\0"` is unique, while bare `scoreboard` also hits `scoreboardId` and `commands.scoreboard.players`.
   - BDS log anchors are fmt-style `{}` strings, with some older printf-style (`%s`) ones left: search the form the binary holds.
   - The anchor has to resolve to the target, not be unique binary-wide: a first match landing in the right function is enough.
   - When the build carries `T *Bedrock::NonOwnerPointer<X>::_get() const [T = X]` assert literals, a rare `X` names what the function dereferences, verbatim on both platforms.
2. A function next to a string-locatable neighbour: locate the neighbour by its string and follow the call through the `E8` call index.
   - Caller-set intersection finds a string-poor target: map each old caller to its new counterpart through a string unique in both binaries, then intersect the counterparts' callee sets. Two independently anchored callers agreeing on one callee is proof.
   - A counterpart caller that maps byte for byte, same size and structure, places the call at the same relative offset.
   - For a string-less function, pair old and new callers and count calls at the same offset inside each; a wrong match pairs zero callers.
3. A string-free function by constants: search a recompilation-invariant immediate as raw little-endian bytes, winnow to the lone function holding the whole cluster, then walk single-caller edges (`DecayingBlocksUtil::_shouldDecay<4>` by its flood-fill bound 1331, `0x533`, about 10 times).
   - Constant intersection proves identity without names: take 2-3 distinctive immediates from the old body, scan the whole new `.text` for each, map the hits to functions and intersect. When the intersection has the same size in both binaries and one member is anchored independently, the other is proven.
   - Registration code bakes FNV id hashes inline (`mov rax, <hash>`); they anchor through registration even when the id strings reach it as stack temporaries alone.
   - EnTT ids survive a build: component-lookup masks such as `0xE6A1B550`, `0x72DDE456` and `0x4F6BA419`, the entity-id masks `0x3FFFF` and `0x7FF`, and type ids such as `ShouldUpdateBoundingBoxRequestComponent`'s `0x752C8E04`. Search a type id as an immediate too: constant folding can replace the static read with a literal.
4. On Windows, callee sizes fingerprint a call graph without names: compare the multiset of `.pdata` extents of the distinct call targets. Shared helpers keep their sizes, and a helper that drifts drifts identically for every caller.
5. A function reachable through thunks alone looks unreachable: zero direct callers and zero vtable slots can mean an adjustor thunk (small FDE, call site at +3) or a 5-byte `jmp` island just before the entry. Follow the thunk through the `E9` index (`capstone`, The call index) before calling a function unreachable.
6. The anchor string was deleted while the function remains: sweep `.rdata` and `.data` for near-matches of the old string, then switch to constant intersection (3), a vtable slot (`abi` `references/vtable/find-and-diff.md`) or caller-set intersection (2), and rewrite the recipe. When a build drops the `NonOwnerPointer` assert strings, re-anchor every recipe that used one: `PlayerTickManager::processPlayerNetworking` through `Level::_subTick` and its `"Level - subtick"` string; `SendLanBroadcastResponse`, whose `NetworkID.cpp` asserts went too, by vtable slot 6.
7. Linux with RTTI: the RTTI of a `Scripting::Reflection::MemberFunction` instantiation names the bound method in its template arguments.
8. At run time, bedrock-dumper finds a function with no RTTI route by byte signature: `dumper::find_signature("55 41 57 ... ? ? ...")` takes space-separated hex with `?` wildcards, searches every executable `PT_LOAD` segment of the main image, and throws `signature is not unique` on a second hit and `signature not found` on none. bedrock-dumper keeps such signatures for `CraftingDataPacketPayload::fromRecipes` and its hook targets, and reaches every other function through vtables.
9. A signature that must hold across the preview builds of a line, as bedrock-dumper's do: cut it from the last build with RTTI or names, mask rip displacements, call targets and frame-size immediates (`sub rsp`, rsp-relative spills, stack-argument loads), and grow it until it is unique in both builds and reaches past what it must read. Compare the whole function's instruction shapes across builds before trusting the match. On a miss, suspect a size immediate first: a preview build can grow a frame and keep the function.

## In IDA

1. Try `lookup_funcs` on the exact mangled name first (`ida`, Querying).
2. A direct string: `find_bytes` the ASCII hex including the `00` (`ida`, Querying), take its lone data xref (`lea` or `mov`) inside the target and walk up to the prologue. Then diff the function against its equivalent in the previous build's named database (`SetMaxPlayersCommand::execute`) to read off its new offsets and declaration.
   - A string can map to several functions; count the matches with a code xref (`"realms"` had 3 byte matches, 2 of them tails of neighbouring strings with no xref).
   - A caller and callee pair puts the target at the callee, often the smaller (`"chat.type.announcement"` sits in both `SayCommand::execute` and `_sendMessage`).
   - Control-flow shape separates a loop from straight-line code (`"Header Data"` in `sendToMultiple`, which loops over ids, and in `send`).
   - An override has a vtable data xref; a static helper has none.
   - Decide by these signs, since callee names are `sub_` in a nameless database, and tag the recipe `- N xrefs`.
3. A neighbour hop, one call edge between the anchor and the target: pin an indirect hop with a local landmark, such as a constant `mov`'d right after the call, the enclosing `cmp, imm`, or an argument immediate loaded just before.
   - A derived override that only calls its base tail-calls it through a 5-byte thunk: `Player::teleportTo` carries the label, then a 5-byte `Mob::teleportTo` thunk, then `Actor::teleportTo`, which is also reachable through the `lea`-anchored call site in `Agent::teleportTo`.
   - A sibling-shared caller places the target at the neighbouring call: `compileCommand` is the first call in `runCommand`, just above the helper that calls `Command::run`.
   - Walk down a forwarder chain from a string at the chain entry's call site, taking the overload each hop calls: on 1.26.70 Windows the free `BedrockLog::log_fmt` runs its inlined filter, then calls `BedrockLog::LogDetails::_log`.
   - A named hop that is missing was inlined into its caller ([inlined-and-folded.md](inlined-and-folded.md), In IDA 1).
4. Read a candidate's prologue before following its callers: a constructor shows in its first instructions, calling the base constructor, then `lea rax,<vtable>; mov [this],rax`, then storing its arguments.
5. A string-less constructor, to reach a vtable on a build without RTTI: find it from a caller located by string (3) or from its allocation site, `operator new` with the class's size immediate followed by the call (`abi` `references/packet/payload.md`), and recognise it by its prologue (4). Its vptr store gives the vtable.
6. Constants: search the immediates of With capstone 3 with `find_bytes` and decompile the functions that hold them.
7. A function reached through a packet's vtable: reach the vtable from the `"<Name>Packet\0"` literal (`abi` `references/packet/payload.md`). The vtable's code xrefs are the constructor, the destructor and any builder: take the constructor's lone caller (`completeUsingItem`, `take`), or, when the constructor is inlined into its builder (`prepareFromRecipes`), the xref that is neither. `serializeAvailableCommands` is the payload constructor's lone caller, and the bare constructor feeds `make_packet<T>`, whose lone caller is `MinecraftPackets::createPacket`.
8. A static packet builder whose signature misses: list the `lea` references to the packet's vtable. One is the constructor, which stores the vptr, initialises the 0x30-byte `Packet` base and zeroes the payload; the builder is the other site, which stores it, allocates `sizeof(packet)` and returns it (`prepareFromRecipes`, `(sret, const Recipes &, bool)`, 0x98). Cut there, anchored on the size immediate and the header init: `mov edi, 0x98; call` into `operator new` on older builds, `mov esi, 0x98; call [rax + 0x10]` through BDS's allocator on newer ones. Confirm one match and the same mix counts as the neighbouring build.
9. A virtual function: locate its vtable and slot (`abi` `references/vtable/find-and-diff.md`), then re-cut the signature from the slot's prologue (Linux from `_ZTV` with RTTI, Windows through the constructor's vftable store), wildcarding displacements and immediates alone. Keep a prologue signature for it ([cut.md](cut.md), Choose the form).
10. A Linux function when both builds are nameless (stripped binaries, no `.debug` yet): run the symbol config's existing signature against the previous build's database with `find_bytes`, decompile that hit and the target candidate, and diff; they come out near line for line. Find the counterpart through strings, immediates or vtable relocations, and cut from the target's own bytes. Some vtable offsets shift while others hold.
11. Bridge Windows and Linux through `__PRETTY_FUNCTION__` and assert literals (`capstone`, The binaries): take a literal from the function found on one platform, locate it in the other's read-only data and scan for the `lea rip` that references it.

## With the symbols

- Recover a renamed Windows symbol, or one whose mangled name changed: dump every public once with `pdbtool --quiet dump <pdb> psi` and grep for the scope `?<method>@<Class>@@`; the matching line is the new mangled name. Check it against the expected declaration before copying it into the symbol config.
- A function missing from the PDB publics can be inlined ([inlined-and-folded.md](inlined-and-folded.md)) or have no public (`ida` `references/symbol-files.md`, Names with no public); the module procedure records still name it.
- Copy keys from the PDB publics or the `.symtab`, and count the identifier when typing an Itanium key by hand: a wrong length prefix resolves nothing (`17getItemBurnDuration` for the 19-character `getItemBurnDuration`).
- An older build's named Linux database names helpers; its addresses equal its shipped binary's (`ida`, Querying).
- On a build with no PDB, borrow a name from the previous build as `capstone` `references/compare-builds.md` describes under Body comparison.

## With the headers

- A private helper with no PDB public takes its name from the headers.
- Recover the body from the binary: the headers give declarations (`ida`, Evidence and citing a find).

## Confirm

- Start with the exact-start check of [SKILL.md](../SKILL.md), step 3.
- Anchor identity on signs that survive recompilation: distinctive constants (FNV offset basis `0xcbf29ce484222325`, FNV prime `0x100000001B3`, magic divisors such as `0x8e38e38e38e38e39`, enum or event immediates, literal factory-call arguments such as `6` and `4`), the actual math or logic, RTTI name strings, member-offset writes, distinctive callees, and caller identity (called by `main` is `DedicatedServer::start`; 16 `_registerOverload<...>` callers is `registerOverloadInternal`).
- A self-naming trace or profiler marker (`<Class>::<method>`) referenced from exactly one site in both builds proves identity. A `__PRETTY_FUNCTION__` or assert literal (`"<ret> Class::method(args)"`) states the return type, which the Linux key lacks (`abi` `references/parameters/changes.md`, Mangling that hides or fakes a change): one that changed (`bool F(...)` to `SomeResult F(...)`) confirms identity and marks the symbol config's mangled name stale.
- A changed size or caller count is expected: inlining grows a function 2-3x, and a caller count of two can become about 100.
- A wrong match reads plainly different in pseudocode: a 3-line stub, a red-black-tree lookup, a registry-teardown loop, a `JUMPOUT` into mid-code.
- A perfect size match beside the old target can be its caller: back every size-based pick with a string or constant check.
- Check a table resolved by signature alone, cheap to expensive:
  1. Uniqueness with distinct addresses.
  2. Exact starts ([SKILL.md](../SKILL.md), step 3).
  3. Referenced-string supersets, weighted by distinctiveness.
  4. The string set of the call closure 2-4 levels deep.
  5. Caller-side strings.
  6. Normalised instruction similarity paired with a marker string.
  7. RTTI slot checks, on Linux with RTTI.
  8. Cross-platform agreement.
  9. Decompile the rest.
- Referenced-string sets are the strongest cheap signal: resolve every rip-relative reference inside the function's exact `.pdata` or FDE extent into `.rdata` or `.data` and read ASCII and UTF-16. A window that overruns into neighbouring functions makes correct offsets look wrong.
- A genuine match gives a near-identical or superset set, and large disjointness is a false match. Investigate a genuine match that lost old anchors.
- Weight strings by distinctiveness: a string present in more than 0.2% of a few thousand sampled functions is generic. Always exclude the allocator strings `void *operator new(size_t)`, `We failed to allocate %zu bytes.`, `pointer || size == 0` and the `MemoryOperators.cpp` path.
- Report old-minus-new and new-minus-old differences separately; one Jaccard number hides the direction that matters.
- For a string-less function compare the string set of its call closure 2-4 levels deep; when it and its callees have no strings, compare its callers' string sets through the exact `E8` caller map.
- A normalised instruction sequence (mnemonic plus operand register class, immediates and displacements dropped) survives relocation and register allocation where raw bytes change; pair a high ratio with the marker string named in the entry's recipe.
- Cross-platform agreement separates a wrong offset from a changed body: a stale-signature collision is a per-platform accident, so low structural scores on both Windows and Linux mean the code changed, and low on one platform points at that platform's offset.
- Linux with RTTI: confirm the offset sits at the same slot of the same class in both binaries, which covers about a quarter of a table. A slot that moved can still be right: prove it by the class's primary vtable growing by exactly the shift and the neighbours aligning old to new (`abi` `references/vtable/find-and-diff.md`).
- RVA deltas and address proximity are hints (`capstone` `references/compare-builds.md`, RVA-delta bands).
