# The C++ object behind a packet

A packet's vtable, constructors, payload layout and Endstone's model of it. The network protocol version, the protocol-docs diff and variant tags are in [wire.md](wire.md).

- The payload is the `<Name>Payload` sub-object that holds a packet's members after the `Packet` base.
- `SerializationMode` is the 4-byte packet member that chooses cereal or hand-written serialization. Read its enumerator values from `src/bedrock/network/packet/cerealize/core/serialization_mode.h`, checked against the target build.

## A packet's vtable, constructor, id and serialization mode

### With capstone

1. The `"<Name>Packet\0"` literal is always present, and its single `.text` rip-relative `lea` lands on `getName`. With only the binary, `getId`, `getName`, `getSerializationMode` and `setSerializationMode` sit as one contiguous aligned stub cluster in the packet's translation unit, so the stubs next to `getName` give the packet id (`mov eax, imm32; ret`) and the `SerializationMode` offset (`mov eax,[this+OFF]` and `mov [this+OFF],reg`). `getId` sits before `getName` as often as after.
   - On Windows, when only `getId` and `getName` sit by the literal, the mode stubs are dropped or folded: they are leaves outside `.pdata`, so a function-range filter drops them, and ICF folds `mov eax,[rcx+OFF]; ret` across every packet that shares `OFF`, so the folded copy lives elsewhere. Take the mode accessors from their `Packet` vftable slots, where an earlier slot can hold an ICF twin of the getter (MSVC spends one destructor slot where Itanium spends two). Where `OFF` is unique to the packet the cluster holds all four stubs. On Linux the cluster sits beside the literal.
2. The packet id is also `id` in protocol-docs `packets/<Name>.json`. In the binary, `Packet::getId()` is `mov eax, imm32; ret` (`B8 xx xx xx xx C3`) in its Linux vtable slot; on builds where cereal's `[cereal:packet]` binding omits the id, that immediate is the only source.
3. Tell cereal from hand-written. Before a packet's cereal migration, `getSerializationMode` and `setSerializationMode` are stubs: on Windows COMDAT-folded onto `disallowBatching`'s address, on Linux a literal `return 0` or nullsub. After it they read and write a new 4-byte `SerializationMode` member initialised to `CerealOnly`, whose offset equals the last store of the cereal manager's copy case.
4. Date a migration across two builds: a migrated packet carries a `<Name>Payload` type-name string and loses the field-label literals its hand-written `write` passed to the stream (`"DecorationUpdate Bit Field"`). Cereal display strings for member names exist in both eras and prove nothing. Settle the date by decompiling `write` in both builds.

### In IDA

1. From `getName`, take its data xref: that qword is a slot of the packet vtable. Walk back to the vtable start; its code xrefs give the constructor, the destructor, any inline builder and their callers, as `signatures` [function.md](../../../signatures/references/function.md), In IDA, item 7, describes.
   - A builder that moved off the packet onto the payload leaves the packet vtable's xrefs: anchor on the payload instead.
2. `MinecraftPackets::createPacket` is a jump table indexed by packet id: `table[id]`, then `make_packet<T>`, then `operator new`. A packet from the factory carries the receive-side `handler_`; a packet BDS builds on the stack leaves it null.
3. The factory's `make_shared` is a default-member map: it stores every member, PODs included, so one decompile gives the sentinel defaults (`dimension_type = -1`, `spawn_block_pos = INT_MIN` in all three coordinates) and the initial `SerializationMode`. A packet that keeps a hand-written `write` branch is built `SideBySide_LogOnMismatch`, not `CerealOnly`. Initialise Endstone's `serialization_mode` to the value the factory stores.
4. A cereal migration changes data only and leaves the vtable as it was; check the vtable separately ([vtable/find-and-diff.md](../vtable/find-and-diff.md)).

## A packet's payload layout

The payload's members, offsets, widths, base offset and size. Start from the protocol-docs diff ([wire.md](wire.md)) to know which packets changed. Techniques in order of preference:

### In IDA

1. A packet still in a side-by-side mode (`SideBySide_*` or `SemanticSideBySide_*`) keeps its hand-written `write`, the best member map: it reads every member at its real offset with the field's cereal name in the adjacent argument register, PODs and raw pointers included, and settles mid-struct insertions a destructor walk misses.
2. The cereal manager's copy case. After migration `write(BinaryStream&)` only builds a default `ReflectionCtx` and tail-calls the serializer, and `toString` is a stub before migration and reflection after, so the members come from the cereal manager. It is one switch-on-int function, a 5-case jump table, stored at construction (`*(obj+OFF) = <manager>` in the constructor or the `make_shared` builder) and referencing the packet vtable. Cases 1 and 2, copy and move construct, are a memberwise copy with exact offsets and widths; case 4, clone, is `operator new(SIZE)` then the copy and gives the size; case 0 (type descriptor, entt type name) and case 3 (compare) are layout-free.
   - Read the copy case in assembly, since Hex-Rays mixes pointer units (`v4[7]` against `*(v4+38)`) and hides widths. `movss [dst+off]` is a 4-byte float; `mov eax,[src+off]; mov [dst+off],eax` 4 bytes; `mov rax` 8 bytes; `movups xmm` a 16-byte block or an inlined sub-object; `movzx eax, byte [src+off]; mov [dst+off], al` 1 byte, and adjacent 1-byte stores at consecutive offsets a member that narrowed (a 4-byte enum to 1 byte); `lea [src+off]; lea [dst+off]; call <helper>` a non-trivial member (string, vector, `RedactableString`). An old member missing from the new copy's stores is removed.
   - A size check alone proves nothing: alignment rounding hides narrowed, vanished or added members ([layout/padding-and-widths.md](../layout/padding-and-widths.md), Tail padding and alignment, With the headers 3).
3. The cereal early-out of `writeWithSerializationMode` gives the payload base in one `lea`: on the cereal branch every cerealised packet tail-calls `serialize(ctx, this + N, stream)`, and `N` is where the payload starts on both platforms. It sits above the hand-written branch, so one decompile gives the base and every member offset with its cereal name.
4. An out-of-line constructor taking the payload by value is the complete member map. `make_shared` zeroes an N-byte payload on the stack and passes it, and every store reads `*(this + off + BASE) = *(payload + off)`, so the constant `dst - src` is the payload base. Store widths give sizes: `mov dword` the packed leading bools; `movups` plus `mov` pairs a 24-byte vector move; an 8-byte move plus a `0x80000000000000`-bit teardown a `Bedrock::StaticOptimizedString`. The trailing `operator delete` loop gives a vector member's element stride. Works on `CerealOnly` packets.
5. With a cereal-only `write`, the payload's own constructors map the members. Reach them from the `operator new(sizeof)` site, which also gives `sizeof`. A constructor stores every member, PODs included, and names each by the argument it comes from. Read more than one: an update-path constructor sets the scalars, a saved-data constructor fills the containers.
6. The `make_shared` zero-init ends at the payload's dsize: the factory zeroes `[object, dsize)` with aligned 16-byte stores plus one trailing unaligned store, so that store ends just past the last member, and an odd end means the last-declared member is 1 byte wide. This decides member order when two orders give the same `sizeof`.
7. Take names from the cereal registration and offsets from the constructor. The entt and cereal registration function names the payload type and each member with one `lea` per name and the length in `ecx`, in wire order.
   - Registration order is chosen independently of declaration order.
   - Read names from live-referenced cereal and entt registration strings; ICF-orphaned `currMetaMember()` strings have zero xrefs. Prove a type name that lacks RTTI through entt's one-shot type-id-to-name static initializer, matched to the code that iterates the container at its stride.
   - On Windows, a `mov [rsp+10h], rdx; push ...; lea rbp, [rdx+N]` block just before a function is an MSVC exception-handling funclet re-establishing the parent frame, so `N` is a stack offset, not a payload base. Per-member thunks for plainly stored members are generic entt meta wrappers; the offsets are in the constructor.
8. A member absent from the cereal registration can still gate the write. A migration drops an old bit-field from the wire but keeps it as the member deciding which optionals are engaged: each getter tests `payload->type & <bit>`, each setter ORs it back in on read. The registered list is the wire, not the live member set. The third and fourth `lea rax, sub_...` of a member's registration block are packet-specific accessor thunks carrying the member offset, element stride and presence condition. Read the gated accessor thunks before dropping a member that looks dead.
9. Name an unnamed payload sub-object from the offset of its own first owned member. The payload destructor's last call takes whatever is at payload+0; decompile that callee, find its first non-trivial teardown and match that offset against the last stable build's PDB record for the expected type. Corroborate by the callee's xref count: dozens for a binary-wide type, about three for a packet-local one. The name stays a guess, marked as [rules/bedrock.md](../../../../rules/bedrock.md), When a name is unknown, says, until a symbol confirms it.

### With the symbols

1. On Windows, the PDB carries every payload's layout: read it as [layout/size-and-offsets.md](../layout/size-and-offsets.md) describes under A class's size, With the symbols, and compare it with the derived model. A new member can grow one platform only ([layout/padding-and-widths.md](../layout/padding-and-widths.md), Tail padding and alignment, With the headers 3).

### Confirm

A cereal migration breaks layouts in three ways, whichever technique read them:

- A size delta that is exactly a tail append, while hooks read wrong members: the migration wraps the members in a payload and reorders them into wire order, and the tail `SerializationMode` accounts for the whole delta. Re-derive every offset from the copy or a constructor.
- `vec.front()` on a packet member is undefined behaviour on most paths: the migration hoists a scalar out of a container. Read the new member; the empty container is normal.
- The client breaks after Endstone edits one list of a packet: two separately serialised vectors are parallel arrays (BDS's constructor fills both from one `vector<pair<K,V>>` loop) and the reader trusts both lengths. Rewrite both together.

## Endstone's packet model

### With the headers

1. Model the `<Name>Payload` sub-object wherever BDS has one. When one packet shows the payload split, assume every `network/packet/*` has it. Where a payload starts against `Packet`'s tail padding on each platform is in [layout/padding-and-widths.md](../layout/padding-and-widths.md), Tail padding and alignment, With the headers 2; read `Packet`'s size from its assert in `src/bedrock/network/packet.h` and its Itanium `dsize` from a layout dump.
   - On Linux, flat members make the size assert short while Windows passes, or both pass while leading members sit low on Linux and read `Packet`'s uninitialised tail padding: a later 8-aligned member re-aligns and hides the shift from `sizeof`. Endstone then reads garbage such as NaN rotations.
   - An all-scalar payload has alignment 4 and packs at `Packet`'s `dsize` on Itanium, exactly where flat members land, so a missing wrapper can leave the layout right on both platforms. The head shift needs an 8-aligned member in the payload, and it moves only the members before the first one. Dump both models per target; the leading member alone misleads.
   - A shortfall of exactly 8 bytes, equal on both platforms: BDS rounds the payload up to its alignment before appending the packet-level `SerializationMode`, while a flat declaration packs the mode into the trailing `bool`'s padding, so every member is right except the mode. It happens when the flat model's leading member is already 8-aligned (a polymorphic type, a struct holding one 8-byte member).
2. Take a wire enum's width from protocol-docs ([enum.md](../enum.md)), and the `serialization_mode` value from A packet's vtable, constructor, id and serialization mode, In IDA 3.
3. A packet header holds layout: the `<Name>Payload` member, `serialization_mode` and a size assert. It overrides `getId`, `getName`, `write` and `_read` only when Endstone constructs and sends that packet by value, since an override emits the packet's vtable in Endstone's translation unit.
4. Assert each platform's size with `BEDROCK_STATIC_ASSERT_SIZE(<Class>, <windows>, <linux>)` (`src/bedrock/bedrock.h`), each number measured on its own platform.

### Confirm

1. Read the shortfall's direction: on one platform it is a head misalignment; an equal 8 on both is a missing wrapper at the tail. Run one `-fdump-record-layouts` per target over both candidate models (the command is in [layout/padding-and-widths.md](../layout/padding-and-widths.md), Tail padding and alignment, Confirm 1).
2. Cross-check the wire: protocol-docs `packets/<Name>.json` lists the serialised fields in order, and the cereal field set equals them, which maps copy offsets to names and flags added or removed fields. A field can leave the wire and the struct together, or appear. Cross-validate member by member against the bedrock-protocol schema; a bedrock-protocol model that matches the binary field for field, optional for optional, is a second independent derivation.
3. Before shipping a byte-level rewrite, capture a live packet ([wire.md](wire.md), A variant tag on the wire). It needs a running server and client: ask the user to run it now or defer it.
