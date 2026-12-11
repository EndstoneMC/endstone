# Declaring and hooking virtuals

Cases in this file:
- Which declaration a slot is
- A class's virtuals declared so both ABIs match
- `this` through a secondary base
- Hooking a virtual
- Vtable emission and abstract classes

Itanium, MSVC, D1, D0 and the address point are defined in [find-and-diff.md](find-and-diff.md), which also locates and diffs vtables. A secondary base is any base after the first polymorphic base, so its subobject sits at a non-zero offset.

## Which declaration a slot is

The input is a slot number from a vtable diff, a crash, a PubSub lead or a hook ordinal; the output is the virtual it names in `src/bedrock`, on the platform at hand.

### With capstone

1. On Windows, check one virtual's index in a large table from the function alone. Find the function by a byte fingerprint of its body with member displacements wildcarded, locate the `.rdata` qword holding its address, and walk back while qwords are `.text` pointers (`capstone`, Strings and references); the distance is the index. Learn the constant offset between that index and Endstone's declaration count in the named database of the last build with a PDB, where a base that contributes only a virtual destructor adds 1, and apply it to the new build.
2. Anchor on a const and non-const overload pair returning the same `this+N` subobject: on Windows ICF folds the pair to one address, so it shows as two adjacent slots sharing one target.

### With the symbols

1. Before acting on a slot-numbered lead (a PubSub "slot 5 was restructured"), name the slots from the named database of the last build with a PDB, where proxy and manager virtuals are usually public even when the vftable is not, and confirm by `.text` address order, which follows declaration order. A raw slot number can name a `void` helper instead of the notification gate.

### With the headers

1. Count from an anchor, not from the top: count the class's and every base's declared virtuals, and require the predicted index of a virtual whose slot is known in both builds, such as a hooked one. Count the destructor as 2 slots on Itanium (D1, D0) and 1 on MSVC (the deleting destructor, at the destructor's own position: slot 8 in `Mob`, slot 0 in `Packet`), so Itanium slot N is MSVC slot N-1 for every slot after it. Count each overload as 1 slot, skip commented-out declarations and honour `#ifdef __linux__`. Derive each platform's index separately.
   - The `// N` slot comments in `src/bedrock` headers count the virtual destructor once, so every slot after it is one off on Linux.
   - `Actor`, `Mob` and `ServerPlayer` carry the Itanium destructor pair at slots 8 and 9: scan the first 20 slots for the D0 shape.
   - `_ZTV10BlockActor` has 28 slots, 2 destructors plus 26 virtuals. A packet's slots are in [../packet/payload.md](../packet/payload.md), A packet's vtable, constructor, id and serialization mode.
2. On Windows, MSVC groups same-name virtual overloads at the first one's position, in reverse declaration order. Declare overloads in source order and apply the reversal only to Windows slot numbers: in `src/endstone/runtime/bedrock_hooks/server_instance.cpp`, `ScriptActorGameplayHandler::handleEvent1` is ordinal 4 on Windows and 2 on Linux, and `handleEvent4` is 1 and 5.
3. When the cumulative count falls short, match local neighbours instead: decompile the few slots around the change and pair them with neighbouring declarations. A header may omit virtuals the binary has, and a `// ...`-truncated class stops early. Leave virtuals added in an undeclared tail undeclared.

### Confirm

1. The slot target's body does what the declared name says.

## A class's virtuals declared so both ABIs match

The input is a class to port or extend in `src/bedrock`; the output is every declared virtual at BDS's slot on Windows and Linux.

### With capstone

1. Compare the two platforms' vtables for a class with secondary bases: an interface override appears in the Itanium primary table, and on MSVC only in the secondary vftable.

### With the headers

1. Declare every base in header order, and every virtual of the class and of its interfaces in header order. A model that declares only the virtuals Endstone hooks, or omits a base, puts each declared virtual at a wrong slot. Detours by address and trampolines hide the error, and any virtual call through the model reaches the wrong function: `ServerNetworkHandler::_validateLoginPacket` modelled at primary slot 2 where BDS has 104; `LanThreadManager::SendLanBroadcastResponse` 6 against 17; `webrtc::Port::SendBindingErrorResponse` 0 against Itanium 19 and MSVC 18; `Level` faking the `BlockSourceListener` slots with Linux-only pure virtuals.
   - On Itanium an override of a secondary-base virtual also gets a new slot in the primary vtable; MSVC places it only in the secondary vftable. The `VanillaBlockActor` model declared `setChanged` and `isChanged` alone of its 43 interface overrides, so Itanium appended them after the 4 modelled `BlockActor` slots and `setChanged()` called primary slot 4, BDS's `saveItemInstanceData`. On Linux, campfire cooking, `Sign.set_line`, `Campfire.set_item`, `Lectern.page` and `BlockState.update` died with SIGSEGV inside `BlockActor::save`; the crash frames mapped into BDS, and Endstone's own disassembly showed `callq *0x20(%rax)`. Declare all base virtuals and every interface override in header order (with the full model `setChanged` sits at primary slot 65 and `IVanillaMain` slot 22), and call such a virtual through the interface on both platforms.
   - A base added or removed in front shifts every slot by its virtual count, and a detour then writes over another virtual's arguments: a heap abort, `malloc_consolidate(): invalid chunk size`, right after the pack stack when `GameModuleServer` lacked its `AppExtensionsNonOwner` base. Read the header's class line as well as its virtual list, and the primary vtable's slot count from a live object (`this` through a secondary base, In IDA 3). New bases with vtables appear in ordinary bumps (`ResourcePackLoader`, `IEducationOptions`), and a class can lose virtuals outright (`ComplexInventoryTransaction` lost its read and write virtuals).
2. Give each unnamed slot a placeholder, one declaration per slot, spelled as `rules/bedrock.md`, Declaring virtuals and When a name is unknown, says.
3. Check the virtual order, not header line numbers: a non-virtual neighbour takes no slot. A wrongly named or typed virtual at the right slot links, passes the size asserts and corrupts at run time (`Dimension::getDefaultBiome()` returning `HashedString` was BDS's `getDefaultBiomeId()` returning `BiomeIdType` at that slot). Declare only virtuals BDS has, and fix such a misreconstruction when you touch it.
4. Re-read a virtual's call sites when its data moves: after BDS moved a value into a component, the base slot returns a constant and the derived override that read the member is gone, so a value read through it turns zero. A member function can also become virtual (`ItemStackBase::operator bool` became slot 6, its vtable 8 to 9 slots), and a class can lose many virtuals at once (`BlockType` lost ten, 143 to 134 slots).
5. An Endstone class that BDS calls through its vtable (`EndstoneBatchedNetworkPeer` over `BatchedNetworkPeer`, `src/endstone/core/network/batched_network_peer.h`) matches that build's BDS vtable exactly: check it like a BDS class.

### Confirm

1. Offline, each declared slot's target body matches its name on both platforms, read with capstone or in IDA.
2. Running the scenarios that call the class's virtuals on Windows and Linux is a test run: ask the user to run it now or to defer it.

## `this` through a secondary base

The input is a virtual a class inherits from a non-first base, to hook, call or read members in.

Call the original of such a virtual per platform, as `rules/hooks.md`, Calling the original, says. With one member pointer on both platforms, the original `PistonBlockActor::tick` writes into `position_` instead of `tick_count_` on Windows, or over-adjusts `this` and crashes on a later tick on Linux; `NetherNet::LanThreadManager::SendLanBroadcastResponse`, whose `ILanDiscovery` base is a secondary base, needs the same split. The override makes clang emit a global non-virtual adjustor thunk (`_ZThn...`) in the runtime library, and `src/endstone/runtime/linux.cpp` skips `_ZTh`, `_ZTv` and `_ZTc` symbols so detour collection passes over it. Pass `endstone::detail::fp_cast` (`include/endstone/detail.h:71`, and `:90` for a const member) only non-virtual member pointers with zero `this` adjustment: it copies a member pointer's first 8 bytes as the code address, which drops Itanium's adjustment word and, for a virtual member on Linux, yields 1 plus the vtable offset.

### In IDA

1. Measure the shift before reading offsets: compare a member load shared by the handler and a function of the primary base. A Windows `NetEventCallback` handler of `ServerNetworkHandler` sees `this` at `SNH+0x10`, the `NetEventCallback` subobject, so its members read 0x10 off.
2. On Windows, a virtual introduced in a secondary base receives `this` already adjusted to that subobject, without a thunk, so its body addresses members at base-relative offsets; destructors are introduced in the primary base and get thunks. On Linux, Itanium passes the derived `this` and adjusts it in a non-virtual thunk (`_ZThn...`, shaped as [find-and-diff.md](find-and-diff.md), What changed in a vtable between two builds, With capstone 2, describes).
3. On Linux, subtract the primary vptr's value from the secondary vptr's value, take away 16 for the secondary sub-vtable's `offset_to_top` and typeinfo words, and divide by 8: the result is the primary vtable's slot count, the first base's slots plus the class's own, Itanium copies of secondary-base overrides included. A sibling base's insertion shows in an unrelated getter as a vcall displacement 8 off (`NetworkSystem`'s first base shrank from 15 to 7 slots while `NetworkEnableDisableListener` stayed at +0x10). A slot can itself be a thunk to another slot (`IDimension::shouldRenderClouds` at slot 3 is a thunk to slot 2).

### With the headers

1. Reconstruct the component interfaces as bases so the compiler adjusts `this`.

## Hooking a virtual

The input is a BDS virtual to hook; the hook must fire for every call and only for that method.

`vhook::create<N>` takes a raw slot index, bound as `rules/hooks.md`, Declaring and binding a hook, says: derive N for each platform through MSVC's overload reversal and the destructor count (Which declaration a slot is). A hook that installs and stays silent sits on a slot that moved: re-align the vtable ([find-and-diff.md](find-and-diff.md)) and re-derive the ordinal.

### With capstone

1. Check how BDS reaches the virtual before choosing the hook, with capstone or in IDA: the `E8` call index or `xrefs_to`. BDS devirtualises, so some callers call the body directly (`GameSession::tick` calls `Level::tick` directly). A detour on the body catches both kinds of call; a vtable-slot patch catches dispatched calls alone.

### Confirm

1. Each `vhook::create` ordinal's slot in the target build holds the hooked function's body on that platform, read with capstone or in IDA.

## Vtable emission and abstract classes

The input is a virtual or pure virtual added to a `src/bedrock` class; Endstone must compile and link on both platforms.

### With the headers

1. A pure virtual added to a base makes every by-value embedder abstract, and `field type '...' is an abstract class` appears far from the edit. A pure virtual destructor leaves embedders concrete, because the implicit derived destructor overrides it. Any other pure virtual needs an explicit override down the chain, declared where the headers put it; a class defined inside a `.cpp` sits in `bedrock-headers/src/.../<Name>.cpp`, so grep the `.cpp` files with the `.h` files.
2. A declared but undefined virtual is a link error only when a translation unit emits the vtable: the one that defines the class's key function, or, for a class with none, any that odr-uses a constructor or destructor. Itanium picks the key function per class: the first non-pure, non-inline virtual the class itself declares.
3. On Linux, defining a hooked virtual in a hook TU, with nothing undefined declared ahead of it in its class, makes it the key function: clang emits the vtable there, referencing undefined BDS functions, and only the Linux link fails (`CraftHandlerCrafting` with `~CraftHandlerBase` missing, `ExperienceOrb` with `Actor::~Actor` pure and bodiless, `MainChunkSource`, `CauldronBlock` with an inline `~BlockType` over forward-declared members, `Level`, `webrtc::Port`, `PistonBlockActor`). Declare, in the class itself and ahead of the hooked virtual, its destructor, and leave it undefined: it becomes the key function and no Endstone TU emits the vtable. `NetworkSystem` declares `~NetworkSystem() override;` at `src/bedrock/network/network_system.h:51`, ahead of its hooked `onNewIncomingConnection` (`rules/hooks.md`, Declaring and binding a hook).
   - Defining `Actor::~Actor()` in Endstone breaks the compile on both platforms: it instantiates the destructors of `unique_ptr` members whose pointees are only forward-declared. Declare the derived class's destructor instead, as in step 3.

### Confirm

1. Before paying for a full compile, run `llvm-nm` on the objects a previous compile left and grep the mangled vtable name: the objects that list it are the ones that emit it.
2. Or compile a probe `.cpp` that constructs the type with `-c` and run `llvm-nm -u` on it. It proves the check is sensitive and lists the other declaration-only symbols the vtable already needs; when those already exist in a tree that links, the new declaration is safe. A one-TU compile is a cheap check, not a test run.
3. On Linux, after the fix, the hook TU's object defines the detour and leaves the class's `_ZTV` to BDS.
