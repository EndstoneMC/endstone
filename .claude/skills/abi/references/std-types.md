# Standard-library and vocabulary types

MSVC STL is the Windows standard library, libc++ the Linux one. A delta is the byte change of a size or offset between two builds. Gameplay event variants are in [event-variant.md](event-variant.md).

## A member's standard-library type from the binary

### With capstone

1. On Windows, read the constructor and destructor shapes, with capstone or in IDA:
   - `std::string`, 32 bytes: the constructor writes capacity 15 at +24, and the destructor frees the buffer when the capacity at +24 is 16 or more (`cmp qword ptr [x+0x18], 0x10; jb`), not on a high bit.
   - `Bedrock::StaticOptimizedString`, 8 bytes: the teardown tests bit 55, `0x80000000000000`, of the word (unverified).
   - `std::vector`, 24 bytes: the constructor zeroes three pointers; the destructor does `if (begin) operator delete(begin, end - begin)`.
   - `std::unordered_map` and `std::unordered_set`, always 64 bytes: the constructor sets the load factor `1.0f` (`0x3f800000`) at +0, mask 7 at +48 and bucket count 8 at +56, allocates a 128-byte bucket vector, and allocates the sentinel list node at the full node size, `operator new(16 + sizeof(value_type))`, 24 for `unordered_map<int, int>`. The destructor frees the bucket vector, then walks the list. The node size in the sentinel's `operator new` and in each `operator delete(node, N)` gives the value type.
   - `std::shared_ptr` and `std::weak_ptr`, 16 bytes, and `Bedrock::NonOwnerPointer<T>`, 24 bytes: the destructor decrements the use count at control block +8 (`lock dec dword ptr [ctl+8]`) and calls vftable slot 0, `_Ref_count_base::_Destroy`, then decrements the weak count at +12 and jumps through slot 1, `_Delete_this`. That release tells it from a 24-byte vector's sized delete.
   - `std::unique_ptr<T>`, 8 bytes: the destructor does `if (p) { ~T; operator delete(p, sizeof(T)) }`; a polymorphic `T` shows as a call through the destructor's vftable slot with `edx = 1`, the scalar deleting destructor. A raw pointer leaves the destructor untouched.
   - `std::function`, 64 bytes: the destructor calls a manager through a stored vtable.
2. On Linux, a new member shows in a destructor diff as an extra teardown beside its neighbour. libc++ `vector` (24), `shared_ptr` (16) and `NonOwnerPointer` (24) keep the Windows sizes. A libc++ `shared_ptr` release is `lock xadd` of -1 on `[ctl+8]`, a call through vftable slot 2, `__on_zero_shared`, then `__shared_weak_count::__release_weak`. Which teardown tells which member kind apart is in [layout/size-and-offsets.md](layout/size-and-offsets.md).

## A vocabulary type's size on each platform

### With the headers

1. Compare each member's type with this table:

| Type | Windows (MSVC STL) | Linux (libc++) |
| --- | --- | --- |
| `std::string` | 32 | 24 |
| `std::unordered_map`, `std::unordered_set` | 64 | 40 |
| `std::vector` | 24 | 24 |
| `std::shared_ptr`, `std::weak_ptr` | 16 | 16 |
| `Bedrock::NonOwnerPointer<T>` | 24 | 24 |
| `std::unique_ptr<T>` | 8 | 8 |
| `std::function` | 64, 8-aligned, callable pointer at +56 | 48, 16-aligned, 32-byte buffer, callable pointer `__f_` at +32 |
| `std::make_shared` control block header | 16 (`_Ref_count_obj2`) | 24 (`long` counters) |
| `std::mutex`, `std::recursive_mutex` | 80 | 40 |
| `std::shared_mutex` | 8 | 144 |
| entt `dense_set`, `dense_map` | 72 | 56 |
| `brstd` function storage alignment (`alignas(std::max_align_t)`) | 8 | 16 |
| `brstd::experimental::function` | 64 | 64 |
| `brstd::span` of dynamic extent, `brstd::cstring_view` | 16 | 16 |

MSVC sizes of Bedrock types: `BaseGameVersion` 32, `Core::Cache` 72, `AABB` 24, `mce::Color` 16, `HashedString` 56 (A vocabulary type that changed layout, below).

2. Declare the member as the header does, in one declaration for both platforms, and let each standard library lay out its per-platform difference (`std::string` and `std::unordered_map` sizes, the pointer order of `unique_ptr<T, std::function>`).
3. Derive every delta and offset per platform; only the verdict "changed" carries from one platform to the other. N added strings make `delta_win - delta_linux == 8 * N`.
   - A libc++ tail inferred with a 32-byte `std::function` compiles larger than measured: libc++ `std::function` is 48 bytes, its buffer alone 32. For `MapDataManager` such members sum to 320 against 280, and 280 is the offset of its second base, `IServerMapDataManagerConnector`; its Linux size is 288 (`src/bedrock/world/level/map_data_manager.h`).
   - A libc++ `std::function` member makes its class 16-aligned, which can keep the Linux offsets right while the Windows ones move: check the Windows offsets separately even when Linux matches (`MobEffectInstance` in [event-variant.md](event-variant.md), A gameplay event variant, In IDA 1).
4. Model a BDS `Core::*FileStream` member as [rules/bedrock.md](../../../rules/bedrock.md), Porting a declaration, says; both of its sizes are Linux ones.
5. Let each platform measure an entt container and assert both numbers: MSVC gives `compressed_pair<std::vector, empty>` 32 bytes, the empty base taking a padded slot of its own.
6. Empty members and `NO_UNIQUE_ADDRESS` are in [layout/padding-and-widths.md](layout/padding-and-widths.md).

## A `std::variant` member on each library

### With capstone

1. On Windows, MSVC stores `_Which` right after `max(sizeof(alternative))`: a `signed char` for up to 126 alternatives and a 2-byte `short` from 127, with -1 meaning valueless. BDS reads it with `movsx`, and for an 8-aligned variant with a 1-byte index it sits at `sizeof(variant) - 8`. A larger alternative moves `_Which`; an inserted or reordered alternative remaps the indices.
2. On Linux, libc++ stores a 4-byte `__index`, `-1` (`variant_npos`) meaning valueless; a destructor compares `[x + N]` with -1 before its jump table.

### With the headers

1. Mirror the full alternative list and the exact body of the size driver, the largest alternative. The other alternatives can be placeholders.
2. On Linux, libc++ starts the storage one alignment step in (+8 for an 8-aligned variant, +4 for a 4-aligned one) when any alternative, wherever it sits in the list, starts with a `std::optional` or a nested `std::variant`: the variant and that member share empty constructor and assignment bases, which need distinct addresses. An optional later inside an alternative leaves the storage at +0. `BlockChangeContext` is therefore 64 bytes on Linux and 56 on Windows, with the index at +0x18. Declare the variant as BDS does and let the compiler place the shift.
3. Measure a libc++ layout in the CI image, as [layout/padding-and-widths.md](layout/padding-and-widths.md), Tail padding and alignment, Confirm 1, describes.

### Confirm

1. A size assert on the class holding the variant, 56 and 64 for `BlockChangeContext`, catches a later shrink.

## A vocabulary type that changed layout

### With the symbols

1. Compare each widely embedded type with Endstone's model, in the PDB or in the headers once they arrive, then re-derive every class that holds a changed one by value: each by-value embedder moves at once.
   - `HashedString` became `variant<std::string, brstd::cstring_view>`, an owned string or a null-terminated view with a `std::string_view`'s layout: 56 bytes on Windows and 48 on Linux. On libc++ its index sits at 0x20 and its `sizeof` went from 0x28 to 0x30, so every element stride holding it grows by 8.
   - `GameRule::Value` went from a union to a variant (`GameRule` is 280 bytes on Windows and 240 on Linux); the PubSub `Connector` went from `std::function` to `brstd::move_only_function`; the `AttributeInstance` stride went from 128 to 136.
   - When `BlockStateInstance` shrinks from 32 to 24 bytes, `Block::getState` returns defaults and leaves stop decaying. Re-derive such a type and its users from the binary.

### With the headers

1. When a getter's return kind changes from a reference to a view or a value (`HashedString`'s `getStringView` and `getCStringView` return views where `getString` returned `const std::string &`; `SemVersion::asString` returns a `std::string`), return `std::string` by value from every Endstone accessor that returned a reference into the type (`getCanonicalName`, `getFullItemName`, `CreativeGroupInfo::getName`, `BlockType::getRawNameId`), and copy the view where a call site keeps an owned name (`std::string(formed->getStringView())` in the `LiquidBlockBase::_solidify` detour).
2. Re-read the type's special members too: a changed copy or move behaviour comes with the layout change.

### Confirm

1. Size asserts re-derived from both binaries hold for every embedder.

## Endstone's reconstructions of `brstd` and third-party types

### With the headers

1. Read the `brstd` containers from `../bedrock-headers/src/base/Platform/include/Platform/brstd/`. The dwarf2cpp dumps there are per-type template instantiations: infer the generic template from them. Endstone's copies are in `src/bedrock/platform/brstd/`.
2. Give `brstd::move_only_function` a real move constructor that moves through the stored `move_to`, and make it move-only. Copy `brstd::copyable_function` through `copy_to`. Heap targets go through `heap_target`. A bitwise move of a callback with an owning destructor frees it twice.
   - Shearing a sheep kills the Windows server with `0xC0000374`, heap corruption, when a hook moves an `Interaction`, which holds a `move_only_function`, out of `getInteraction` by value (`auto result = ORIGINAL(...); return result;`): the storage is copied bitwise and both copies destroy the callback. The move constructor fixes it.
3. Model a BDS `brstd::span` as Endstone's `brstd::span` (`src/bedrock/platform/brstd/span.h`), not as `gsl::span`: brstd's stores the data pointer first and the count second, gsl's the count first, so a span returned by value reads swapped. `BlockSource::fetchEntities` returns `ActorSpan`, a `brstd::span`, by value. A fixed-extent `brstd::span` holds the pointer alone. `brstd::cstring_view` is a `std::string_view` guaranteed null-terminated, with its layout.
4. Model a BDS `brstd::experimental::function`, such as `EntityRegistry`'s entity-invoke callbacks, as that type: a `std::function` in its place matches Windows by size and leaves each Linux callback 16 bytes short.
5. Keep expected-lite on its own implementation, as [rules/build.md](../../../rules/build.md), CMake, says: `Bedrock::Result` takes its layout and mangling from expected-lite's class.
6. Match the entt version BDS was built with for any entt type Endstone lays out; Endstone takes `entt/3.16.0` through `conanfile.py`. To pin the version, compare entt's `meta/node.hpp`, `core/any.hpp` and `container/dense_map.hpp` across the candidate range and take the newest commit before the BDS build date. When struct definitions are missing, the `lambda at .../entt/meta/meta.hpp:L:C` names in the binary fingerprint the commit, and a destructor's `dense_map` loop stride gives the node size.
7. A third-party wrapper member that changes call triviality (`gsl::not_null` in GSL 4.2.2) is in [parameters/by-value.md](parameters/by-value.md).
