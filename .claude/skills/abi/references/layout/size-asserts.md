# Size asserts

Cases in this file:
- Setting or re-deriving an assert
- Whether a size change needs an edit

What a `BEDROCK_STATIC_ASSERT_SIZE` proves, and whether a size change needs an edit. Read it when setting or re-deriving an assert, when one fails or passes after a bump, or when a class's size changed and the question is whether Endstone is affected. Measuring a size is in [size-and-offsets.md](size-and-offsets.md).

## Setting or re-deriving an assert

### With capstone

1. Re-derive every asserted size from the target build's binaries, on both platforms, with the oracles in [size-and-offsets.md](size-and-offsets.md), A class's size: the Linux D0 differential, the Windows allocation and deleting-destructor oracles.
2. Sweep both spellings, `BEDROCK_STATIC_ASSERT_SIZE` and the raw `static_assert(sizeof(X) == N)` (as in `src/bedrock/app_platform_listener.h`): a macro-only sweep reports raw-guarded classes as unguarded. `rules/bedrock.md`, Laying out members, replaces the raw form with the macro.

### With the symbols

1. Take asserted numbers from the PDB on Windows and the Android DWARF on Linux once they arrive ([size-and-offsets.md](size-and-offsets.md), A class's size, With the symbols); the headers carry member order and types alone.

### Confirm

1. `BEDROCK_STATIC_ASSERT_SIZE(className, sizeWindows, sizeLinux)` in `src/bedrock/bedrock.h` expands to a `static_assert` of the compiling platform's number, and only when `NDEBUG` is defined: the `RelWithDebInfo` configuration defines it, so a Debug configuration skips the check. A Linux assert is checked once Endstone compiles on Linux, in the CI Linux job.
   - An assert compares Endstone's declaration with a literal someone typed, which nothing compares with BDS, so a green compile can run over wrong objects. A stale literal passes forever: `ResourcePacksInfoPacket` asserted 128 against a 136-byte object and `ClientboundMapItemDataPacket` 200 against 208, both read and mutated by hooks. An assert also passes when trailing members of different sizes swap, when members sit in the wrong order at the same total (`SpinLock` at 24, `Minecraft` at 560), when an invented virtual keeps `sizeof`, when the Windows assert passes on a wrong payload model, and when the Linux literal was copied from Windows. It hides magnitude too: a reconstruction that omits half the class asserts its own truncated size (asserts of 24 passed for types BDS lays out at 240 and at 80).
   - Source every asserted number yourself from the binary, the PDB or the Android DWARF, on both platforms, and change an assert's number only to a re-derived one. Treat an assert as unverified, passing or failing, until you confirm its number.
   - A Linux-only size-assert failure during a bump can be a newly added assert surfacing an old mis-model. Decompile the payload's writer in the older build to date the layout, and fix the model as a mis-model of the older build.

## Whether a size change needs an edit

The input is a class whose size changed in a bump; the output is whether its declaration, its assert or the code that holds it needs an edit.

### With capstone

1. Read the Endstone declaration before measuring: only a declared data member can sit at a wrong offset. `ServerLevel` is `class ServerLevel : public Level {};` with virtuals-only `Level` and `ILevel`, and `ServerScriptManager` declares none of its 1280 bytes and is held only by `unique_ptr`, so their size changes leave Endstone as it is and an assert on them would be false. Confirm the growth lies outside the declared prefix, then stop.
2. Call a tail-only size delta benign after checking the three places where `sizeof` bears load beyond the declared members. Grep for the owner rather than inferring it.
   - Stride: a class stored by value in a container. `AttributeInstance` grew 8 bytes purely at the tail (destructor displacements identical, both value arrays still at +104 and +116) and still needed the fix, because `BaseAttributeMap` keeps a `brstd::flat_map`'s `std::vector<AttributeInstance>`.
   - Variant storage: the variant's index sits after its largest alternative ([../std-types.md](../std-types.md), A `std::variant` member on each library), and event structs hold `ItemInstance` and `ItemStack` by value ([../event-variant.md](../event-variant.md)).
   - Base subobject: every deriver shifts.
   - A class held only through pointers, and held by value in no variant alternative, is free: `Item` and its subclasses through `SharedPtr<Item>`, `ActorDamageByBlockSource` held by reference or smart pointer.
3. Every type Endstone constructs and hands to BDS matches BDS's current size: when the BDS type grows (`BlockChangeContext` gained a bool), BDS reads past the end of every Endstone-built instance. Re-derive the size of each type Endstone builds by value.
4. An unmarked class can still be a prefix: derive the real size, then finish the declaration or add the `// ...` marker; an assert on a silent prefix pins the wrong number. A tail addition to a `// ...` class leaves it as it is; a middle addition needs an edit.
5. Put no size assert on a `// ...`-truncated class (`rules/bedrock.md`, Laying out members): its `sizeof` is the declared prefix, and an `offsetof` check is only conditionally supported on a non-standard-layout class and warns. Re-derive the offset of every member Endstone reads in it ([size-and-offsets.md](size-and-offsets.md), A member's offset, and how a layout changed).

### Confirm

1. A tail-only growth wrongly judged benign shows as every element after the first misread, `bad_variant_access`, or shifted derived members: fix the size even when every declared member kept its offset.
