# Gameplay event variants

A gameplay event variant is the `std::variant` BDS passes to a `Script*GameplayHandler::handleEventN`. Its size driver is the alternative whose size sets the variant's storage size. Where each library puts the index is in [std-types.md](std-types.md), A `std::variant` member on each library.

- Size drift is an alternative that changed size, which moves the storage size and the index offset. It is latent for every event, and a tail-only growth of the largest alternative still moves the index.
- Set drift is alternatives inserted, removed or reordered. The size can stay, a new index falls out of range, and a reorder mis-maps existing indices. Tell the two kinds apart before fixing.

## A gameplay event variant

### With capstone

1. On Linux, sweep every variant: scan `.text` for `mov e?x, dword ptr [reg + N]` followed immediately by `mov e?x, 0xffffffff`, the libc++ valueless compare, collect the set of `N`, and diff the sets across the two builds. An offset that appears or disappears is a variant whose storage changed. A sweep that leaves every offset up to 400 untouched also shows that the types those variants hold (`ItemInstance`, `ItemStack`) kept their size.
2. On Linux, read the alternative count off the libc++ visit table: `mov eax, dword ptr [event+OFF]; mov ecx, 4294967295; cmp rax, rcx; je <valueless>; ...; lea rcx, [rip+TABLE]; call qword ptr [rcx+8*rax]`. `OFF` is the 4-byte index and `TABLE` holds one thunk per alternative. End the table at the next image address any rip-relative `lea` references; the count is `(next - TABLE) / 8`. Validate the bound on the previous build first.
   - Ending the table at the first data qword runs into the neighbouring tables' thunks and overcounts several times over.
3. On Linux, a destructor that compares `[x + N]` with -1 and then calls through a jump table destroys a variant whose storage starts at the address it passes; each arm of a `std::visit` table names one alternative.
   - Many unrelated structs grow by the same amount when a widely embedded type becomes a variant, as `HashedString` does. Re-model the type once ([std-types.md](std-types.md), A vocabulary type that changed layout).
4. On Linux, cross-check each handler: walk the `Script*GameplayHandler` vtable, read the index offset each hooked slot loads, and match it with the `__index` offset clang reports for Endstone's declaration under `-fdump-record-layouts`. Take the last `__index_t __index` line in the record; earlier ones belong to variants nested inside alternatives.

### In IDA

1. On Windows, read the true layout from BDS's dispatch. The caller of the hooked `handleEvent`, the frame above the hook (crash-report addresses are image-relative, so `imagebase + RVA` lands in the database), does `movsx rdx, byte ptr [rcx+OFF]; inc rdx; call <extractor>(dest, _Which+1, event)`.
   - `OFF` is the real storage size: compare it with the offset of Endstone's index, `sizeof(variant) - 8` for an 8-aligned variant.
   - The extractor switches on `_Which+1`, one case per alternative and case 0 for valueless, so its case count is the alternative count.
   - Each case opens `cmp byte ptr [r8+K], 0/1; jz; mov r8,[r8]`: `K` is that alternative's value size, and the largest `K` is the size driver.
   - When Endstone's `MobEffectInstance` lacks 8 bytes before its factor data, Linux still matches, since a libc++ `std::function` member makes the class 16-aligned and puts the factor data at 48 either way. MSVC puts it at 40, so Endstone reads the index of `MutableActorGameplayEvent<CoordinatorResult>` at 168 where the dispatch loads it from 176; the extractor's eight cases test flags at 48, 168, 48, 16, 24, 16, 16 and 48.
2. On Windows, name the extractor's cases by fingerprint. `_InterlockedIncrement` on a control block counts `WeakRef` or `NonOwnerPointer` members; `memcpy` with a `0xAAAAAAAAAAAAAAAB` multiply, a divide by 24 or 12, marks a string or vector field. Diff against the named database's extractor, whose per-alternative copy constructors carry demangled `ValueOrRef<...>` names. Unmatched cases are insertions, and their case index is the insertion point. An existing player or actor event that holds a `WeakRef` keeps its refcount wherever it moves, so a case lacking the refcount rules that event out, which proves a removal rather than a move.
3. When an Endstone hook type-tests a BDS `std::variant` member with `get_if`, re-read that variant's index offset in its consumer's constructor. An alternative inserted before the tested one shifts its index, `get_if` falls through, and the Endstone event silently stops firing.

### With the symbols

1. Before the symbols arrive, give each new alternative a placeholder named after its variant index, `UnknownPlayerEventN` or `UnknownLevelEventN`, marked as [rules/bedrock.md](../../../rules/bedrock.md), When a name is unknown, says. When the PDB arrives, rename and size each from its type record, and check the sizes against the extractor's `K` values.

### With the headers

1. Declare the variants in `src/bedrock/world/events/event_variant.h` and the `*_events.h` files beside it as BDS has them: `EventVariantImpl<Details::ValueOrRef<const E>...>`, aliased `ConstEventVariant` and `MutableEventVariant` (`LevelGameplayEvent<void>`, `PlayerGameplayEvent<CoordinatorResult>` and others). Endstone hooks a `Script<...>GameplayHandler::handleEventN` and calls `event.visit(visitor)`.
2. Each `ValueOrRef<const T>` is a pointer-or-value union plus an `is_pointer_` bool at `max(8, sizeof(T))`, padded from `max(8, sizeof(T)) + 1`; an empty struct's `ValueOrRef` is 16 bytes.
3. Mirror the alternative list, count and order, in `ConstEventVariant<...>` or `MutableEventVariant<...>`. The visitor matches by type (`std::is_same_v`), so a handled event only has to be present as the right type, while the count and the size driver match BDS exactly. Any other alternative can be an empty struct or a named placeholder. The size driver needs a byte-exact body, checked with `BEDROCK_STATIC_ASSERT_SIZE`. After a size-drift fix a different alternative can become the driver: recompute it.
4. Guard each handler on the alternative type, so a set drift keeps every event in its own handler.

### Confirm

1. On Windows, prove an offset live: break on the hooked `handleEvent`, copy `byte [event+OFF_real]` into `byte [event+OFF_endstone]` and continue. When `bad_variant_access` disappears across a full start and stop, the mismatch is proven. Use cdb on the injected `bedrock_server.exe`; lldb needs a matching `python3xx.dll`. This starts the server: ask the user to run it now or defer it.
2. A full server start and stop, then a join with a client, exposes drift. The server runs, then crashes on `stop` or when a player first joins, as `std::_Throw_bad_variant_access` at `event.visit`: `0xe06d7363`, then `std::terminate`, then `STATUS_FATAL_APP_EXIT` `0x40000015`, exiting through crashpad's NoDump code `0xFFFF7001`. On Windows an out-of-range index or the `0xFF` valueless sentinel throws, and NatVis prints `[valueless_by_exception]`. On an idle, pack-free server the script gameplay handler may first run when shutdown dispatches `LevelStartLeaveGameEvent`, so the crash comes at `stop` even when the size-driving alternative stays unused. A handler can also match the wrong event. This is a test run: ask the user to run `test` now or defer it.

## A hooked gameplay-handler slot

How Endstone binds a gameplay-handler hook, its per-platform ordinals and which insertions move it are in [rules/hooks.md](../../../rules/hooks.md), Declaring and binding a hook.

### With capstone

1. A changed `Script*GameplayHandler` vtable is more often a whole `handleEvent` overload added for a new event category than variant drift. Compare the hooked slot's index offset and bounded alternative count across the builds before touching an event list.

### Confirm

- The hooked slot keeps its index offset and alternative count.
- A wrong ordinal or index crashes only when the event fires, often at `stop`. The live byte-copy test and a clean full start and stop are test runs: ask the user to run them through `test` now or defer them.

## A PubSub notification path

For an Endstone event fed by a BDS `Bedrock::PubSub` connector or publisher: why it stopped firing, a publisher's member offset, or the order of a publish against a state change.

### With capstone

1. Name a slot-numbered lead before acting on it, as [vtable/declare.md](vtable/declare.md), Which declaration a slot is, describes.
2. A `dispatch<...>` instantiation is per signature and normally has one caller. Equal caller sets in both builds, found with two `E8` rel32 scans (the `capstone` skill, The call index), prove that a publish site stayed put. Read the thin notifier, not the publisher.
3. Diff the thin notifier instruction by instruction. A `Level::onChunkLoaded`-style notifier is a chain of proxy virtual calls: a read-only early-out, a fire-once latch returning `bool`, some side effects, an argument getter, then the dispatch. A stable one is byte-identical apart from relocated displacements.

### In IDA

1. On Windows, with the named database: a `Publisher<void(T&)>` that lacks a named publish function publishes through an ICF-folded `DispatchingPublisherBase::dispatch<X&>` named after an unrelated type ([inlined-and-folded.md](../../signatures/references/inlined-and-folded.md) says what folding does to a name). Xref that dispatch and take the publisher's offset from the `lea rcx,[obj+publisher_offset]` just before the call, not from its connector getter.
2. To order a publish against a state field, find the notifier's caller through the literal `tryChangeState(expected, desired)` immediate pair.
   - BDS discards the compare-and-swap result and often publishes outside the lock, so an Endstone `state >= X` gate on a publish is unsound by construction and fires early, late or twice. Rely on the notifier's fire-once latch for the order.

### Confirm

- Equal caller sets and byte-identical notifiers across the two builds.
