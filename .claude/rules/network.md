---
paths:
  - "src/bedrock/network/**"
  - "src/bedrock/deps/nethernet/**"
  - "src/endstone/core/network/**"
  - "src/endstone/runtime/bedrock_hooks/network_system.cpp"
  - "src/endstone/runtime/bedrock_hooks/packet.cpp"
  - "src/endstone/runtime/bedrock_hooks/lan_thread_manager.cpp"
  - "src/endstone/runtime/bedrock_hooks/nethernet_transport.cpp"
  - "src/endstone/runtime/bedrock_hooks/p2p_transport_channel.cpp"
  - "src/endstone/runtime/bedrock_hooks/simple_network_interface_impl.cpp"
---

# Network

## Peer chain

- The per-connection peer chain is Batched -> Compressed -> [Encrypted] -> transport leaf, with a PacketTrace layer on top on Windows only.
- Change a peer layer by splicing an Endstone class into BDS's object chain: `EndstoneBatchedNetworkPeer` and `EndstoneCompressedNetworkPeer` in `src/endstone/core/network/` are spliced in `network_system.cpp` on `onNewIncomingConnection`.
- Replace a named layer (Compressed, Batched, Encrypted) by deriving from the BDS class with an identical layout and splicing it in; `connection.peer` takes the new Batched peer, which drops the PacketTrace layer. After the splice, repoint BDS's `compressed_peer` and `batched_peer` weak_ptrs and the BDS Batched peer's inner `peer_`.
- BDS's own code for a spliced layer never runs, so a BDS behaviour change in `sendPacket`, `_receivePacket` or flush reaches Endstone only when mirrored by hand in its reimplementation. The per-bump checks of the spliced peers are in `upgrade-bds` `references/re-check.md`.
- Change the codec in the Compressed peer layer, rather than in a hook on `Core::Compression::Zlib::compress` or `decompress`.
- Attach per-connection state to `connections_.back()` after the original `onNewIncomingConnection` returns true: a lookup by `NetworkIdentifier` can find a closing connection with the same id.
- Close a connection with `NetworkSystem::setCloseConnection`; `closeConnection` runs `onConnectionClosed` a second time over freed objects.

## Building and sending packets

- Before writing or rewriting a packet's fields or wire shape, especially one that carries a variant, read `abi` `references/packet/wire.md`.
- Build a packet with `MinecraftPackets::createPacket`, assign its typed payload and send it with `sendNetworkPacket`. Field order, widths and varint encoding belong to BDS: a reconstruction gets them from the compiler and fails to build when they move, while hand-written bytes emit a malformed packet. Inbound, read the typed `ItemStackRequestAction*` types instead of hand-parsing.
  ```cpp
  auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::Text);
  auto &pk = static_cast<TextPacket &>(*packet);
  pk.payload = { /* typed fields */ };
  getHandle().sendNetworkPacket(*packet);
  ```
- Hand-write wire bytes only where a faithful payload means reconstructing a whole subsystem, and name it: `EndstonePlayer::spawnParticle` hand-writes SpawnParticleEffect because the faithful path reconstructs Molang.
- Every packet a plugin or proxy synthesises passes the virtual `Packet::isValid()`; a client that decodes one that fails raises BadPacket (90) with no Disconnect. Read the `isValid` overrides before the wire format.
- Hold plugin-originated sends until PlayStatus(LoginSuccess) at the earliest.
- Copy the `data` string before firing `PacketSendEvent`: it aliases `NetworkSystem::send_stream_`, and a nested send overwrites it.
- Send `MovePlayerPacket` in Teleport mode with the teleport cause and source type, and every other mode without them.
- The packet header word is `id | recipientSubId << 10 | senderSubId << 12`.
- Bound client input that reaches an Endstone reimplementation as BDS bounds it, such as NBT nesting depth and certificate chain sizes.

## Client behaviour

- A BossEvent `Add` is dropped unless `boss_id` is a live actor the client knows; the first Add per actor id wins, and `player_id` is unread. After a dimension change, answer the client's BossEvent `Query`.
- A client keeps chunks through three views: the player's, the subscriber view from `NetworkChunkPublisherUpdatePacket`, and spawn. A publisher update alone leaves the chunks around the player loaded; send it before the chunks it covers.
- Map decorations are keyed by actor id in a vector parallel to the decorations; rewrite both vectors together.
- Behind a proxy, fill `SelfSignedId` with the player UUID, or use a trusted token so MsaId is set; BDS writes no save when every id is empty.

## Transport

- NetherNet is the only transport: HTTP signaling runs on `server-port` over TCP, and when no UDP port range is configured, `createTransportInterface` (`nethernet_transport.cpp`) puts every player's UDP media on the signaling port.
- The remote connector is a `ServerNetherNetConnector` and the innermost peer a WebRTC peer: reach them through their base types, as `EndstoneServer::getSignalingPort` reads the transport through `NetherNetConnector::transport_`.
- `NetworkIdentifier::getAddress` returns an empty string for a NetherNet id; `EndstoneSocketAddress::fromNetworkIdentifier` looks the address up by network id in `NetherNetAddressCache`.
- Read ping from the NetworkStatus field `current_ping`, which is one-way milliseconds under NetherNet, not `average_ping`.

## NetherNet

- Signaling is one-shot HTTP, only `GET /v1/join` and `POST /v1/join/{networkId}`. The answer carries the full SDP, and later signals are dropped.
- A ping is either LAN discovery, hooked at `NetherNet::LanThreadManager::SendLanBroadcastResponse` for its payload, or a `GET /v1/join` to `EndstoneHttpSignalingServer`, which answers with the server info `ServerListPingEvent` fills.
- Keep real STUN servers out of `RTCConfiguration::servers`: the server-side no-trickle `createAnswer` clears `servers`, not `static_stun_servers`. Mojang's libwebrtc fork is namespaced `webrtc::` and adds a cross-session shared socket and `StaticStunServer`, so upstream libwebrtc says nothing about its ICE behaviour.
- Every answer carries the server identity assertion (`a=identity`, an ES384 JWT with `cpk`), and an offer without `a=identity` is rejected. The verifier checks only the token and the fingerprints JWS signed by `cpk`. Self-signed login (AuthenticationType 2) needs `online-mode=false`.
- A NetherNet client's identity `cpk` equals the key in its login token; a mismatch gets Disconnect 46 (NotAuthenticated) after Login, with no server log.
- The server identity key is `keys/server_identity_key.pem` (P-384); it signs NetherNet assertions and the login ServerToClientHandshake JWT. When it is absent, BDS generates an in-memory key per start, and only `/serveridentity save` persists it.
- iOS clients open TCP and send a TLS ClientHello, so a TLS terminator goes in front of the signaling port; media still goes direct over UDP.
- When the signaling port is in use, `createTransportInterface` (`nethernet_transport.cpp`) logs BDS's port-in-use sentence and "Exiting program", then calls `std::exit(1)` as BDS does; any other start failure is logged, and the server runs without signaling. The CLI runs no port check of its own.
- The signaling acceptor (`src/endstone/core/network/http_server.cpp`) sets `reuse_address` on every platform but Windows, so a stopped server's lingering sockets leave a restart free; only a live listener blocks it.
