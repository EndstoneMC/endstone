---
paths:
  - "src/bedrock/**"
---

# Reconstructed BDS types

BDS's declaration is what the headers, the PDB and the target binary give for the target build, each settling what `abi` `references/headers.md` "What the headers settle" assigns it; before the symbols arrive, the target binary and the named database give it. Marker spellings (`TODO(fixme)`, `// Endstone`, the inline-overload marker, the `// ...` truncation marker) are in `rules/comments.md`.

## Adding a header

- Mirror BDS's folder layout under `src/bedrock`: one snake_case header per type, `#pragma once`, includes rooted at `bedrock/...`. A BDS type Endstone needs gets its own header, included wherever the type is used, and each header includes what it uses.
- Make every header self-contained. Check it with a one-line translation unit that includes it, compiled with clang-cl `/Zs`, `-ferror-limit=0` and the flags from a `FAILED:` line of the build log, which carry `-DNOMINMAX` and `-DWIN32_LEAN_AND_MEAN`; or build one object: `ninja -C build/RelWithDebInfo src/bedrock/CMakeFiles/bedrock.dir/<path>.cpp.obj`. When a header's includes change, compile every header in its directory: a header that relied on a transitive include fails with `no template named 'X'` plus `static_assert` size failures in a file nobody touched.
- Add every forward declaration to `src/bedrock/forward.h` in its group (the `endstone` block, `// Classes`, `// Enums`, `// Nested Classes and Namespaces`, `// Template Classes`), alphabetical within it, with BDS's `class` or `struct` tag, which MSVC mangles. Delete a forward declaration once BDS drops its type and `src/bedrock` and `src/endstone` stop using it; fix any remaining use first.

## Porting a declaration

- Match BDS's declaration exactly: `class` or `struct`; return and parameter types, reference against pointer (`SubChunkStorage::getElement` returns `const Block &`); `const`; member type and order; virtual count and order; vocabulary types (`brstd::function_ref<void(const T &)>` for a callback); template form, with default template arguments copied verbatim (`brstd::bitset`'s word type defaults to `unsigned int`) and every explicit argument kept; enum underlying type.
- When Linux clang dropped a `this` or a parameter by dead-argument elimination, declare that platform's version `static` under `#ifdef`, but first check whether the member's own symbol is a const thunk that tail-jumps to a helper (`mov rdi, rsi; jmp <helper>`): then the member keeps its `this`, so declare it unchanged on both platforms and hook the thunk, as `LeavesBlock::randomTick` in `world/level/block/leaves_block.h` does. When both platforms dropped `this`, declare both `static` and mark it `// Endstone: non-static const -> static`, as `LeavesBlock::_die` does.
- When porting from the headers or a Linux declaration, write `unsigned long` as `std::uint64_t`, inside template arguments too.
- Model a reference member as `T &` with a user-declared, undefined constructor. Declare the constructor of a class with a `const bool` member too, which `-Wuninitialized` requires.
- Model real pointee types (`std::unique_ptr<Bar>`, `Bar *`, function pointers) and forward-declare them. Declare a pointee Endstone never dereferences as an empty `class Foo {};` in `forward.h`, since `std::unique_ptr` needs a complete type. Model a BDS `Core::*FileStream` member as its real chain, `std::iostream` plus `FileStdStreamBuf`: libc++'s `std::fstream` is 0x158 bytes against the real 0x130.
- Size a bitset or array indexed by an enum from the enum's sentinel, or `magic_enum::enum_count<E>()` when it has none.
- Follow BDS's structure: when BDS adds a base class, add its header, re-parent and move the shared members into it; when a type alias becomes a struct, make Endstone's a real struct, replace every use and delete the alias header; when a class becomes a handle, model a `Body` or `Impl` struct plus one pointer and keep the accessor signatures.
- When BDS removes a class and grep shows nothing uses it, `git rm` its header together with its `bedrock_hooks/*.cpp`, its `CMakeLists.txt` entries, its entries in both configs and every dependent declaration; then grep the class name again.
- Fix what each change breaks: a member rename breaks call sites outside `src/bedrock`; an added pure virtual makes derived classes abstract; a new `const` or reference member deletes the default constructor; a pImpl conversion breaks every by-value embedder until its special members are declared and defined in the sibling `.cpp`.
- Name members in snake_case, with a trailing `_` when private or protected (`mVal` becomes `value_`, `mUse3DBiomeMaps` becomes `use_3d_biome_maps_`). Keep BDS's camelBack method names and its function and enumerator names.
- Keep enumerators in BDS's order, since the values go on the wire: insert a new one at its position and shift the rest. Ignore enumerators BDS appends after the last one Endstone declares.
- Write a packet header as `abi` `references/packet/payload.md` "Endstone's packet model" says.

## Laying out members

- Declare real-typed members and let the compiler place them, since the Windows and Linux ABIs differ; give what cannot be named a placeholder ("When a name is unknown"). Gate no byte stand-in (`std::byte x[N]`) on the platform: declare a member whose layout differs per platform with its real type. Declare every data member at BDS's position, since a member Endstone reads needs every offset before it right, and the methods, statics and nested helpers Endstone uses.
- Every class except a truncated one carries `BEDROCK_STATIC_ASSERT_SIZE(Class, sizeWindows, sizeLinux)` from `bedrock/bedrock.h`. Before adding one, grep the class for an existing assert, the macro or a raw `static_assert(sizeof(X) == N)`, and replace a raw one with the macro: a stale raw assert beside a new one fails with a number nobody typed.
- Mark an empty member `NO_UNIQUE_ADDRESS` (`bedrock/platform/brstd/associative_adapter.h`): MSVC ignores plain `[[no_unique_address]]`.
- Truncate a type after the last member Endstone reads, with the truncation marker, when BDS allocates and destroys it itself, such as a packet from `createPacket`.
- Write each declaration by hand; a dumped struct is under the NDA in CLAUDE.md.

## Declaring virtuals

- Mirror BDS's vtable order: an added, removed or reordered virtual shifts every later slot. Declare a virtual Endstone does not define as pure (`= 0`), even where BDS's is not, except a hooked class's destructor (`rules/hooks.md` "Declaring and binding a hook"); each such line is one slot whatever its parameters. Check each virtual's slot index against the binary: a wrongly named virtual at the right slot links and calls the wrong function.
- When a vtable change is confirmed on one platform only, put its placeholder under that platform's `#ifdef` (`#ifdef __linux__`), so the other platform's slots stay put.

## Reimplementing a body

- Leave a member function Endstone does not call declared and undefined, and delete a reimplemented body once no Endstone code calls it, keeping its declaration.
- Leave undefined any body, hash, constructor or constant the decompile does not show: a guessed one fails silently, an undefined one fails to link. Assert no EnTT component's `entt::type_hash<T>::value()`: it hashes the compiler's spelling of the type name, which differs per platform.
- Reach a BDS function or global Endstone does not reconstruct through `BEDROCK_CALL`, `BEDROCK_CTOR` or `BEDROCK_VAR` (`bedrock/symbol.h`).
- Reimplement a BDS function 1:1 from its decompile at the target version, in a `.cpp` beside its header: the same steps, order, checks and error codes, integer widths and masks, branch taken, initialisation and overflow guards, and BDS's limits, such as book and item-meta limits, where its control flow applies them. Then delete the symbol entries it replaces in both configs. Match BDS's call path as well as its result: the same container method (`flat_set::find` through a transparent comparator) and the same callee (`Actor::isSwimming` reads `SynchedActorDataAccess::getActorFlag(ctx, 57)`).
- Keep a difference from the named decompile whose intent is shown: the commit or issue that introduced it, an Endstone feature relying on it, or an existing `// Endstone` reason. Fix every other body that differs.
- Copy an aliased id or key to a local before a loop that frees its storage.
- Qualify virtual calls inside a reimplementation (`Base::f()`): an unqualified call dispatches through Endstone's vtable, at the wrong slot on Itanium. Stub a virtual override of a class Endstone never constructs with `unreachable()`: BDS's own vtable serves the call.
- Reach BDS name tables and their bounds through BDS's own functions: `CommandRegistry::symbolToString` reads static tables whose non-terminal bound grows between builds, in an order other than the `HardNonTerminal` enum's.
- Before reimplementing a body to avoid a new symbol, list its callees and inlined member reads on forward-declared, symbol-less types: each needs a layout or a symbol of its own.
- A reimplemented body that only hands a packet to a sender builds it with `MinecraftPackets::createPacket` and fills its payload. Call a BDS body that builds a packet on the stack for another use through its symbol.
- When BDS inlines an overload, so it has no symbol, and Endstone defines it inline, give it the inline-overload marker.
- Change a shared template's representation (`WeakPtr`) on evidence about the template; a change seen through one member (`Item::block_type_` as a raw pointer) belongs to that member.

## When a name is unknown

When BDS's declaration does not name it, give it a placeholder of exact size, position and slot count:

| What cannot be named | Placeholder |
| --- | --- |
| an 8-byte member at hex offset `<off>` | `void *unknown_<off>_;` |
| a 24-byte `NonOwnerPointer` | `Bedrock::NonOwnerPointer<void *>`, since `NonOwnerPointer<void>` fails to compile through `void& operator*()` |
| a 64-byte map | any real `std::unordered_map<K, V>` |
| a member proven on one platform only | `std::byte x[N]`, with `alignas` when needed |
| a virtual | `virtual void unknown<slot>() = 0;`, named after its slot in the new build |
| an event variant alternative | `UnknownPlayerEventN`, N its variant index |
| a guessed parameter | `a1`, `a2`, unmarked |

- Give an inferred shape a placeholder from the table: "returns a nested optional" proves the slot and the return kind, not the identity. Mark every other name you invent with the `TODO(fixme)` marker. When BDS's declaration gives the real type, replace the placeholder and delete its `TODO(fixme)`, even when the placeholder has the same ABI (`void *[4]` for two smart pointers).

## Endstone's own code

- Fence a multi-line Endstone addition with the `// Endstone` begin and end markers. When porting a type from BDS's declaration, keep its hand-written helpers and their `// Endstone` markers. Put invented plumbing, such as a `thread_local` scope, in its hook file's anonymous namespace (`rules/hooks.md` "Inside a detour").
- When a struct only Endstone fills and drains differs from BDS's, keep its released behaviour and name the difference in the commit message.

Before changing a virtual, a member, a size assert, a truncation, a parameter or return type, an enum, a packet payload or an event variant, invoke `abi`.
