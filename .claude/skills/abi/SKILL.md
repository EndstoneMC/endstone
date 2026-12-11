---
name: abi
description: Finds and checks how BDS lays out a type on Windows and Linux - vtable slots, member offsets and sizes, std types, by-value arguments, enums, packets and gameplay event variants. Use when porting or reviewing a src/bedrock declaration, when a bump changed a class, when the server crashes after a bump through a wrong slot, offset or size, or when asked which slot a virtual is, why a size assert is off on one platform, or why a packet or event reads wrong.
---

# ABI

Read `rules/bedrock.md` first for how `src/bedrock` files are written, and `rules/hooks.md` and `rules/symbols.md` when the change touches a hook or a symbol key. Finding a function or a data global and cutting its signature is `signatures`; raw-binary mechanics are `capstone`; databases, symbol files and citing a find are `ida`; the order of a bump is `upgrade-bds`.

Each reference lists its techniques by section: With capstone (raw, unnamed binaries), In IDA, With the symbols (the Windows PDB, the Linux `.debug`), With the headers, Confirm. Start with the earliest section that settles the question, and re-check the result in each later section as its artifact arrives. Which source settles which fact is in [headers.md](references/headers.md), What the headers settle.

## Read the crash first

- Crash reports are at `crash_reports/crash-<datetime>-server.txt` in the server folder. Frames print the preferred base plus an RVA: `RVA = addr - 0x140000000` for `bedrock_server.exe`, base `0x180000000` for `endstone_runtime.dll`. Every address is the return address minus 1, and the same crash gives the same addresses every run.
- Filtered modules keep their indices, so frame numbers have gaps: the crash handler's frames come first, and the first frame after the gap is the faulting PC.
- Read the code at the reported release (`git show v<ver>:src/bedrock/symbols/<platform>.h`) beside the decompiled BDS function of that build, and test the symptom rather than the reporter's suspected cause.
- Name `??` frames as `ida`, Querying, says.
- `0xC0000005` right after a bump is a wrong offset; in a BDS frame ticks after a disconnect, unload or reload, it is a freed object.
- `0x40000015` (`STATUS_FATAL_APP_EXIT`) is an uncaught throw, with frame #0 at the throw site.
- `0xC0000409` (`3221226505`) with subcode `0xA` is `FAST_FAIL_GUARD_ICALL_CHECK_FAILURE`: Control Flow Guard found an indirect call aimed outside every function start, because a virtual call read a slot past the end of a vtable or a slot of a wrong vptr. It bypasses SEH, so `crash_reports/` stays empty. A slot that moved onto another virtual passes the check and runs that virtual instead.
- Work a bump from the crash: fix, then ask the user to rebuild and run again now or to defer it. Each run moves the crash one step further in, and the next trace names the next class. A minidump's faulting write address can name the class: a vtable RVA plus a lock offset meant a `BlockType` pointer was read where a control block was expected.
- A missing key used by `BEDROCK_CALL`, `BEDROCK_VAR` or `ENDSTONE_HOOK_CALL_ORIGINAL` fails at compile time. Startup trusts that the running `bedrock_server` is the build the tables were cut for.

## Symptom table

| Crash or behaviour | Platform | Cause | Read |
| --- | --- | --- | --- |
| Exits `0xC0000409` with an empty `crash_reports/` | Windows | virtual call to a non-function target: a slot past a vtable's end, or a wrong vptr | [vtable/find-and-diff.md](references/vtable/find-and-diff.md) |
| Fault the moment a player joins; a method runs its neighbour | both | net-zero vtable change in a base | [vtable/find-and-diff.md](references/vtable/find-and-diff.md) |
| One field garbage everywhere, no crash (a `Color` getter) | both | getter called through another slot | [vtable/find-and-diff.md](references/vtable/find-and-diff.md) |
| `typeid`, `dynamic_cast` or `std::function::target` aborts | both | game classes lack RTTI | [vtable/find-and-diff.md](references/vtable/find-and-diff.md) |
| SIGSEGV in `BlockActor::save` from a block-actor API | Linux | interface override missing from the model | [vtable/declare.md](references/vtable/declare.md) |
| Original of an inherited virtual writes the wrong member | both | `this` adjustment for a secondary base | [vtable/declare.md](references/vtable/declare.md) |
| Startup stops with `Unable to find target function for detour` | both | symbol entry missing, or `virtual` dropped from the detour | `rules/hooks.md`, Declaring and binding a hook |
| Hook installed, detour silent | both | slot moved, or BDS calls the body directly | [vtable/declare.md](references/vtable/declare.md) |
| `field type '...' is an abstract class`; Linux-only link error on BDS destructors | both | pure virtual added; hook TU emits the vtable | [vtable/declare.md](references/vtable/declare.md) |
| Access violation in a trivial accessor, `_setControlBlock` or a `shared_ptr` copy | both | member offset moved | [layout/size-and-offsets.md](references/layout/size-and-offsets.md) |
| One getter works, members after it read garbage | both | pointer kind changed at a fixed offset | [layout/size-and-offsets.md](references/layout/size-and-offsets.md) |
| Server thread spins in a lock | both | lock members misordered, or an empty member taking space on Windows | [layout/size-and-offsets.md](references/layout/size-and-offsets.md), [layout/padding-and-widths.md](references/layout/padding-and-widths.md) |
| Size and asserts unchanged, values wrong | both | change absorbed by padding, or asserts check Endstone's literals | [layout/padding-and-widths.md](references/layout/padding-and-widths.md), [layout/size-asserts.md](references/layout/size-asserts.md) |
| Size assert off on one platform only | one | tail padding, empty member, LP64 width, library size | [layout/padding-and-widths.md](references/layout/padding-and-widths.md), [std-types.md](references/std-types.md) |
| Many unrelated classes grow by the same amount | both | a vocabulary type changed | [std-types.md](references/std-types.md) |
| Heap corruption `0xC0000374` after an interaction | Windows | bitwise move of a `brstd` callback | [std-types.md](references/std-types.md) |
| BDS dereferences a small value as a pointer, or reads a stack address as an object | both | triviality for calls differs from BDS | [parameters/by-value.md](references/parameters/by-value.md) |
| Arguments one register off in a hook returning a class | both | return type or sret missing from the model | [parameters/by-value.md](references/parameters/by-value.md) |
| Arguments one register off in a non-virtual on one platform | Linux | `this` dropped | [parameters/changes.md](references/parameters/changes.md) |
| Hook resolves, Endstone compiles, arguments garbage | Windows | parameters changed behind a name-only match | [parameters/changes.md](references/parameters/changes.md) |
| Resolves on Linux only after an edit with no logic change | Windows | MSVC-only mangling detail | [parameters/changes.md](references/parameters/changes.md) |
| Hooked return always non-null; garbled log lines | both | hook on the wrong half of a split, or on a wrapper | [parameters/changes.md](references/parameters/changes.md) |
| Hook lands, then the stack corrupts on every call | both | signature resolved mid-function | `signatures`, 3. Confirm |
| Getter or flag always false; members after an enum read off | both | enum width or values | [enum.md](references/enum.md) |
| An event goes silent or a comparison always fails after a bump | both | enumerator inserted, `get_if` on a shifted index, moved publish site | [enum.md](references/enum.md), [event-variant.md](references/event-variant.md) |
| Crash on `stop` or first join in `Script*GameplayHandler::handleEvent*` with `bad_variant_access` (`0xFFFF7001`) | both | event variant size or set drift | [event-variant.md](references/event-variant.md) |
| Packet members read wrong while size asserts pass | both | cereal reorder or flat model | [packet/payload.md](references/packet/payload.md) |
| Every client refused at login as outdated | both | protocol number | [packet/wire.md](references/packet/wire.md) |
| Client rejects a packet Endstone wrote | both | variant tag width or discriminant | [packet/wire.md](references/packet/wire.md) |

## Cases by reference

### Code layout

- [vtable/find-and-diff.md](references/vtable/find-and-diff.md): to locate a class's vtable on a new build, find what changed in it between two builds, or tell a BDS object's class without RTTI.
- [vtable/declare.md](references/vtable/declare.md): to name the virtual a slot holds, declare virtuals so both ABIs match, handle `this` through a secondary base, hook a virtual, or fix vtable emission and abstract-class errors.
- [layout/size-and-offsets.md](references/layout/size-and-offsets.md): to measure a class's size, or a member's offset and how a layout changed.
- [layout/padding-and-widths.md](references/layout/padding-and-widths.md): when one declaration lays out differently on Windows and Linux through widths, bit-fields, tail padding, alignment or empty members.
- [layout/size-asserts.md](references/layout/size-asserts.md): to set or re-derive a size assert, or decide whether a size change needs an edit.
- [std-types.md](references/std-types.md): for a member's standard-library type, vocabulary-type sizes per platform, a `std::variant` member per library, a vocabulary type that changed layout, and the `brstd` and third-party reconstructions.
- [parameters/by-value.md](references/parameters/by-value.md): when a class is passed or returned by value: register or invisible reference, who destroys the argument, where a returned class goes, an object BDS fills.
- [parameters/changes.md](references/parameters/changes.md): when a declaration changed behind its name, `this` was dropped, made static or cloned, mangling hides or fakes a change, or a hook must bind to the right function.

### Data shapes

- [enum.md](references/enum.md): for an enum's underlying type, and its enumerator values and order.
- [packet/wire.md](references/packet/wire.md): for the network protocol version, what changed on the wire, and a variant tag on the wire.
- [packet/payload.md](references/packet/payload.md): for a packet's vtable, constructor, id and serialization mode, its payload layout, and Endstone's packet model.
- [event-variant.md](references/event-variant.md): for a gameplay event variant, a hooked gameplay-handler slot, and a PubSub notification path.

### Sources

- [headers.md](references/headers.md): for what the headers settle, reading a header diff, and checking Endstone's declarations against the headers.

## Check a declaration

A wrong class, slot, reference against pointer or extra virtual compiles, links and passes every size assert, then returns wrong data or dispatches the wrong function, and surfaces as a one-platform bug with no stack pointing at the declaration. Accept a declaration only on evidence from the target build.

Check each declaration on five counts, and record which source settled each:

1. Right class: BDS has `Actor::isSwimming() const` and `Player::isCrawling()`; declaring both on `Mob` compiles and links.
2. Right call path: `Actor::isSwimming` decompiles to `SynchedActorDataAccess::getActorFlag(ctx, 57)`, not `Actor::getStatusFlag`. Both return the same bool today; only one is what BDS does.
3. Right signature: reference against pointer, `const`, `class` against `struct`, enum underlying type, member order, virtual count and order ([parameters/changes.md](references/parameters/changes.md), [vtable/declare.md](references/vtable/declare.md)).
4. Right build: the headers and each database are pinned to a build, and `version` in `scripts/configs/<platform>.toml` names the target. A struct right in an older build and wrong in the target is the classic failure. State which build you verified in.
5. The existing reconstructions the change leans on: confirm each member or virtual already in the tree that the feature uses, since a change built on a misreconstruction inherits its bug ([vtable/declare.md](references/vtable/declare.md), A class's virtuals declared so both ABIs match, With the headers 3).
