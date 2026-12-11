# Re-check on every bump

Each item below compiles and dumps clean when wrong.

## With capstone

These run on the raw binaries, so a hotfix that step 3.4 cleared runs only this section.

- Gameplay-handler vtable hooks: check that each `vhook::create<N>` slot holds its target on both platforms, bound as `rules/hooks.md` "Declaring and binding a hook" says (`abi` `references/event-variant.md` "A hooked gameplay-handler slot").
- Byte patches: check that the bytes at `ChunkBlenderFactory::getOrCreateChunkBlender::cache_cap` and `DBChunkStorage::_hasChunk::cache_cap` read `0x00`. When a site moved, `hook::install()` (`src/endstone/runtime/hook.cpp`) throws `Unexpected instruction at <name>.` at startup.
- Async worker-pool threshold in `server_instance.cpp`: check that `WorkerPool::min_backlog_duration_seconds_` sits at `+0xfc` on Windows and `+0xcc` on Linux, that both pool constructors store `0.05F` (`0x3D4CCCCD`), and that `MinecraftWorkerPool::ASYNC` resolves. When one fails, the server logs `Unexpected async worker pool, leaving its wake threshold unchanged.` once at startup and keeps vanilla's threshold, so chunk generation runs on 2 to 3 of 7 workers.
- Enums: check every enum Endstone compares against for a new enumerator at value zero, and set `CurrentCmdVersion::Latest` to the new build's value (`abi` `references/enum.md` "Enumerator values and order").
- Event variants: sweep every variant on Linux (`abi` `references/event-variant.md` "A gameplay event variant").
- Truncated classes: re-derive, on both platforms, the offset of every member Endstone reads in each class truncated with `// ...`; this check is the one that catches a moved member there (`abi` `references/layout/size-asserts.md` "Whether a size change needs an edit").
- Types Endstone builds and hands to BDS: re-derive each one's size on both platforms (`abi` `references/layout/size-asserts.md` "Whether a size change needs an edit", With capstone 3).
- Endstone classes that BDS calls through their vtable, such as `EndstoneBatchedNetworkPeer`: check each against the new build's vtable of its BDS base, like a `src/bedrock` class (`abi` `references/vtable/declare.md` "A class's virtuals declared so both ABIs match").
- Run-time class tests: grep Endstone for the calls `abi` `references/vtable/find-and-diff.md` "A BDS object's class at run time without RTTI" names, and replace each use on a BDS object with a vptr check.

## In IDA

- Hooked and `BEDROCK_CALL` functions: check that each still exists in the new build, and re-derive its declaration against it (`signatures` "2. Locate").
- Network reimplementations, since Endstone's compressed and batched peers replace BDS's:
  - Check the size asserts of the peers.
  - Check the fields BDS writes into the peers through the connection's typed weak pointers: the compression-enable store after NetworkSettings, inlined in the network-settings handler (find it by the 10 MiB `0xA00000` immediate), and the async-flush flag store in `enableAsyncFlush`.
  - Check the peer chain order in `NetworkConnection`'s constructor.
  - Diff the decompiled `sendPacket`, `_receivePacket` and `flush` of both peers against Endstone's copies and port each change.
- Transports: check against the new build the `data` parameter type of `NetherNet::LanThreadManager::SendLanBroadcastResponse`, the `createTransportInterface` pattern, the UDP port sharing in `src/endstone/runtime/bedrock_hooks/nethernet_transport.cpp` (`min_udp_port`, `max_udp_port`, `global_udp_port`) and `isValid` on packets Endstone synthesises.
- NetherNet LAN discovery: diff `NetherNetServerLocator::ServerData::read` and `write` in `src/bedrock/network/nethernet_server_locator.cpp`, `VERSION_NUMBER` included, against the new build's. When the read fails, the LAN response passes through unchanged and `ServerListPingEvent` stops firing for LAN pings.
- Variants Endstone type-tests with `get_if`: re-read each one's index offset in its consumer's constructor (`abi` `references/event-variant.md` "A gameplay event variant", In IDA 3).
- Lists and tables copied from BDS into reimplementations: diff each against the new build's decompile. A stale copy changes behaviour with no error.

## With the symbols

- Widely embedded vocabulary types: compare each with Endstone's model and re-derive every class that holds a changed one by value (`abi` `references/std-types.md` "A vocabulary type that changed layout").
