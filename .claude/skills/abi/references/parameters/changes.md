# A changed declaration and the hooked function

Finding a BDS function whose parameters or return changed while its key still resolves, and binding a hook to the right function. How a class travels by value is in [by-value.md](by-value.md).

## A declaration that changed behind its name

### With capstone

1. While re-cutting, diff the old and new prologue's argument marshalling and report each change with its offset: an added sret moves `this` from rdi to rsi on Linux; an extra xmm spill is a new float parameter; a reference parameter moving register is a reordered or inserted parameter. Re-cut from the relocated function, since register-save order changes across bumps (registers added, `rbp` moved to the front, xmm saves appearing and disappearing).
2. On SysV, an int parameter that becomes a float moves every later integer-class argument down one register; on MSVC the slots are positional, so only that one register becomes an XMM register. When `Mob::knockback`'s damage changes from int to float, the callee's `cvtsi2ss` goes and callers pass a float zero with `xorps`; the Linux pattern's `49 89 CF` (`mov r15, rcx`) becomes `49 89 D7` (`mov r15, rdx`), and the Windows `44 89 C3` (`mov ebx, r8d`) goes. Re-cut every pattern that captures an argument register after a scalar parameter changes class.
3. Count the live argument registers the body reads to check a declaration's arity. `VanillaBlockActorFactory::createBlockActor`, the body with a 62-way jump table, reads three live argument registers, sret plus two, so it takes two parameters and a leading `BlockActorType` is spurious.
4. On Linux, read a function's real parameters from its body.
   - `this` and five integer arguments travel in registers, four when an sret takes the first.
   - After six pushes the first stack argument is at `[rsp + 0x38]` plus any `sub rsp`.
   - A class passed by invisible reference travels as its address in the next free slot.
   - A parameter added on the stack is easy to miss: `GameModuleServer::initializeBehaviorStack` gains `std::optional<std::string> worldId` by invisible reference, and a detour that omits it forwards garbage and crashes.

### In IDA

1. A changed return type in `__PRETTY_FUNCTION__` confirms the function and marks the key stale. An RTTI type descriptor that embeds the mangled signature also names the new return type: the descriptor for `ServerInstance::initializeServer` names its 32-byte `ServerInitResult` return.

### With the headers

1. When BDS adds a trailing parameter to a function Endstone calls, update every Endstone caller as well as the hook, or BDS reads an undefined register. When `Recipe::itemValidForRecipe` gains a pointer-to-const `CraftingContext` parameter, a caller with no context passes `nullptr`.
2. A virtual can split into a non-virtual and a new virtual. `ActorDamageSource::getDeathMessage`, a const virtual taking a `std::string` by value and an `Actor *`, becomes a non-virtual taking the string by const reference, plus a virtual `_getDeathMessageInternal` at the vtable's end, so overrides of the old virtual move to `_getDeathMessageInternal`.
3. Rule out the hook's own signature before blaming BDS: a hook whose declared return type or parameters differ from BDS's corrupts `this` exactly as a layout bug does. If the hook already called the original through `ENDSTONE_HOOK_CALL_ORIGINAL` with that `this` and returned, `this` is fine and the fault is a member offset ([layout/size-and-offsets.md](../layout/size-and-offsets.md)).

## `this` dropped, static or cloned

### With capstone

1. Whole-program optimisation can drop `this` from a non-virtual member whose body ignores it, and every argument then shifts down one integer register. On Linux the tell is `mov <reg>, rdi` where the old prologue had `mov <reg>, rsi`. Disassemble one call site per platform and count the argument registers. A real dropped `this` leaves the other parameters in order and unchanged in type.
2. On Linux, link-time argument promotion makes clones whose parameters are the values the header's pointers point to, with the loads hoisted into the caller. A clone of `PlayerLocationSender::_shouldSendPositionPacket` takes the viewer position in rdi, the dimension value in esi, the spectator flag in dl, two pointers in rcx and r8 and the simulation distance in xmm0. That shape is a clone: its parameters change type as well as register.

### With the symbols

1. A dropped `this` changes the key, so the config `name` changes as well as the pattern: Itanium `_ZNK...` becomes `_ZN...`, and MSVC loses the const code (`AEBAX`, private const member, becomes `CAX`, private static).

### With the headers

1. Declare the function `static` on the platform that dropped `this` ([rules/bedrock.md](../../../../rules/bedrock.md), Porting a declaration) and call the original as a static. `LeavesDecayEvent` crashes on Linux when `LeavesBlock::_die` keeps its `this`. BDS can drop `this` on both platforms: the Windows caller of `CauldronBlock::_useInventory` passes the player in rcx, the held stack in rdx, the replacement in r8 and the count in r9d, and the block pointer is gone.
2. On Linux, hook a header-faithful caller of an argument-promoted clone, or reimplement a pure leaf predicate 1:1 as the header declares it and drop the entry. Disassemble the compiled object next to the BDS body and compare them, then run the emulation differential under Confirm in `signatures` [inlined-and-folded.md](../../../signatures/references/inlined-and-folded.md). A clone's shape changes between releases: a later build can compile the normal const member again, and the clone's key then leaves the symbols.
3. clang and clang-cl delete a `this == nullptr` check, even through `std::launder(this)`, unless the target compiles with `-fno-delete-null-pointer-checks` (`/clang:-fno-delete-null-pointer-checks` under clang-cl). `endstone_runtime` passes it on Linux only (`src/endstone/runtime/CMakeLists.txt:77`), so a null-`this` guard in a hook holds on Linux and is deleted on Windows. A literal `this == nullptr` raises `-Wtautological-undefined-compare`, an error under the target's `COMPILE_WARNING_AS_ERROR` (`CMakeLists.txt:66`), so only the laundered comparison compiles there.

## Mangling that hides or fakes a change

### With the symbols

1. MSVC encodes the return type, access, virtual-ness and `class` against `struct` (`V` against `U`); Itanium encodes none of these. Both encode the method's const-ness (`_ZNK` on Itanium) and the enclosing scopes. A Windows-only miss after a logic-neutral edit points at one of the MSVC-only parts. Fix the `src/bedrock` declaration, since the key is its `__FUNCDNAME__`, then both config names.
2. Itanium names of non-template functions omit the return type, so a return-type change leaves the Linux key, and often the pattern, untouched while the Windows key changes: diff the Windows keys of the two builds to find return-type changes, then check the Linux declaration by hand.
3. Diff each re-cut key against the previous version's. A qualifier-only change (`R`/`RK` on Itanium, `AEB`/`AEA` on MSVC) is a passing change even when the pattern still matches: `SayCommand::_sendMessage`'s filtered message went from `std::optional<std::string>` by value to `const std::optional<std::string> &`, Linux `...ENS0_8optionalIS6_EE...` becoming `...ERKNS0_8optionalIS6_EE...` and Windows `V?$optional` becoming `AEBV?$optional`.
4. After a sweep, check each hooked entry's exact mangled string against the PDB publics ([rules/symbols.md](../../../../rules/symbols.md), Choosing the key); an entry missing from the publics needs the header diff.
5. A nested type that becomes global, or the reverse, changes the keys on both platforms (`_Z1gN1A1EE` against `_Z1g1E`, `W4E@A@@` against `W4E@@`); a PDB public name shows which scope BDS uses.
6. A type alias promoted to a struct changes every key that takes it even with the logic unchanged (`DimensionType` from `AutomaticID<Dimension, int>` to a struct). Port the struct as [rules/bedrock.md](../../../../rules/bedrock.md), Porting a declaration, says; editing the config `name` alone leaves the declarations mangling the old way.
7. A pointer parameter against a reference parameter, or a `std::bitset<N>` that stays within 32 bits (`std::bitset<4>` to `std::bitset<ArmorSlot::_count>`), changes only the key: rename it and keep the ABI as it is.
8. Use real type names in declarations where a PDB exists. A placeholder type, or a guessed access or virtual letter, gives a mangling the PDB lacks, and that entry silently falls back to its byte pattern. Write the signature from the header and let the compiler mangle it; compile the declaration and read it back with `llvm-nm`.
9. A key spliced from a factory's `__FUNCDNAME__` needs its back-references renumbered ([rules/symbols.md](../../../../rules/symbols.md), Choosing the key).

## A hook bound to the right function

### With capstone

1. On a bump, check with capstone or in IDA that each hook still resolves to the function its name says, return convention included. When BDS splits a function, a kept name and a re-cut pattern can land on the wrong half ([inlined-and-folded.md](../../../signatures/references/inlined-and-folded.md), In IDA 2). A `_loadMapData` hook that lands on `_deserializeMapData` takes the `unique_ptr` it returns through a hidden pointer for the map: the map is never null, the map id comes from the caller's stack and every deferred `MapInitializeEvent` task re-queues itself.
2. When a wrapper changes meaning or BDS inlines the sink, hook the function every message passes through; a hook on a thin wrapper over `BedrockLog::LogDetails::_log` garbles lines. On Windows the sink is `LogDetails::_log`, reached from the free `BedrockLog::log_fmt`, taking the function name as a `std::string_view` and the formatted `std::string` by value as its seventh argument. On Linux `_log` is inlined into `LogDetails::log_fmt`, which takes `fmt::basic_format_args`, so the hook sits there and formats the message itself (`src/endstone/runtime/bedrock_hooks/bedrock_event_logger.cpp:30-42`). Both recipes anchor on the `"{}:{:03}"` timestamp literal.
3. On Windows, a detour on an ICF-folded address fires for every function folded there, so unrelated callers reach the hook. Several PDB publics at the target's RVA show the fold. Hook a unique caller instead, or check `this`'s vptr in the detour and forward every other caller to the original; [inlined-and-folded.md](../../../signatures/references/inlined-and-folded.md) In IDA 6 covers how folding happens and how to keep such an entry.
4. A hook on the wrong function often shows as clean misbehaviour with garbage arguments while the server keeps running. An access violation in an accessor points at a member offset instead.
