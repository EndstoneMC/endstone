# Inlined and folded bodies

Bodies with no single address and name: functions inlined into their callers everywhere or on one platform, split functions and dead copies, byte-identical families and twins, lambdas and thunks with no symbol, and ICF-folded bodies shared by several names. Where folding meets a vtable slot or a hook, `abi` holds the consequence: `references/vtable/find-and-diff.md` and `references/parameters/changes.md`.

## With capstone

1. Byte-identical families and twins: identical code at separate addresses, differing in rip or rel32 displacements alone, so a wildcarded signature matches all of them, and `dump_symbols.py` takes the lowest match and logs `Ambiguous pattern`.
   - Thread-safe function-local-static singleton accessors: `getI18n`, service locators, registries, default instances. clang-cl emits the same MSVC-ABI body for each, `if (guard > tls_epoch) { _Init_thread_header(&guard); if (guard == -1) { ctor(&obj); _Init_thread_footer(&guard); atexit(dtor); } } return &obj;`, differing in rip displacements, about 0x79-0x7b bytes. A prologue cut matches many of them, and a whole-body cut keeping every stable immediate can still match several.
   - Being the lowest match lasts until a link-order reshuffle; then the entry resolves to a plausible 8-aligned wrong address, and every virtual call through it corrupts memory or crashes.
   - Template helpers emitted twice, differing in rel32 call or jump displacements, one live and one dead, and separate vtable slots whose bodies are byte-identical.
   - Thread proxies sharing one thread prologue byte for byte.
   - Detect them by the `Ambiguous pattern` warning of `dump_symbols.py` and by diffing the candidates: when every difference falls in a rel32 or rip displacement, they are twins. Tell the live twin by its caller count from the `E8` call index (`capstone`, The call index).
2. Before hooking a function that exists out of line on one platform alone, scan for references, relocation addends included. When nothing targets it, the live caller inlines it and a hook on the copy stays silent.

## In IDA

1. A function inlined into its callers: look inside its former callers, which grow and inherit its strings and callees, and xref the surviving anchor one level closer. Then, by case:
   - Inlined on one platform alone: the symbol or signature exists on one side, and a hook on the other side stays silent. Move that platform's entry to the out-of-line caller it was inlined into, and rebuild the caller's filter or trigger condition in the detour. Prefer one funnel function hooked on both platforms. Once the symbols arrive, rename the key to the function it resolves to.
   - Inlined everywhere, or with no usable symbol: when Endstone already tracks the layout the body reads, reimplement the function in `src/bedrock` from the decompilation over callees that keep symbols, and `BEDROCK_CALL` those. Prove it as Confirm describes.
   - Inlined away except for a static helper: bind the helper, found through the small wrapper that calls it.
   - A vtable slot can hold a front half that calls an outlined body: take the slot.
2. A function split or vanished: bind the function that now does the work. The old name's signature can match a half that returns through sret (`abi` `references/parameters/by-value.md`), and a hook on it reads the sret pointer as the result: fire the event from the half that publishes the result.
3. A byte-identical singleton accessor: anchor on a call site, preferring a caller whose neighbouring bytes are an SSO-immediate string: span the signature from the `call` to the string's `48 B9` immediate tail, with `rip_relative = true` and `rip_offset = 1`. A tail unique binary-wide makes drift fail loudly as a miss. The recipe names the family first ([SKILL.md](../SKILL.md), step 6).
4. Twins that differ inside a rel32: keep a call-site signature that includes the distinguishing call, or a very long signature, then check the caller count.
5. A lambda body, thread proc or compiler thunk with no public symbol: give it an arbitrary unique key and name the real target in the recipe (`rules/symbols.md`). Anchor on its creation site, such as a thread proc's `lea r8,<fn>` feeding `call [__imp__beginthreadex]`, with the two argument stores above it. Check the signature with `find_bytes`; when it matches more than once, build one with `make_signature_for_range` ([cut.md](cut.md), Hard call sites). `make_signature_for_function` takes a real mangled name, so cut such an entry from its address.
   - A resolved entry can be a tail-call thunk, `48 89 D1 E9 ... CC CC` (`mov rcx,rdx; jmp`), and `make_signature_for_function` returns the thunk signature: keep it, and count thunk callers as callers.
6. An ICF-folded target: lld-link folds identical bodies to one address, so a folded address proves the bodies identical and names no single function. Take the meaning from the caller, and keep the entry as a call-site signature, as data, or anchored on a unique caller. A folded `CommandRegistry::parse<T>`'s `ParseRuleFor<T>::instance` entry is data ([data.md](data.md), In IDA 5).

## With the symbols

- Several PDB publics can share one address through ICF. Under `--pdb` a folded or overloaded name falls back to its signature, since the PDB has several names at the address. Record the shared names in the recipe, and identify the function from its callers and call-closure strings.
- The Linux `.debug` describes the shipped binary's code (same build ID) and adds names: its inlining is the shipped binary's, at least as heavy as Windows'. Both platforms are LTO builds.
- Recover the body of a tiny header method inlined everywhere in the target from an older build whose named Linux database still has an out-of-line copy, then declare it as the header does.

## With the headers

- An inline-only overload has no symbol on either platform: define its body in `src/bedrock` and mark it as `rules/comments.md` describes.

## Confirm

- Confirm a family member by the call-closure marker strings of its recipe: siblings score about 0.96 on string-set and structural similarity, since similarity measures the class of function. Cross-check that the anchor resolves to the known-good address in the previous two builds.
- Twins: recompute the rel32 target, decompile, and check the caller count.
- A hook moved on one platform: decompile the caller on both platforms. The test plugin scenarios that fire the hook are a test run: ask the user to run them through `test` now or defer them, and report the hook unproven until they pass.
- Prove a reimplementation of an inlined or LTO-cloned function by emulating the BDS copy against the compiled reconstruction (Unicorn, 20,000 random inputs).
- A hash or comparator Endstone reimplements for BDS-owned containers matches BDS's inlined copy instruction for instruction: a wrong mask compiles, passes tests and misses lookups into BDS maps (`std::hash<ActorUniqueID>`).
- Confirm a folded target from its caller's context.
- In an Endstone Windows target that links with `/OPT:ICF`, two identical Endstone functions, detours included, can share an address.
