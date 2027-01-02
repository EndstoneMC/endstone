---
paths:
  - "src/endstone/runtime/**"
---

# Runtime hooks

## Declaring and binding a hook

- Declare every function hook in its `src/bedrock` header with `ENDSTONE_HOOK`, under `#ifdef _WIN32` / `#elif __linux__` when the symbol exists on one platform only.
- Define the detour in `src/endstone/runtime/bedrock_hooks/<header name>.cpp`: a feature hooking two classes gets two files. Add each new `.cpp` to the source list in `src/endstone/runtime/CMakeLists.txt`.
- `ENDSTONE_HOOK` exports the detour, and at startup the runtime binds each export to the entry with the same mangled name in `src/bedrock/symbols/<platform>.h`. List the exports with `llvm-readobj --coff-exports endstone_runtime.dll` or `llvm-nm -D --defined-only libendstone_runtime.so`.
- Land each symbol config entry on the same branch as its `ENDSTONE_HOOK`, in the same change or before it, and keep `virtual` on a hooked virtual, which MSVC encodes in the name (`U` public virtual, `Q` public non-virtual: `UEAA` against `QEAA`). A missing entry or a dropped `virtual` makes `hook::install()` throw `Unable to find target function for detour: <name>.` and stops startup.
- When you hook a function `src/bedrock` defines with `BEDROCK_CALL`, delete that body: the detour becomes the only definition.
- Hook a virtual by symbol through a standalone class that declares the member alone. A holder derived from the BDS type emits a vtable, typeinfo and deleting destructor that pull in every base virtual as undefined, and the runtime links with `-Wl,--no-undefined`. Check the object with `llvm-readelf --syms`: it defines exactly the key from `symbols/<platform>.h` as `GLOBAL DEFAULT`, with no undefined base symbol. Declare a vtable-hooked member in the same standalone shape.
- When the hooked virtual sits in a reconstructed class, declare that class's destructor, undefined, ahead of it (`abi` `references/vtable/declare.md` "Vtable emission and abstract classes").
- Hook a gameplay-handler virtual in three places:
  1. Declare it `ENDSTONE_VHOOK` in the `Script*Handler` header.
  2. Install it with `vhook::create<Ordinal>(&handler, &Class::method)` in `hookEventHandler` (`bedrock_hooks/server_instance.cpp`), with its own `#ifdef _WIN32` / `#else` ordinal. `vhook` patches `vtable[N]` by raw index: a virtual inserted at index N or below moves the hooked function, and one inserted after N leaves it in place.
  3. Call the original with `ENDSTONE_VHOOK_CALL_ORIGINAL`.
- Skip a coordinator's vhooks when its handler is null: a server with `enable-script=false` never builds the scripting handler. Ask the user to reproduce such a crash with that setting now or defer it.

## Inside a detour

- Carry hook context, such as an event whose outcome a later hook reads or a `bool` marking Endstone's own teleport or kick, in a field of `EndstoneActorComponent`, or of `EndstoneServerPlayerComponent` for player-only state, or in the hook file's anonymous namespace beside its only user. Both are attached with the actor's Endstone wrapper: take the wrapper with `getEndstoneActor<T>()` before reading one with `getComponent`.
- Name every entt component Endstone defines with the `Endstone` prefix.
- Build an event after `server.getEndstonePluginManager().isEventRegistered<EventType>()` returns true, `server` being `endstone::core::EndstoneServer::getInstance()`, and otherwise call the original at once. Place the check before building the event (handle lookups, `Block` allocations, address formatting) and after any work the hook needs regardless (patching an outbound packet, refreshing a cached value).
- Construct and dispatch the event with `EndstoneEventFactory::call<EventType>(args...)`, named through `using endstone::core::EndstoneEventFactory;`, which builds it on the heap, fires it and returns its handle.
- Fire where Paper fires, after BDS validates and before it mutates, so a cancel prevents the effect. For an interaction, wrap its callback and fire when it runs.
- Fire once per action the server accepts, on the transition of a held flag. Return the state after BDS's checks from the getters.
- After the event returns, handle a cancel, re-read every field a listener can change and build the BDS request from the event.
- When the BDS event has no cancel channel, fire from the packet handler (`EndstonePacketHandler::handle`) before the vanilla call.
- When sub-action order differs between platforms, fire the gameplay cancel where BDS finishes the whole operation, such as `ComplexInventoryTransaction::handle`.
- Read the vanilla command enums in `onServerThreadStarted` or later: `MinecraftCommands::initCoreEnums` runs on the init `TaskGroup`, off the server thread, and is unfinished inside the `ServerInstance::initializeServer` detour.

## Calling the original

- Call the original, also to re-enter BDS from a hook without firing the event again, with `ENDSTONE_HOOK_CALL_ORIGINAL(&Class::method, this, args...)`, which looks up the detour's `__FUNCDNAME__`; on Linux `-fms-extensions` provides it with Itanium mangling.
- Inside a lambda `__FUNCDNAME__` names the lambda: capture `constexpr auto symbol = __FUNCDNAME__;` outside it and call `ENDSTONE_HOOK_CALL_ORIGINAL_NAME(fp, symbol, ...)`.
- To run a virtual a class inherits from a secondary base, call it as an ordinary virtual call from an already hooked non-virtual member. When you hook that virtual itself, call the original per platform: through the declaring base's member pointer on Windows and the derived class's on Linux, since MSVC passes `this` as the base subobject and Itanium as the complete object.

## Platform splits

- Hook the same function on both platforms. When one platform inlines or reshapes it, or BDS formats differently per platform, hook another function there under `#ifdef _WIN32` / `#elif __linux__`, and say why on the Linear issue.
- On Linux, resolve the executable base from `/proc/self/exe`: named anonymous mappings such as `[anon:mimalloc]` parse as modules in `/proc/self/maps`.

## Packet hooks

- Add a packet hook as an `EndstonePacketHandler::handle(<Packet> &)` specialization in `bedrock_hooks/packet.cpp`, registered with `EndstonePacketHandlerDispatcher<XPacket>::set(&packet->handler_)` in the `MinecraftPackets::createPacket` hook. Call `handle()` to forward to the vanilla dispatcher. To drop the packet, return without calling it and say on the Linear issue whether the drop desyncs the client.
- Add the real packet type under `src/bedrock/network/packet/` before keying a dispatcher on it, in place of a raw `Packet&`.
- Write packet handling in the packet handler, modelled on Paper's `PlayerConnection`: resolve the sender lazily, fire the events, then forward or drop.

## Byte patches

- Patch code bytes through a `BytePatch` entry in `hook::install()`, which reads a data key, checks the expected byte and writes the new one; a mismatch throws `Unexpected instruction at <name>.`. Delete probe logging and test-only patches before committing.

## Removing a hook

- When a hook's last feature is gone, delete its header marker and its files and entries as `rules/bedrock.md` "Porting a declaration" lists for a removed class, keeping the class.

For a hook on an inlined or folded target, invoke `signatures` `references/inlined-and-folded.md`. For a hooked virtual, a virtual inherited from a secondary base, or a function taking or returning a class by value, invoke `abi` `references/vtable/declare.md` and `references/parameters/`. For a gameplay-handler slot after its vtable changed, invoke `abi` `references/event-variant.md`.
