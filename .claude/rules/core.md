---
paths:
  - "src/endstone/core/**"
---

# Core

## Resolving BDS objects

- Resolve the BDS object on every access from an identity: an id, a position plus dimension, or a `WeakEntityRef` or a `WeakRef` such as `WeakRef<::Dimension>`. A wrapper caches no `BlockSource`, `Container`, `BlockActor`, `MapItemSavedData` or `LevelChunk` pointer or reference: BDS frees and recreates them on its own schedule, while a plugin, Python ones especially, can hold a wrapper forever.
- When the identity no longer resolves, `getHandle()` throws `std::runtime_error("Trying to access a <thing> that is no longer valid.")`; call `tryGetHandle()` where a destroyed BDS actor is expected. Re-check the type when re-resolving, so a sign replaced by a chest raises instead of reinterpreting the bytes.
- A long-lived wrapper holds an id, and a deferred task captures ids. Capture once, at construction, any value that must survive teardown, such as a player's address.
- When a wrapper can outlive a BDS object it borrows for one call, such as `CommandOutput`, hand it a non-owning `shared_ptr` for the call and hold a `weak_ptr`.
- A core fan-out over plugin-held objects (`broadcast`, `dirtyPermissibles`, any new loop) tolerates an `EndstonePlayer` whose BDS player is destroyed: sends do nothing, `isOp()` returns the last known status, `getName` throws, and `getUniqueId` and `getXuid` return their join-time copies.
- Pass a BDS sentinel value through under an API constant instead of translating it.
- Put a converter between a BDS type and its wrapper on the wrapper as `static fromMinecraft(...)` and `toMinecraft(...)`.
- When BDS returns `void`, derive the Bukkit-style boolean by comparing the state before and after the call.
- `ChunkSource::LoadMode::None` means "do not load".
- BDS keeps players in a vector separate from `ActorManager::mEntities`: scan players separately when collecting actors.
- Test an NBT key with `contains()`; `if (tag.getInt(k))` is false for a valid zero such as `ORIGINAL`.

## Registries

- Create registries once, in `initRegistries` from `setLevel`, keep them for the server's lifetime and hand entries out as handles; `reloadData()` leaves them alone.
- Add a registry wrapper as an `EndstoneRegistry<X, ::BdsType>` specialisation in `registry.cpp` whose `create()` fills the cache, or that resolves entries on demand through `identifiers()` and `getMinecraft()`. Register it in `server.cpp` as `registries_.insert_or_assign(typeid(X), EndstoneRegistry<X, ::BdsType>::create());`, and bind it in `init_registry` as `bind_registry<X>(m, "XRegistry");`. The wrapper holds a `const ::BdsType &` and reports `getId()` and `getTranslationKey()` from it.

## Plugins

- Hold a plugin past the current call as `WeakReference<Plugin>`, and skip or log when it is empty; `EndstonePluginManager` and the loaders are its only strong owners.
- Destroy plugin loaders in reverse load order.
- On plugin disable, and before `clearPlugins()` in `reload()`, release everything that holds plugin-supplied code (functions, services, metrics charts, tasks, event handlers) and call `unregisterAll(plugin)` on the service manager. `clearPlugins()` unloads every C++ plugin module, so a later release jumps into unmapped code.
- In `plugin_manager.cpp` and anything linked into the GTest binary, include the public `Server` interface instead of `core/server.h`: GTest links `libendstone_core.a` object by object, and a direct call drags in `server.cpp`.
- Throw only where a plugin can catch it. A throw out of a hook or BDS-called core code aborts the server with `0x40000015`, because nothing up a BDS call stack catches; so do `std::abort()` and falling off the end of a non-void function. Calls a plugin makes are already wrapped.
- Before adding a throw to an API, map every caller and give each path BDS runs unguarded its own catch, so no throw reaches BDS.

## Commands

- Build the command map at startup, before `STARTUP` plugins load. Record a plugin command's enums only once registration succeeds, keyed in lower case, and on unregister erase only the enums that plugin created.
- The client builds an LL(1) table from `AvailableCommandsPacket`, and a development client asserts on any `CommandRegistry::buildPredictTable` collision the console never shows. Register every command `message` parameter as required, and give each overload a first token no other overload accepts (string and player both accept a name).
- BDS's parser predicts on a token's type before its enum value, so a keyword or enum beside an Id-class parameter at one position is unreachable for any word that lexes as an identifier. `buildPredictTable` logs no conflict, the later entry overwrites a duplicate key, and `buildRules` ends an overload at its first optional parameter.
- A quoted command word reaches parse as an Id token whose span keeps the quotes: test the span's first byte to know it was quoted.
- A parameter's grammar symbol is `enum_or_postfix_symbol`, else `chained_subcommand_symbol`, else `parse_rule->symbol`.
- A removed permission stays in the default lists; `removePermission` erases it only from the registry.

## Cancelled actions

- Resync a cancelled action through a vanilla path: a forced set, a correction packet or a teleport. The client predicts its own actions, and server-authoritative inventory has committed the change before the event fires. After a cancel fix, ask the user whether to join and check now or defer it: the client shows the server's state, and knockback, logs, broadcasts and dependent events are all suppressed. A cancelled command stays out of the log.
- A cancelled position-only move sends a correction packet; a cancelled jump or rotation needs a teleport.
- A cancelled drop returns the item to its slot, because the item stack request already took it.
- For cancelled damage, suppress the knockback and keep the invulnerability frames; lowered damage keeps them too.

## Startup and ticking

- Activate resource packs, and only resource packs, by enumerating BDS's own repository in `loadResourcePacks()`.
- Latch an Endstone-side lookup once it resolves: a lookup that misses can re-arm itself every tick, and a spark profile then shows `EndstoneScheduler::mainThreadHeartbeat` taking most of the tick.
