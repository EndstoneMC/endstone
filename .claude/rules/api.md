---
paths:
  - "include/endstone/**"
  - "src/endstone/python/**"
---

# Public API

## Adding API

- Model new API on Paper and Bukkit: class, method and event names, shape, semantics and exception type. Deviate only where BDS forces it.
- Read Paper's source (`paper-api/src/main/java/...`) for every API or event you add or claim parity for. Paper's `paper-api` carries Bukkit's and Spigot's API, and Paper wins where Spigot differs.
- When Paper's behaviour and Endstone's differ, match Paper. When that changes shipped API, mark it `**BREAKING**` (`rules/changelog.md`) and name the shipped API to the user.
- Judge parity only on API new or changed since the last release, `git diff v<last release>..HEAD -- include/endstone`. Older shipped differences are settled design, except for bugs.
- Where Bukkit has no equivalent, mirror BDS.
- Omit Bukkit API Bedrock cannot back, such as a game rule change event, and Java-only things (`Material` lookups, `ChunkSnapshot`, `MetadataValue`).
- Port the upstream base class with the subclass, together with the hierarchy, `Cancellable`, the base accessors, the same subclass coverage and the `Reason`/`Cause` enum: a matching name is not a matching port.
- Match Paper's accessors and mutability: a Paper getter without a setter stays read-only, and a write Bedrock cannot honour throws `std::invalid_argument`. When the Bedrock signal backs only a subset of Paper's surface, port the subset. Paper's `PlayerRiptideEvent` exposes the trident (`getItem()`), and `PlayerExpChangeEvent` has both `getAmount()` and `setAmount()`.
- When implementing behaviour, match Paper's control flow, ordering, return values, exceptions and cancel semantics, including call order, copy-versus-live semantics and which subclasses an event covers.

## Naming a class or event

- Apply the accepted mappings: `Entity` to `Actor`, `LivingEntity` to `Mob`, `World` to `Dimension` or `Level`, `Material` to ids and types, `PotionEffect` to `Effect`. `Actor` for `Entity` is the one systematic divergence. It covers class and event names (`EntityToggleGlideEvent` becomes `ActorToggleGlideEvent`), the header folder (`org.bukkit.event.entity.*` becomes `include/endstone/event/actor/*`), base classes (`EntityEvent` becomes `ActorEvent`), accessors (`getEntity()` becomes `getActor()`) and the Python module. Compare against Bukkit with that substitution applied.
- A ported name uses `Actor` where Bukkit says `Entity`. An entity event derives `ActorEvent`, exposes `getActor()` and lives in `event/actor/`, outside the player package.
- Before inventing a name, look for the Bukkit equivalent under another name or package: Paper's `EntityToggleGlideEvent` and `EntityToggleSwimEvent` are entity events, and crafting is `org.bukkit.event.inventory.CraftItemEvent`, not a player event.
- Mirror the Bukkit package as the include subfolder: `org.bukkit.block.BlockFace` is `block/block_face.h`, `org.bukkit.boss.BossBar` is `boss/boss_bar.h`. The Python module follows the same grouping one level below `endstone`.
- Give an event with no Bukkit equivalent the Bukkit style: an actor-versus-actor event derives `ActorEvent` and exposes `getActor()` plus a named counterpart such as `getTarget()`.
- Name C++ enum values `CamelCase` (`LeftClickBlock`); Python exposes them `UPPER_CASE` (`LEFT_CLICK_BLOCK`).
- Use STL-style naming (`snake_case` methods, `lower_case` aliases) only for foundational utility types such as `NotNull` and `Nullable`.

## Changing a public header

- Keep `include/endstone/` header-only, with forward declarations, few includes and minimal inline bodies. Bodies cannot move to a `.cpp` there, so push heavy machinery behind the core layer.
- Keep the includes in `include/endstone/endstone.hpp` alphabetical: insert new entries in place and leave existing ones where they are.
- Append a new virtual at the end of a polymorphic public class, on `develop` only (`rules/git.md`). A virtual inserted mid-class shifts every later slot and breaks every plugin already built, and so does a new pure virtual on an existing class.
- Use `std::format` in the public API; the LLVM minimum in `CLAUDE.md` is the first whose libc++ completes it.

## Ids and registries

- Use `Identifier<T>` (`include/endstone/identifier.h`, a namespaced string defaulting to `minecraft:`) for ids, through the typed aliases `ItemTypeId`, `BlockTypeId`, `EnchantmentId`, `EffectId`, `PotionId` and `AttributeId`. Keep `NamespacedKey`, raw `std::string` ids and fixed enums out of open sets.
- Declare a registry type as `class X : public Registry<X>::Type` with `ENDSTONE_REGISTRY_TYPE(X)`, as `block/block_type.h` does. `Registry<T>::Type` gives equality by id, implicit conversion to the id, and a static `get(id)` that returns `const T *`, nullptr when unknown.
- `getTranslationKey()` returns the lang key clients resolve, and throws when Bedrock has none. Pick the BDS overload that builds the client key: `Potion::getDescriptionId()` returns a raw token where the `PotionType` overload builds the key, and `BlockType`'s key comes from `buildDescriptionId()`.

## Ownership and types across modules

- Give a new public value type owning `std::string` members: a `std::string_view` into a caller's buffer dangles once the pybind11 caster's temporary is gone. `Identifier<T>` holds views into string literals and static storage only.
- Compare types across module boundaries by mangled name, never by `std::type_index` or `type_info` address. `endstone_runtime`, `_python` and every plugin hide their symbols, so on Linux each has its own typeinfo and libc++ compares typeinfo by address; MSVC compares names and hides the bug on Windows.
- Key cross-plugin lookups by a string, as `ServiceManager::load<T>(name)` does with `static_pointer_cast`; `dynamic_cast` and `std::any` fail across plugin modules. C++-to-Python service lookups are unsupported.

## Validation and results

- Validate arguments with `Preconditions::checkArgument` (`include/endstone/check.h`; `std::invalid_argument`, `ValueError` in Python) wherever Paper throws `IllegalArgumentException`, and state with `Preconditions::checkState` (`std::runtime_error`).
- Validate against BDS's own limits, with Paper's exception type: a book's title and pages are measured in bytes, and a limit with no BDS source is invented. BDS validates a custom-content name with cereal's `NamespaceConstraint` regex plus `Util::validateIdentifier`, not a character class.
- Return new API values directly, as `T`, `T *` or `std::optional<T>`.
- Report "not found" as a null pointer or invalid handle where the return type allows, and let the caller decide what absence means. Check a lookup's result before wrapping or dereferencing it.

## Adding an event

- Declare an event with `ENDSTONE_EVENT(Name);`; a cancellable one derives `Cancellable<Base>`. `PluginManager::callEvent` takes `Event &`.
- Make an event `Cancellable` only when cancelling prevents the action on every path that fires it. Otherwise ship it read-only, even where Paper's is cancellable, and note the gap (Paper cancels, whether BDS has a cancel point) in the `add-api` proposal; adding `Cancellable<...>` later is additive.
- Wire every fired `Cancellable` event's result to the action. An ignored cancel is a bug, and so is forcing a failure by corrupting data, which makes BDS fail the action instead of declining it and leaves the client inconsistent.

## Firing an event

- Fire an event only for a real action: never on a query call or a no-op input (the same slot, an empty item), and never after an earlier event cancelled the same action, as `PlayerTeleportEvent` after a cancelled `PlayerMoveEvent` or `ActorRemoveEvent` after a cancelled `ActorSpawnEvent`.
- Read an event's payload, on either side of the BDS call, from the field BDS itself uses: a clamp makes a value computed from the requested delta wrong.
- Rewrite only the fields you model and pass the rest through. A list rebuilt from scratch drops what Endstone does not model, such as a map's marker flag.
- Honour vanilla settings and gamerules such as `SHOW_DEATH_MESSAGES`, `SEND_COMMAND_FEEDBACK` and the `damage_sensor` component.
- Where Paper clones, a getter returns a copy of the mutable value object, such as `Location` and metadata.
- `isValid()` means alive and valid, as in Bukkit, and `getHandle()` still reaches a removed actor. On quit the order is the event, then the disconnect, then the message.
