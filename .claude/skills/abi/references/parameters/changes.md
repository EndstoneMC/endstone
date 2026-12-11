# A changed declaration and the hooked function

Finding a BDS function whose parameters or return changed while its key still resolves, and binding a hook to the right function. How a class travels by value is in [by-value.md](by-value.md).

## A declaration that changed behind its name

### With capstone

1. While re-cutting, diff the old and new prologue's argument marshalling and report each change with its offset: an added sret moves `this` from rdi to rsi on Linux; an extra xmm spill is a new float parameter; a reference parameter moving register is a reordered or inserted parameter. Re-cut from the relocated function, since register-save order changes across bumps (registers added, `rbp` moved to the front, xmm saves appearing and disappearing).
2. On SysV, an int parameter that becomes a float moves every later integer-class argument down one register; on MSVC the slots are positional, so only that one register becomes an XMM register. When a parameter changes from int to float, any int-to-float conversion in the callee disappears, callers load the argument into an xmm register, and a pattern that captured a later integer argument register on Linux now captures the one before it. Re-cut every pattern that captures an argument register after a scalar parameter changes class.
3. Count the live argument registers the body reads, an sret among them, to check a declaration's arity.
4. On Linux, read a function's real parameters from its body.
   - `this` and five integer arguments travel in registers, four when an sret takes the first.
   - After six pushes the first stack argument is at `[rsp + 0x38]` plus any `sub rsp`.
   - A class passed by invisible reference travels as its address in the next free slot.
   - A parameter added on the stack is easy to miss, and a detour that omits it forwards garbage and crashes.

### In IDA

1. A changed return type in `__PRETTY_FUNCTION__` confirms the function and marks the key stale. An RTTI type descriptor that embeds the mangled signature also names the new return type.

### With the headers

1. When BDS adds a trailing parameter to a function Endstone calls, update every Endstone caller as well as the hook, or BDS reads an undefined register. A caller with nothing to pass for a new pointer parameter passes `nullptr`.
2. A virtual can split into a non-virtual and a new virtual at the vtable's end: move the overrides of the old virtual to the new one.
3. Rule out the hook's own signature before blaming BDS: a hook whose declared return type or parameters differ from BDS's corrupts `this` exactly as a layout bug does. If the hook already called the original through `ENDSTONE_HOOK_CALL_ORIGINAL` with that `this` and returned, `this` is fine and the fault is a member offset ([layout/size-and-offsets.md](../layout/size-and-offsets.md)).

## `this` dropped, static or cloned

### With capstone

1. Whole-program optimisation can drop `this` from a non-virtual member whose body ignores it, and every argument then shifts down one integer register. On Linux the tell is `mov <reg>, rdi` where the old prologue had `mov <reg>, rsi`. Disassemble one call site per platform and count the argument registers. A real dropped `this` leaves the other parameters in order and unchanged in type.
2. On Linux, link-time argument promotion makes clones whose parameters are the values the header's pointers point to, with the loads hoisted into the caller. A function whose parameters are the pointees of the header's pointer parameters, loaded in its callers, is such a clone.

### With the symbols

1. A dropped `this` changes the key, so the config `name` changes as well as the pattern: Itanium `_ZNK...` becomes `_ZN...`, and MSVC loses the const code (`AEBAX`, private const member, becomes `CAX`, private static).

### With the headers

1. Declare the function `static` on the platform that dropped `this` ([rules/bedrock.md](../../../../rules/bedrock.md), Porting a declaration) and call the original as a static. BDS can drop `this` on both platforms.
2. On Linux, hook a header-faithful caller of an argument-promoted clone, or reimplement a pure leaf predicate 1:1 as the header declares it and drop the entry. Disassemble the compiled object next to the BDS body and compare them, then run the emulation differential under Confirm in `signatures` [inlined-and-folded.md](../../../signatures/references/inlined-and-folded.md). A clone's shape changes between releases: a later build can compile the normal const member again, and the clone's key then leaves the symbols.
3. A null-`this` guard in a hook holds only where its target compiles with `-fno-delete-null-pointer-checks` (`/clang:-fno-delete-null-pointer-checks` under clang-cl); otherwise clang and clang-cl delete it, even through `std::launder(this)`. Check the target's options on both platforms before relying on one. Write the guard as `std::launder(this) == nullptr`: a literal `this == nullptr` raises `-Wtautological-undefined-compare`, an error under `COMPILE_WARNING_AS_ERROR`.

## Mangling that hides or fakes a change

### With the symbols

1. MSVC encodes the return type, access, virtual-ness and `class` against `struct` (`V` against `U`); Itanium encodes none of these. Both encode the method's const-ness (`_ZNK` on Itanium) and the enclosing scopes. A Windows-only miss after a logic-neutral edit points at one of the MSVC-only parts. Fix the `src/bedrock` declaration, since the key is its `__FUNCDNAME__`, then both config names.
2. Itanium names of non-template functions omit the return type, so a return-type change leaves the Linux key, and often the pattern, untouched while the Windows key changes: diff the Windows keys of the two builds to find return-type changes, then check the Linux declaration by hand.
3. Diff each re-cut key against the previous version's. A qualifier-only change (`R`/`RK` on Itanium, `AEB`/`AEA` on MSVC) is a passing change even when the pattern still matches.
4. After a sweep, check each hooked entry's exact mangled string against the PDB publics ([rules/symbols.md](../../../../rules/symbols.md), Choosing the key); an entry missing from the publics needs the header diff.
5. A nested type that becomes global, or the reverse, changes the keys on both platforms (`_Z1gN1A1EE` against `_Z1g1E`, `W4E@A@@` against `W4E@@`); a PDB public name shows which scope BDS uses.
6. A type alias promoted to a struct changes every key that takes it even with the logic unchanged. Port the struct as [rules/bedrock.md](../../../../rules/bedrock.md), Porting a declaration, says; editing the config `name` alone leaves the declarations mangling the old way.
7. A pointer parameter against a reference parameter, or a `std::bitset<N>` that stays within 32 bits, changes only the key: rename it and keep the ABI as it is.
8. Use real type names in declarations where a PDB exists. A placeholder type, or a guessed access or virtual letter, gives a mangling the PDB lacks, and that entry silently falls back to its byte pattern. Write the signature from the header and let the compiler mangle it; compile the declaration and read it back with `llvm-nm`.
9. A key spliced from a factory's `__FUNCDNAME__` needs its back-references renumbered ([rules/symbols.md](../../../../rules/symbols.md), Choosing the key).

## A hook bound to the right function

### With capstone

1. On a bump, check with capstone or in IDA that each hook still resolves to the function its name says, return convention included. When BDS splits a function, a kept name and a re-cut pattern can land on the wrong half ([inlined-and-folded.md](../../../signatures/references/inlined-and-folded.md), In IDA 2).
2. When a wrapper changes meaning or BDS inlines the sink, hook the function every message passes through: the sink itself, or on a platform that inlines it, the function it is inlined into. A hook on a thin wrapper over the sink garbles lines.
3. On Windows, a detour on an ICF-folded address fires for every function folded there, so unrelated callers reach the hook. Several PDB publics at the target's RVA show the fold. Hook a unique caller instead, or check `this`'s vptr in the detour and forward every other caller to the original; [inlined-and-folded.md](../../../signatures/references/inlined-and-folded.md) In IDA 6 covers how folding happens and how to keep such an entry.
4. A hook on the wrong function often shows as clean misbehaviour with garbage arguments while the server keeps running. An access violation in an accessor points at a member offset instead.
