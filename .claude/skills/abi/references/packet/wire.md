# What the client sees on the wire

The network protocol version, the per-build wire diff and variant tags. The C++ object behind a packet is in [payload.md](payload.md).

- The network protocol version is `SharedConstants::NetworkProtocolVersion`, the number client and server compare when a player connects; Endstone keeps it in `src/bedrock/shared_constants.h`.
- protocol-docs is `EndstoneMC/protocol-docs`, the JSON dump of every cerealised packet, type and enum, one branch per update line.
- A cerealised packet is one BDS serialises through its cereal reflection rather than a hand-written `write`.

## The network protocol version

Its value for a new build.

### With capstone

1. Disassemble `ServerNetworkHandler::_validateLoginPacket` with capstone and collect every `cmp` immediate; the network protocol version is one of them. Both `scripts/configs/windows.toml` and `linux.toml` hold an entry for the function. The number is compared at two sites on Windows and one on Linux. Run the method on the previous build first and require it to print the value already in `shared_constants.h`, then trust it on the new build.
   - Mojang re-bases the numbering instead of incrementing it (1001 to 2168 between two update lines) and can raise it on a hotfix with an unchanged wire (2168 to 2169), so the right value can be any number. The binary leaves a re-base unmarked; reproducing the old value is the guard. Bound the immediates loosely, such as 900 to 3000, let the compare structure pick, and widen the window when it misses every compare. After a re-base, review what assumed small monotonic steps: version-gate tables and bedrock-protocol `since=` boundaries.
   - Counting a candidate's raw dwords across `.text` gives thousands of hits from unrelated constants. Read only the compares inside `_validateLoginPacket`.
2. Corroborate from other code, before the symbols arrive. Scan the executable segments for the compare idiom itself, `cmp [reg+0x30], imm32`, then `jge`, then the disconnect-reason store, with the immediate wildcarded. The idiom scan and the README (The network protocol version, Confirm 1) settle the number.

### Confirm

1. The `Network Version` line of the protocol-docs README on the build's branch. It is `constraints.minimum`, equal to `maximum`, of `RequestNetworkSettingsPacket`'s first field `ClientNetworkVersion` (`int32_be`) in `packets/RequestNetworkSettingsPacket.json`. bedrock-protocol reads the number the same way and models previews before the stable build ships, so the number is often known before day 0.
   - A branch names an update line, not a release, and its README moves as previews land. When the README number differs from the binary, its `Minecraft Version` line names a different build: fetch, re-read the README, check `Minecraft Version` and pin the commit you read.
2. On a running server, a NetherNet LAN discovery response carries BDS's own number: BDS fills `NetherNetServerLocator::ServerData` with it, and Endstone's `SendLanBroadcastResponse` hook passes it to `ServerListPingEvent` and writes it back unchanged (`src/endstone/runtime/bedrock_hooks/lan_thread_manager.cpp:89-99`), so a plugin reads it as `network_protocol_version` on a LAN ping. It needs a running server and a client on its network: ask the user to run it now or defer it. The `protocol` field of `GET /v1/join` echoes Endstone's own `SharedConstants::NetworkProtocolVersion` (`src/endstone/runtime/bedrock_hooks/nethernet_transport.cpp:76`, `src/endstone/core/server.cpp:509-511`), so it checks Endstone's number against itself.

## What changed on the wire

Every packet, type and enum whose wire changed between two builds, read before opening a binary.

### With capstone

1. Before opening a binary, diff the protocol-docs branches in the clone beside the repository, `../protocol-docs`. Branches are named `r<minor>_u<patch/10>`: 1.26.70.x is `r26_u7`, 1.27.0.x is `r27_u0`. The clone is a `blob:none` partial clone whose checkout and refs go stale, so `git fetch` first, then run `git diff origin/r26_u<prev> origin/r26_u<new> -- packets types enums` and read single files with `git show origin/<branch>:<path>`. Intersect the changed set with the packets and types Endstone declares under `src/bedrock/network/packet/`: a changed packet points at the payload to re-measure ([payload.md](payload.md)), a changed enum at its width or values ([enum.md](../enum.md)).
   - Many packets differ while their structs stay when the dump format churns, as when one release drops the unnamed `{"type": "bool", "value": true}` member-present literal everywhere. Set aside a packet whose whole diff is such lines.
   - Every enum value differs in case because older branches carry the lowercase wire spelling and current ones the declared spelling (`MemberDescriptor::mOriginalEnumName`). Compare `enums/` case-insensitively across branches.
   - An unchanged dump proves nothing about the encoding. Reflection misses compile-time `TypeSchema` specialisations (a `std::array<signed char, N>` moved to the blob path, which writes a `uvarint` length, while names and descriptors stayed); a hand-written packet is absent from the dump; a shared type's entry covers only cereal call sites. Check a capture when a field's bytes matter.
   - A dump generation can render a wire type wrong although the dump succeeded: signed enums printed as `uvarint32` instead of `varint32`, a serialize-as type printed as its string alternate, a tagged variant's tag member printed as the selector, const selectors printed as fields. For an encoding question, as opposed to a name, cross-check against a codec exercised live (bedrock-protocol, CloudburstMC, gophertunnel) or a capture.
2. Read a packet file. `packets/<Name>.json` holds `id`, `name`, optional `notes` and `fields` in wire order; `types/<Name>.json` holds `name` and `fields`; `enums/<Name>.json` holds `name` and `values` of `{name, value}`. `:`, `<` and `>` in names become `_`. A field carries `name` (absent on a literal), `type` (a wire type, a type name, `{switch, cases}` or `{key, value}`), `enum`, `repeat` (a number for a fixed extent, the prefix's wire type for a dynamic one), `constraints`, `value`, `optional` and `deprecated`.
3. Read a wire type.
   - `bool`; `int8`/`uint8` for any one-byte member; `int16`/`uint16` for two-byte members, even with the Compression trait.
   - `[u]varint32`/`[u]varint64` for four- and eight-byte members with Compression, otherwise `[u]intN`, with `_be` for BigEndian.
   - Array prefixes are `uvarint32`, or `uint32`/`uint32_be` with NoSizeCompression.
   - A cereal variant's selector is the alternative index as `uvarint32`, never its tag member; cereal const selectors appear as `value` literals.
4. A packet present in protocol-docs is cerealised. A packet missing from it is written by hand, and its widths come from its hand-written `write` ([payload.md](payload.md)). From protocol 2168 on, every packet BDS binds is cerealised.
5. Which source settles a wire shape and which a name is in [headers.md](../headers.md), What the headers settle.

## A variant tag on the wire

The exact bytes of a cerealised `std::variant` member, needed before Endstone writes, rewrites or parses such a packet. A cerealised variant entry carries its discriminant twice: first the alternative index as `uvarint32`, then the registered `is_static|is_const` constant as a length-prefixed name-coded string. `SetScorePacket` removing a score is `01 | 00 | 06 "remove" | e0 02 | 01 | 01 | 04 "demo"`: count, index 0, name, scoreboard id, a keyed bool, the optional's presence bool, objective name.

### In IDA

1. Reach `cerealizer<T>::bind` by searching the binary for the alternative's type-name literal (`"RemoveScore"`) and taking its lone data xref; `bind` is the exact wire field list.
   - A real data member goes through `cereal::BasicFactory<T>::_bindInternalCommon` with a `meta_setter_<T>_&T::m<Field>_`.
   - The discriminant goes through `basic_meta_factory::data` plus `custom(MemberDescriptor)` with `traits = is_static|is_const` and a constant-returning `meta_getter_<T>_<N>_`, where `<N>` is the case's tag value.
   - Each entry installs a `TypeSchema<...>` vftable spelling the member's type (`TypeSchema<std::optional<std::string>>`).
2. A registered `is_static|is_const` discriminant is serialised and lives only on the wire: the header's struct holds only the data members, and protocol-docs prints the constant twice, a packet-level `switch` plus a per-case `"Action"`, both accurate. A rewrite modelled on the struct breaks clients; model the wire from a capture.
3. A cerealised tag is always `uvarint32`, whatever the enum's underlying type, and is byte-identical to `uint8` below 128 cases; a hand-written `write` picks its own width, often `uint8`. A tag decoded as `uint8` breaks once the variant grows past 128 cases. Encode to the packet's kind: cerealised when present in protocol-docs, otherwise as its hand-written `write` does.
4. The name-coded string on the wire is not the C++ enumerator literal found in the binary: literal `"ChangeFakePlayer"`, wire `"remove"`. BDS stores each value's wire name as the lowercase of its declared spelling (`mName == lower(mOriginalEnumName)` holds for all 2797 and 2845 values of two builds). When transforming a payload, read the case from the index and copy the name through verbatim.
5. A cereal variant index is the alternative's position, not the enum value it resembles. A reader for `ItemStackRequest` that takes the variant indices `10` and `11` for `ItemStackRequestActionType` values matches the wrong action after a bump. Read through BDS's typed `ItemStackRequestAction*` types.

### Confirm

1. Before shipping a byte-level rewrite of a packet, capture a live packet. It needs a running server and client: ask the user to run it now or defer it. For `SetScorePacket` only the capture and bedrock-protocol's `action: SomeEnum = field(type=str)` model are right; the cerealizer binding, protocol-docs and bedrock-headers each fit a single one-byte tag.
2. spyglass, the clone beside the repository at `../spyglass`, runs inside the Bedrock client and shows every packet's bytes and the reason the client rejects a packet it fails to read.
