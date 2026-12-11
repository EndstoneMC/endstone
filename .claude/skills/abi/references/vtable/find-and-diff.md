# Finding and diffing a vtable

Cases in this file:
- A class's vtable
- What changed in a vtable between two builds
- A BDS object's class at run time without RTTI

Itanium is the Linux C++ ABI, MSVC the Windows one. D1 is the Itanium complete-object destructor, D0 the Itanium deleting destructor. The address point is the first slot, after the `offset_to_top` and typeinfo words. The raw-binary mechanics used here (rebuilding Linux `.data.rel.ro` from `.rela.dyn`, the `_ZTS` walk, the `E8` call index, `.pdata` starts) are in `capstone`. How a declared virtual maps to a slot is in [declare.md](declare.md).

## A class's vtable

### With capstone

1. On Linux, when the binary carries RTTI for game classes, walk `_ZTS<len><Class>` to its typeinfo and on to the vtable as `capstone`, Linux relocations and RTTI, describes, over `.data.rel.ro` rebuilt from the `R_X86_64_RELATIVE` addends, since the PIE file holds zeros in every slot. The address point is the word after a word equal to the typeinfo address, itself preceded by a zero `offset_to_top`, which stays unrelocated. RTTI for Minecraft code exists only in Linux binaries, and only in some, so this bulk oracle is Linux-only.
   - When a base vtable measures longer than its derivers (Linux `BaseCircuitComponent` 55 slots against a true 29, every deriver 29), the run went past its end into the RTTI-less function-pointer tables that follow vtables in `.data.rel.ro`: entt-meta and cereal type-erased managers, destructor, copy, move, compare and hash blocks. A derived vtable is at least as long as its primary base's. End a Linux vtable at the next vtable header, a zero `offset_to_top` followed by a typeinfo pointer.
   - When the relocation walk stops early, the slot is bound to an exported symbol and carries a symbol relocation instead of `R_X86_64_RELATIVE`: read the raw words past it.
   - Split a vtable group by `offset_to_top` to isolate the secondary-base sub-tables.
2. On Linux, when game classes lack RTTI (grep the binary for `<len><Name>` strings first), their vtables still sit in `.data.rel.ro` with a null typeinfo word; third-party vtables (websocketpp, libHttpClient, the demangler) keep theirs. Identify a vtable by any of:
   - the D1 self-store: a complete-object destructor first stores its own class's vtable into `this`, so the vtable a D1 stores is that D1's class;
   - slots pointing at functions already in the symbol tables, through the relocation whose addend is that function;
   - strings referenced by its slot functions, or the derived vtables that share its leading slots;
   - a deleting destructor's `mov esi, sizeof` before `operator delete`, or the `lea` of the vptr in a constructor.
3. On Windows, where Minecraft code lacks RTTI, find a vftable as a `.rdata` run of pointers to `lea rax, [rcx+d]; ret` stubs, the trivial base-subobject getters. ICF folds them to one stub per displacement binary-wide, about 100 in a 160 MB `.text` (folding itself is in `signatures` `references/inlined-and-folded.md`), so a class with N of them is a run of N adjacent stubs with distinct increasing displacements, which also give the member layout. Identify the class from its deleting destructor, whose teardown pins the class and its `sizeof`, and compare that body with the last build that shipped a PDB. A vftable is also the address `lea`'d by exactly the constructor, a factory and the destructor.
   - Scan raw `.text` targets for the stub shape: the stubs are 16-byte-aligned, `cc`-padded leaf functions outside `.pdata`, so a scan filtered on `.pdata` starts finds no vftables.
   - When one class reads 4 slots in one build and 8 in the next, the scan stopped at the first non-code qword, and MSVC packs vftables back to back. End a vftable where the next qword's own address is the target of a `lea` plus `mov [reg], rax` vfptr store.
   - Slot 0 can carry an unrelated class's name, because ICF folds identical empty deleting destructors (`RepositoryFactory`'s 0x23-byte destructor shows folded with an unrelated one). Identify the class from the vftable's other slots and the constructor's vfptr store.
4. A packet's vtable is reached from its `"<Name>Packet"` literal through `getName` ([../packet/payload.md](../packet/payload.md)).

### In IDA

1. On Linux, walk `_ZTV<len><Class>`: skip each `(offset_to_top, typeinfo)` header pair, then collect qwords while the target lies in an executable segment (`ida_segment.getseg(q).perm & 1`) or is `__cxa_pure_virtual`. Gate on the segment permission: a fresh database defines most vtable targets as functions only later, so a walk gated on `ida_funcs.get_func` stops after a few slots. When the database lacks `.symtab` names, slot targets are `sub_` in both databases and the comparison is name-free.
2. When game classes lack RTTI, reach the vtable through a located constructor's or destructor's vptr store. Locate a string-less constructor with `signatures` (`references/function.md`).

### With the symbols

1. On Windows, the PDB publics hold `??_7<Class>@@6B@` vftable symbols, each giving a vftable's address. The type records carry `LF_VFUNCTAB` and, on every introducing virtual, its vftable byte offset.
2. On Linux, take `_ZTV<len><Class>` (address and size) from the `.debug` `.symtab`, read the stripped binary's `.rela.dyn` `R_X86_64_RELATIVE` addends at `vtable + 16 + 8*i`, and map each addend to a FUNC name from `.symtab`. Every slot of the game classes resolves this way, apart from the secondary-vtable `offset_to_top` and typeinfo words. The D1 slot resolves to the `D2Ev` name, since clang aliases D1 to D2 and `.symtab` keeps one name per address (`_ZTV6Packet` slot 0 is `_ZN6PacketD2Ev`). The vtable data comes from `.symtab` and `.rela.dyn`; the `.debug` DWARF lacks it.
3. On Linux, the Android `libminecraftpe.so` DWARF gives each virtual's slot (`DW_AT_vtable_elem_location`). The Linux slot count is the Android count plus 1, for the Itanium destructor pair (`Actor` 141 + 1, `Item` 131 + 1, `BlockType` 133 + 1, `Packet` 17 + 1).

## What changed in a vtable between two builds

The input is the old and the new build; the output is every virtual inserted, removed or moved in each class Endstone declares.

### With capstone

1. On Linux, align per-slot fingerprints with `difflib.SequenceMatcher(autojunk=False)` over every class Endstone declares. A slot's fingerprint is the first six instructions of its target, stopping at `ret` or `jmp`, keeping mnemonic and operand register class and dropping immediates and displacements. Read only `insert` and `delete` opcodes; `replace` is a body that changed at the same slot. Build the class list from `src/bedrock/**/*.h` and `src/bedrock/**/*.cpp`, since some classes are declared only in a `.cpp` (`InternalItemDescriptor` in `item_descriptor.cpp`). This is the only sweep that catches a net-zero change.
   - A net-zero change: `Player` and `ServerPlayer` kept 246 and 248 slots while every `Player` virtual after one point moved one slot, and `sendNetworkPacket` dispatched to `sendComplexInventoryTransaction` as a player joined, because `Actor` lost `canFreeze` and `Player` gained a virtual. A length sweep reads both classes as unchanged: whenever a base's length changes, re-check every deriver by alignment. The same sweep caught `BinaryStream::writeSignedByte` inserted after `writeByte`, `BlockType::getLightEmission` in the wrong slot, `IVanillaMainBlockActorComponent` gaining a virtual at slot 0 and `NetworkPeer::isLan()` inserted before `_receivePacket`.
   - An abstract base whose vtable no surviving constructor or destructor stores has no `_ZTV` (`ItemDescriptor::BaseDescriptor`, `ILevel`, `IDimension`, `NetEventCallback`): its typeinfo is referenced only from derived `__si_class_type_info` records, and a virtual it gained shows only as all its derivers growing by one. `ItemDescriptor::BaseDescriptor`'s five derivers went from 18 to 19 slots and callers moved from `[vptr+0x28]` to `[vptr+0x30]`, surfacing as a `0xC0000409` CFG fast-fail in `ItemDescriptor::serialize`. Read a changed deriver as "some class in this hierarchy changed" and walk up to the base Endstone declares.
   - When an interface lacks a `_ZTV` (`ILevel`, `IDimension`), diff a concrete class (`ServerLevel` for `ILevel`, a block class for `BlockType`).
   - An abstract class that keeps a `_ZTV` (`_ZTV6Packet`, `_ZTV9Container`) holds `__cxa_pure_virtual` in each pure slot, one shared stub, and its D0 is `ud2`.
   - In a run of identical stubs (`xor eax, eax; ret`) the alignment is arbitrary: pin each edit with a subclass that overrides that slot (`mov al, 1; ret`), and align same-shape getters by the member displacement they return.
   - A delete plus an insert at one index is a `const T &` return that became `T`: the slot stays, an sret is added and `this` moves to `rsi`. Treat it as a changed declaration ([../parameters/changes.md](../parameters/changes.md)).
2. On Linux, tag each slot `P` (`__cxa_pure_virtual`), `T` (a this-adjusting thunk), `R` (repeats the previous target, a shared-stub run) or `.`. Equal tag strings between builds rule out a same-count shuffle. Tag a thunk by its `_ZThn` name in `.symtab` when present, else by a target starting `48 83 c7` or `48 81 c7` (`add rdi, -imm`), or `48 83 c6` or `48 81 c6` (`add rsi, -imm`) when an sret takes `rdi`. The adjustment is an `add` of a negative immediate, not a `sub`. Most `_ZThn` thunks inline the target's body and fold the adjustment into it, so byte matching alone tags a minority of them.
3. On Linux, bracket a change with per-class lengths. A primary vtable lays out base virtuals, then the derived class's additions, so each class's own `_ZTV` length localises a net add or remove to one class; the most-derived concrete class gives the chain in one read (`ServerPlayer` covers `Actor`, `Mob`, `Player` and `ServerPlayer`). An `__vmi_class_type_info` turning into `__si_class_type_info` is a removed base class, and a secondary base's `offset_to_top` sizes the primary subobject. When the global vtable count differs while every class kept its shape, template instantiations appeared or vanished: diff per class by RTTI name (`capstone` [references/compare-builds.md](../../../capstone/references/compare-builds.md), Vtable-invariant sweep).
4. When game classes lack RTTI, measure drift instead of assuming it. Pin two string-locatable virtuals as far apart as possible: equal old and new indices mean zero net drift over the span, and a virtual one slot from a proven one is near-proven by declaration order. With one anchor, run a diagonal scan scoring `old[i]` against `new[i]` and `new[i+1]` and read off the changeover, skipping 1-3 byte stubs, which score 0 either way. A shrinking slot count means a virtual was dropped or devirtualised. A class's own overrides point into its code cluster, near the anchor: identify each by behaviour against the old sequence (`PistonBlockActor::tick` drifted from `load+0x40` to `load+0x108` and was found as the lone huge override).
   - `base[n] != derived[n]` can hold at an unmoved slot: a derived slot can hold a tiny forwarder that tail-calls the base body. The forwarder is the target's only direct caller in both builds.
   - A fixed "+0xNN above the anchor" slot read that lands on a 1-byte stub means base virtuals were inserted or removed: re-align by neighbour identity and decompile the slot picked.
5. When fingerprints leave an insertion unplaced, use hard anchors: the positions of `__cxa_pure_virtual` slots, which mark the virtuals BDS declares pure (`Container` went from 45 to 44 slots with its six pure slots at 3, 8, 13, 21, 22 and 23); Endstone's `= 0` also marks virtuals BDS defines, so take the pure slots from the binary; a byte-identical neighbour on each side; a forwarder run that shifted by exactly one (needed for `CommandOrigin`, whose `hasChatPerms` and `hasTellPerms` are byte-identical); this-adjusting thunks in a secondary vtable pointing at known primary slots (`IResourcePackRepository` through its `IContentSourceRepository` thunks). When a virtual and a member disappear in one build, name the removed slot after the removed member.
6. On Windows, carry the getter-to-member mapping forward from the named database of the last build with a PDB (`ida`, Querying), build by build, diffing displacements. Equal displacements at equal slots along the chain make "unchanged" conclusive. A displacement in a `call [rax+N]` proves which slot is called, not what the slot does.
7. Check that the whole binary kept its code-pointer count, which clears a hotfix, with `capstone` [references/compare-builds.md](../../../capstone/references/compare-builds.md), Vtable-invariant sweep.

### In IDA

1. Confirm a slot change by decompiling the boundary in both databases: the shifted neighbour `NEW[slot+1]` matches `OLD[slot]`, and the inserted `NEW[slot]` is often called by its shifted neighbour through `vtbl+offset`, the tightest confirmation.
2. Name a new virtual from what its body reads or calls (a `LevelData` field compared with `Editor::WorldType::EditorTestLevel` is `isEditorTestWorld`). Otherwise declare a placeholder named after the new build's slot (`rules/bedrock.md`, When a name is unknown) with a guessed signature, and settle the name and signature when the symbols arrive. A wrong placeholder signature is harmless until something calls or overrides it.
   - Among identical stubs the first guess is arbitrary and can sit one slot off. When the header names the virtual, place it by the header's neighbours and re-pin it with a subclass override (`RepeaterBlock` and `ComparatorBlock` override slot 57 with `mov al, 1; ret`).

### With the symbols

1. On Linux, name every slot as in A class's vtable, With the symbols, and replace each placeholder name and signature the same day.
2. On Linux, a resolved offset whose slot moved can still be right: prove that the class's primary vtable grew by exactly the shift and the neighbours align old N to new N+k. Before the `.debug` arrives this RTTI slot check is the only name-anchored check on Linux, and it covers about a quarter of a table.

### With the headers

1. Diff the virtual lists mechanically: extract the `virtual` lines on both sides, strip `//` and `/* */` comments, reduce to method names, diff and count. A virtual that became non-virtual or vanished cancels an added one in a count, and a binaries-only bump often invented a placeholder virtual to keep a count that was already wrong.
   - Drop a declared virtual only with proof from the binary that it left BDS. Dropping `ChunkSource::deleteAllChunkData` and `deleteStoredChunkData`, which BDS still has, makes `getStorage()` and `getChunkMap()` dispatch wrongly and crashes `/status` in `getLoadedChunks`.
   - Check every slot the headers imply against the target binary ([../headers.md](../headers.md), What the headers settle). The headers come from the Android client: Linux `Level` had 412 virtuals against 410 on Windows in one build, tick slot counts were off by one in others, old dumps carry `testOnly_*` virtuals, and some functions are virtual there that the server has as non-virtual.

### Confirm

1. On Windows, when a server exits `0xC0000409` with an empty `crash_reports/` after a bump, bisect the dispatch. Each step builds and starts the server: ask the user to run it now or to defer it. Put `fprintf(stderr, ...)` plus `fflush` across the suspect path, one marker per top-level stage, then one per statement; two builds usually name the bad dispatch (`recipes -> shapeless[0] -> ing serialize` led to `ItemDescriptor::serialize(Json::Value &)`'s `impl_->serialize`). Then diff the vtable of the class it dispatches to (`InternalItemDescriptor`) on Linux. The fix is confirmed when the fast-fail is gone on the user's run.

## A BDS object's class at run time without RTTI

When game classes lack RTTI, and in Windows Minecraft code always, `typeid`, `dynamic_cast`, `std::function::target` and `target_type` fail on BDS objects: the Linux libc++ `__func` vtables lack the target slots, and the Windows `_Target_type` calls abort. Grep Endstone for these four to find each use that needs a vptr check. Endstone code tells a BDS object's class by its vptr instead:

- For Endstone's own subclass of a BDS type, capture the vtable pointer in Endstone's constructor and compare an object's vptr with it, in place of `dynamic_pointer_cast` (`EndstoneBatchedNetworkPeer`).
- For a `std::function` BDS stores, read the callable pointer at the offset [../std-types.md](../std-types.md) gives (A vocabulary type's size on each platform) and dereference it for the `__func` vtable. Compare that vtable with one a recipe found, or learn it at run time from a behavioural invariant and keep the symbol tables as they are (the `PlayerLocationSender` check-pairs action is the only one that comes twice in a row). Byte-identical out-of-line wrappers that `lea` the same two vtables exist twice (`_forEachClientPlayerPair`), so a recipe on the wrapper matches twice: anchor on a unique call site (`Level::_subTick`).

### In IDA

1. For objects BDS owns, group them by vptr on the last RTTI build and the new one, then map each vtable to a class through a virtual whose result is fixed per class: every `Recipe` class but `ShapedRecipe` and `ShapelessRecipe` returns a fixed `mce::UUID` from `getId()`, and `isShapeless()` separates those two. Fail loudly when one name would belong to two vtables.

### Confirm

1. A vtable found by structure alone matches the slot count and slot bodies in the named database of an earlier build (`VanillaGameModuleServer` kept its 11 slots, slot 4 unchanged, across the RTTI cut).
