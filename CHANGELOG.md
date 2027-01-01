# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Added `Server::getRecipes` and `getRecipe`, `Server.recipes` and `Server.get_recipe` in Python, so a plugin can read the crafting and cooking recipes, what each slot accepts, and in `BlockCookEvent.recipe` which recipe a cook uses.
- Added `PlayerPickupArrowEvent`, so a plugin can see and stop a player picking up an arrow or a trident.
- Added `ActorDismountEvent`, so a plugin can see and stop an actor dismounting.
- Added `ActorChangeBlockEvent`, so a plugin can see and stop an actor changing a block.
- Added `PlayerShearActorEvent`, triggered when a player shears an actor and cancellable to keep the actor from being sheared.
- Added support for custom Python events: a plugin subclasses `Event`, adds `Cancellable` to let listeners cancel it, and calls it through `PluginManager.call_event`.
- Added `Dimension::getMobs()` and `getPlayers()`, `Dimension.mobs` and `Dimension.players` in Python, so a plugin can list the mobs and players of a dimension.
- Added `Player::sendActionBar` and `Player.send_action_bar`, so a plugin can show a player a message above the hotbar.
- Added `Server.is_primary_thread`, `Logger.log`, `PluginManager.add_permission`, `ItemMeta.has_conflicting_enchant`, `MapCanvas.get_base_pixel_color`, `MapRenderer.is_contextual`, `BlockType.AIR` and `ItemType.AIR` to Python.
- Added the handle system: `NotNull<T>` and `Nullable<T>` share ownership of any `Object`, a reference to an `Object` converts to either implicitly, handles of related types convert to each other and compare, and `Nullable::value()` returns a `NotNull`.
- Added `Dimension::getId()` and `Dimension.id`, the dimension's namespaced identifier, such as `"minecraft:overworld"`, with constants such as `Dimension::Overworld`.
- Added `Identifier` to Python, so a plugin can read the `namespace` and `key` of an id such as `BlockType.id`, with a string or the registry entry itself accepted wherever an id is, such as `ItemStack(item_type)`, and an entry comparing equal to its `Identifier` constant.
- Added `PlayerExpChangeEvent`, called when a player gains experience from an experience orb, with the orb in `source` and the `amount` left after mending, which a plugin can change (#498).
- Added `PlayerPickupExperienceEvent`, called when a player is about to pick up an experience orb, with the orb in `experience_orb`, which a plugin can cancel to leave the orb in the world.
- Added `PlayerLevelChangeEvent`, called when a player's experience level changes, with the `old_level` and `new_level`.
- Added a unified `Object::as<T>()` and `is<T>()` casting API, also on `NotNull<T>` and `Nullable<T>`, where `as<T>()` on a handle returns a `Nullable<T>` that shares ownership.
- Added `PlayerToggleSneakEvent` and `PlayerToggleSprintEvent`, fired when a player starts or stops sneaking or sprinting, with the new state in `is_sneaking` and `is_sprinting`; a plugin can cancel either toggle (#452).
- Added `UnknownCommandEvent`, called when a player or the console runs a command that does not exist, to change or clear the message the sender gets (#507).
- Added `PlayerToggleFlightEvent`, `PlayerToggleCrawlEvent`, `ActorToggleSwimEvent` and `ActorToggleGlideEvent`, called when a player starts or stops flying or crawling and when an actor starts or stops swimming or gliding, plus `Player.is_crawling` and `Mob.is_swimming`; a plugin can cancel the flight and glide toggles (#481).
- Added `BookMeta` and `WritableBookMeta`, so a plugin can read and write a book's pages, title, author and generation.
- Added `CrossbowMeta`, so a plugin can read, set and clear a crossbow's charged projectile.
- Added `PlayerEditBookEvent`, called when a player edits or signs a book and quill, so a plugin can change the edit with `new_book_meta` and `is_signing` or cancel it (#486).
- Added assignment to `ItemStack.item_meta`, which raises `ValueError` when the metadata does not fit the item type, where `set_item_meta()` returns `False`.
- Added `BlockData::getTranslationKey()` and `BlockData.translation_key`, the key a client uses to show a block's name in its own language, which differs between a block's colours and variants (#336).
- Added `PlayerRespawnEvent.respawn_reason`, so a plugin can tell a respawn after death from a player returning through the End exit portal, which now calls the event too (#352).
- Added `ActorPickupItemEvent`, so a plugin can see and stop a mob or a player picking up an item.
- Added `BlockFace::Self` and `BlockFace.SELF`, the face with no offset that stands for the block itself.
- Added the `ActorType` registry, so a plugin can look an actor type up by its id, such as `ActorType.CUSHION`, and list every actor type the server has.
- Added `ActorEvent::getActorType()`, with `ActorEvent.actor_type` and `MobEvent.actor_type` in Python, the type of the actor involved in the event.
- Added `Mob::addEffect` and the `Effect` type, with `Mob.add_effect` and the other effect methods in Python, so a plugin can add, remove and query the status effects of a mob.

### Changed

- **BREAKING**: `EffectType` moved from `endstone.effect` to `endstone.potion`, and its C++ header from `endstone/effect/` to `endstone/potion/`.
- **BREAKING**: Replaced `asPlayer()`, `asMob()`, `asConsole()`, `asPluginCommand()`, `ItemMeta::getType()` and the other `asXxx()` casts with `as<T>()` and `is<T>()`; in Python, use `isinstance()` as before.
- **BREAKING**: The C++ API passes and returns objects as `NotNull` and `Nullable` handles instead of raw pointers and references.
- **BREAKING**: `Permission.children` is a live mapping instead of a `dict` copy, so editing it and calling `recalculate_permissibles()` takes effect; wrap it in `dict()` where a real `dict` is needed.
- **BREAKING**: `BlockPlaceEvent.block` is now the placed block, and `block_placed_state` and `block_replaced` become `block_placed` and `block_replaced_state`.
- **BREAKING**: `ActorExplodeEvent.block_list` and `BlockExplodeEvent.block_list` are live lists that edit the event in place and can no longer be assigned.
- **BREAKING**: `PlayerJumpEvent` no longer extends `PlayerMoveEvent`, and its `to_location` is read-only; code that sets `to_location` or handles a jump as a `PlayerMoveEvent` must change.
- **BREAKING**: `BookMeta::getTitle()` and `getAuthor()` return `std::optional<std::string>`, empty when the book has none.
- **BREAKING**: `CrossbowMeta` holds one charged projectile, read and set with `getChargedProjectile()` and `setChargedProjectile()` in place of the list methods.
- **BREAKING**: `PlayerChatEvent.recipients` is a live set instead of a list copy, and `BroadcastMessageEvent.recipients` is live too, so adding or removing a player changes who receives the message.
- **BREAKING**: `BlockType.id`, `ItemType.id`, `Enchantment.id`, `AttributeInstance.type` and the constants of `Attribute`, `EffectType`, `Enchantment` and `PotionType` return an `Identifier` instead of a `str`; it compares equal to its `namespace:key` string, so wrap it in `str()` where a real string is needed.
- **BREAKING**: `Block`, `BlockState` and `BlockData` return their `BlockType` from `getType()` and `.type` instead of a string; it compares equal to its `namespace:key` string, so wrap it in `str()` where a real string is needed.
- **BREAKING**: `Actor::getType()` and `Actor.type` return an `ActorType` instead of a string, which compares equal to its `namespace:key` string, so wrap it in `str()` where a real string is needed; C++ `Dimension::spawnActor` takes an `Identifier<ActorType>`.
- **BREAKING**: `Server::dispatchCommand` and `Player::performCommand` (`dispatch_command` and `perform_command` in Python) return whether the sender has a command by that name it may use, instead of whether the command succeeded, and no longer send the unknown-command message; code that relied on the result as success must read the command output instead.
- **BREAKING**: `ActorDeathEvent` now also fires when a player dies; code that expects no players must check the actor.
- A player who types a command they lack permission for gets the unknown-command message, and `UnknownCommandEvent` fires for it.
- `Player.close_form()` now runs the close callbacks of the forms it closes.

### Deprecated

- `Dimension::Type`, `Dimension::getType()`, `Dimension.Type` and `Dimension.type` are deprecated and will be removed in 0.13.0; use `Dimension::getId()` and `Dimension.id` instead.

### Removed

- **BREAKING**: `Server.port_v6` and `ServerListPingEvent.local_port_v6`. NetherNet shares one port across IPv4 and IPv6. Use `Server.port` and `ServerListPingEvent.local_port`.

### Fixed

- Fixed `ByteArrayTag` storing the wrong bytes when built from a stepped or reversed `memoryview` through `buffer` (#634).
- Fixed console lines being lost when more than 15 arrived at once (#629).
- Fixed the server crashing when a plugin looks up an unknown block type, such as with `BlockType.get`.
- Fixed the close callbacks of a player's open forms never running when the player quit.
- Fixed `PlayerTeleportEvent` and `ActorTeleportEvent` ignoring the dimension of `to_location`, so a listener can now send a player or actor to another dimension.
- Fixed an event kept by a plugin past its handler reading freed memory.
- Fixed an `Identifier` built from a temporary string reading freed memory.
- Fixed a `Task` from `Scheduler.get_pending_tasks()` reading freed memory once the task had run.
- Fixed a block or block state kept by a plugin reading freed memory once its dimension unloaded.
- Fixed the server crashing on a broadcast after a plugin kept a `Player` past their quit.
- Fixed `PlayerQuitEvent` firing for a player who left before `PlayerJoinEvent`.
- Fixed `Player.scoreboard` returning the main scoreboard during `PlayerQuitEvent` for a player given their own.
- Fixed command blocks receiving broadcasts and appearing in `BroadcastMessageEvent.recipients`.
- Fixed survival players being treated as creative or spectator players on a world whose default game mode is creative or spectator.
- Fixed the server crashing when a client sends an unknown block face while placing a block.
- Fixed `PlayerInteractEvent.block_face` raising `ValueError` when a client sends an unknown block face.

## [0.11.19] - 2027-01-01

### Added

- Added `[entity-activation-range]` to `endstone.toml`: mobs of each kind farther than the set distance from every player stop ticking, as in Paper. It is off by default.

### Changed

- `Player.close_form()` now runs the close callbacks of the forms it closes.
- Framed maps showing player markers now use much less server CPU (#635).
- Each player now receives the chunks nearest to them first.
- A player's movement is now sent to others only when it changed, as Java does.
- Release wheels are smaller.

### Fixed

- Fixed joins stalling on "Locating server" on servers with client-side generation off.
- Fixed `ByteArrayTag` storing the wrong bytes when built from a stepped or reversed `memoryview` through `buffer` (#634).
- Fixed console lines being lost when more than 15 arrived at once (#629).
- Fixed the server crashing when a plugin looks up an unknown block type, such as with `BlockType.get`.
- Fixed `CommandSenderWrapper` missing messages and errors from Python plugin commands (#626).
- Fixed `PlayerQuitEvent` firing for a player who left before `PlayerJoinEvent`.
- Fixed survival players being treated as creative or spectator players on a world whose default game mode is creative or spectator.
- Fixed `PlayerTeleportEvent` and `ActorTeleportEvent` ignoring the dimension of `to_location`, so a listener can now send a player or actor to another dimension.
- Fixed brittle ice not forming where water meets blue ice.
- Fixed add-on campfire recipes for armour and other items that ignore their aux value never cooking.
- Fixed the server crashing on Windows when shutting down after `stop` is typed in the console.

## [0.11.18] - 2026-12-16

### Added

- Added support for BDS version 1.26.71.

### Changed

- Improved chunk loading speed when many players join or teleport at once.
- Improved chunk generation speed with many players online.
- Further reduced the cost of the locator bar with many players online.
- Reduced the cost of autosave when many chunks are loaded.

### Fixed

- Fixed a memory leak while players explore new areas (#580).
- Fixed players outside the local network being unable to join a NetherNet server behind NAT (#592).
- Fixed a memory leak when players, the console or plugins run commands (#581).
- Fixed a memory leak when arrows, snowballs, eggs or other projectiles are spawned.

## [0.11.17] - 2026-12-13

### Added

- Added support for BDS version 1.26.70.
- Added a `[proxies.endgate]` section to `endstone.toml` that accepts players only through the endgate proxy and gives them their real address.
- Added the console-only `/restart` command, which kicks every player, stops the server and starts it again when it was launched with the `endstone` command.
- Added `EffectType.FREEZING`, `PotionType.FREEZING` and `PotionType.LONG_FREEZING`.

### Changed

- The console prompt now appears right after the version banner instead of once the world has loaded.
- `Player.kick()` called from another thread now raises an error.
- The server stops at startup when `endstone.toml` cannot be parsed.
- The crash report now names the operating system version and architecture.
- The server no longer stops when its standard input ends.

### Removed

- The devtools window and `/devtools` command, superseded by [bedrock-data](https://github.com/EndstoneMC/bedrock-data).
- The `network.stun-servers` setting in `endstone.toml`. NetherNet servers now advertise the address players connect to.
- The `network.ipv6` setting in `endstone.toml`.

### Fixed

- Fixed a NetherNet server on Linux refusing to start with its port in use when restarted right after stopping.
- Fixed `ServerListPingEvent.address` being empty for a NetherNet server-list ping.
- Fixed a cancelled `ServerListPingEvent` answering a NetherNet server-list ping with an error instead of not answering.
- Fixed `str()` on a `Vector` ending in a stray comma, and `Colors::BLACK` being a fully transparent red.
- Fixed a Linux server hanging instead of stopping on Ctrl+C, SIGTERM or `docker stop`, and `docker stop` or a SIGINT sent to the `endstone` command not reaching the server.
- Fixed `str()` on a `Translatable` giving the object's address instead of its text.
- Fixed `ServerLoadEvent` not being a `ServerEvent` in Python and `ServerLoadEvent.LoadType.RELOAD` missing even though `/reload` fires it.
- Fixed the server crashing when a `STARTUP` plugin used `Server.online_players`, `Server.get_player()`, `Server.get_map()`, `Server.create_scoreboard()` or `Server.reload_data()` before the level loaded.
- Fixed a `MapRenderer` that removed itself from its `MapView` inside `render()` crashing the server.
- Fixed a Linux server crashing at start when a preloaded allocator such as mimalloc mapped memory ahead of the server executable.
- Fixed `EffectType.HERO_OF_THE_VILLAGE` naming no effect; it is now `minecraft:village_hero`.
- Fixed `Enchantment.FORTUNE` missing from Python.
- Fixed a plugin command that throws an exception giving its sender no error, as Paper does.
- Fixed an unregistered command or alias staying in the command list sent to players.
- Fixed `Server.dispatch_command()` rejecting the sender a command received from `/execute` or a command block.
- Fixed `Server.dispatch_command()` collapsing the spaces inside a quoted argument of a vanilla command.
- Fixed `ActorDeathEvent` sometimes not being called when a mob died.
- Fixed setting `Mob.max_health` below a mob's health leaving the health above the new maximum.
- Fixed `PlayerBedLeaveEvent` only being called when a player pressed the leave button, never when morning came or the bed broke, and reporting the respawn point as its `bed`.
- Fixed `PlayerChatEvent.message` and `PlayerChatEvent.player` being ignored unless the format was changed as well.
- Fixed `PlayerPortalEvent.to_location` being ignored.
- Fixed a cancelled `PlayerJumpEvent` ignoring the `from_location` a listener set.
- Fixed assigning `ItemStack.type` leaving the item unchanged.
- Fixed `ItemStack.set_item_meta()` accepting a `MapMeta` that holds map data for an item that is not a filled map.
- Fixed iterating an `Inventory` never ending, and `inventory[index]` returning `None` past its end instead of raising `IndexError`.
- Fixed an `Enchantment` used as a key in a dict or set not matching its id string.
- Fixed `Score.objective` reading freed memory once the `Score` it came from was dropped.
- Fixed the server crashing when a plugin kept an event's block and used it later.
- Fixed the server crashing when a server-list ping arrived while a plugin registered or unregistered event listeners.
- Fixed the server crashing when a plugin messaged players or sent them titles, sounds, forms or packets from another thread.
- Fixed the default permission lists keeping a permission that `PluginManager.remove_permission()` had already freed.
- Fixed `Permission.add_parent()` and `Permission.permissibles` reading an uninitialised field on a permission that was never registered with a plugin manager.
- Fixed `Plugin.default_permission` never reaching the entries in `Plugin.permissions` that set no `default` of their own.
- Fixed `BlockFormEvent` never being called when lava turns into obsidian, cobblestone or basalt.
- Fixed `ItemType` and `BlockType` not matching their id string in a dict or set, and `BlockType` equality.
- Fixed the server crashing when a message contained invalid UTF-8, such as a mob's name tag in a death message (#579).
- Fixed a server crash when an item carries an unknown enchantment id.
- Fixed plugins failing to configure on Windows when built with Visual Studio's compiler or generator, or a CMake older than 3.29.
- Fixed plugins not finding programs such as git or ffmpeg on the server's PATH, and `sys.prefix` not naming the server's virtual environment.
- Fixed a Ctrl+C or SIGTERM during a stop killing the server before it finished saving.
- Fixed players being unable to join a server run in Docker from `docker-compose.yml` or the docs, which published port 19132 over UDP only.
- Fixed `ActorExplodeEvent.block_list` and `BlockExplodeEvent.block_list` reading freed memory when a Python plugin assigned a filtered copy of the list.
- Fixed `ItemStack` raising `RuntimeError` instead of `ValueError` for an unknown item type.
- Fixed `PlayerInventory.item_in_off_hand` returning an air `ItemStack` instead of `None` for an empty off hand.

### Security

- The server now limits how fast a client may send packets, how large they may be, and how often and how many times at once one address may connect, including over NetherNet, set by `[packet-limiter]` and `settings.connection-throttle` in `endstone.toml`.
- Clients that have not started logging in within 10 seconds, not logged in within 30 seconds, or made no progress for 5 minutes while joining are now disconnected.
- Connections from IP-banned addresses are now refused before they log in.

## [0.11.16] - 2026-11-16

### Added

- Added support for BDS version 1.26.65.

### Changed

- Improved the performance of liquid spreading when no plugin listens to `BlockFromToEvent` (#562).

### Fixed

- Fixed plugin commands with an optional argument before a `message` argument failing with "Command version mismatch" when the message is left out (#559).
- Fixed setting `score_tag` on an actor other than a player crashing the server.
- Fixed cancelling `PlayerDropItemEvent` on Linux doubling the stack the player tried to drop.
- Fixed NetherNet servers showing up in the LAN tab when `enable-lan-visibility` is `false`.
- Fixed console commands piped in with Windows line endings being reported as unknown commands.
- Fixed installing a plugin wheel hanging a server started with piped input, and a newly installed wheel failing to load until a restart.
- Fixed `Plugin.save_resources()` failing when the resource sits in a folder that does not exist in the data folder yet.
- Fixed `ItemStack` equality and `is_similar()` ignoring the data value.
- Fixed the `ItemStack` constructor raising `RuntimeError` instead of `ValueError` for an amount outside 1 to 255.
- Fixed `Item.thrower` returning an invalid id instead of `None` for an item that has no thrower.
- Fixed `Skin.id` cutting the end off a skin id that does not end with the cape id (#564).
- Fixed adding or subtracting `Location`s in different dimensions giving a meaningless result instead of raising `ValueError`.
- Fixed the `MapCursor` constructor accepting a direction outside 0 to 15.
- Fixed changes to a control from `ModalForm.controls` having no effect on the form.
- Fixed `Button.icon = None` raising instead of clearing the icon.

## [0.11.15] - 2026-10-28

### Added

- Added support for BDS version 1.26.60.
- `ServerListPingEvent` is now called for NetherNet signaling pings, so plugins can change what a NetherNet client sees.

### Changed

- Improved the performance of cancellation checks and updates in Python event handlers.
- Each cancellable Python event class now defines its own cancellation properties and methods.
- Improved the performance of `PacketSendEvent` and `PacketReceiveEvent` on servers with many players.

### Fixed

- Fixed the server crashing on startup when `enable-script=false` is set in `server.properties` (#553).
- Fixed `/ban`, `/ban-ip` and plugin commands with an optional `message` argument sending an ambiguous command syntax to clients (#554).
- Fixed `ServerListPingEvent` not being called when the server's ping response is 128 bytes or longer, such as with a long `server-name` (#556).
- Fixed the launcher reporting a BDS without `version.txt` as `v0.0.0` and exiting without a message when the update prompt is declined (#545).
- Fixed showing more than one boss bar to a player at a time (#525).
- Fixed the server crashing when `Server.reload()` is called from inside a scheduled task.
- Fixed a player whose `PlayerLoginEvent` was cancelled being announced as having left the game.
- Fixed `PlayerInteractEvent.clicked_position` reporting world coordinates on a right click; it is now the position within the block, and `None` on a left click.
- Fixed `Player.skin` returning the skin a player joined with after they change it.
- Fixed `Player.scoreboard` sending nothing to the player, leaving the old scoreboard on screen.
- Fixed a malformed form response logging a callback error instead of closing the form.
- Fixed registry entries such as `ItemType` and `BlockType` becoming invalid after `/reload`.
- Fixed plugins that create a bStats `Metrics` never being freed on `/reload`.
- Fixed unregistering a plugin command clearing enum values it did not create.
- Fixed plugins loaded at `STARTUP` being unable to register or dispatch commands.

## [0.11.14] - 2026-10-12

### Added

- Added support for Python 3.15.

### Changed

- Improved the performance of sending and receiving packets when no plugin listens for `PacketSendEvent` or `PacketReceiveEvent`.
- Improved the performance of packet compression.
- Improved server performance when many chunks are loaded, such as when players are spread out across the world.
- Improved server performance when players explore with client-side chunk generation enabled.
- Reduced the cost of random block ticks.
- Improved server performance with many players online.
- Reduced the cost of the locator bar with many players online.
- Improved server performance while many players wait for new terrain to load, such as after joining or teleporting.
- Improved how quickly new terrain generates.
- Linux servers now use mimalloc as the memory allocator unless `LD_PRELOAD` names another allocator or `libc.so.6`.
- New servers now default to a `view-distance` of 10 in `server.properties`.
- New servers now keep the vanilla default `client-side-chunk-generation-enabled=true`.

### Removed

- **BREAKING**: Dropped support for Python 3.10.

### Fixed

- Fixed a packet sent from a `PacketSendEvent` handler replacing the packet that was being sent.
- Fixed `PacketSendEvent` reporting the wrong player and sub-client ID for packets sent to a split-screen player.
- Fixed `PacketReceiveEvent` reporting the wrong player and sub-client ID for packets sent by a split-screen player.
- Fixed MSPT leaving out network and other work outside the level tick, and rounding to whole milliseconds.
- Fixed the hidden DevTools window using CPU on Windows.
- Fixed `/status` freezing the server for a moment on Windows.
- Fixed the scheduler's idle threads using CPU.

## [0.11.13] - 2026-10-06

### Added

- Added support for BDS version 1.26.52.
- The logger handles ANSI escape codes alongside `§` colour codes, so a plugin can log text that is already coloured. Colour sequences reach the console as written, and every escape sequence is stripped from the log file, which previously kept them verbatim.

### Changed

- Operators can run cheat commands such as `/give` and `/tp` without turning on cheats for the world.
- Improved the performance of Python callbacks on the server thread.
- Python thread-local and context-variable state now persists across callbacks on the server thread.

### Fixed

- Fixed `network.stun-servers` having no effect on NetherNet, which left a server behind NAT unable to discover and advertise its public address.
- Fixed a C++ plugin rejected for an incompatible API version staying loaded.
- Fixed `PlayerDropItemEvent` firing for a player who has not finished joining.
- Fixed `Dimension.actors` and `Level.actors` leaving out connected players.
- Fixed `BlockType.translation_key` returning a key the client cannot translate.
- Fixed Python raising a generic `TypeError` instead of the intended error when a colour, image or UUID argument has an invalid value.
- Fixed `BossBar.remove_player` hiding the bar from a player who was never added to it.
- Fixed the server slowing down over time on Windows as maps are loaded (#537).
- Fixed `MapInitializeEvent` not firing on Windows for maps loaded from the world.
- Fixed `MapInitializeEvent` not firing on Linux for a map inside a chest or other container when its chunk loads.
- Fixed redstone using more memory and getting slower over time when a block next to a torch, repeater or lever is broken and replaced again and again, such as by a piston clock.

## [0.11.12] - 2026-09-20

### Added

- On NetherNet, STUN servers can now be configured under `network.stun-servers` in `endstone.toml`, so a server behind NAT can tell clients its public address.

### Fixed

- Endstone no longer sets `server-udp-ports` on NetherNet servers, which narrowed Bedrock's UDP port window to the single port every session had to share.
- Fixed teleporting an actor or a player to a location in another dimension, which BDS ignored. Introduced in 0.11.11 along with BDS 1.26.51 support.
- Fixed the location a player is moved to when they travel through a portal, and the locations `PlayerPortalEvent` reports. Introduced in 0.11.11 along with BDS 1.26.51 support.
- Fixed poplar leaves decaying with the trunk still standing. The leaf-decay check did not count poplar logs and wood as part of a tree, and did not recognise the three poplar leaf blocks as leaves (#536).
- Fixed the server slowing to a few ticks per second over time on worlds that contain maps. Introduced in 0.11.11.
- Fixed `MapInitializeEvent` firing over and over for a map that was already loaded.
- Fixed a map showing only one marker, which hid explorer map targets and the markers of other players (#517).
- Fixed `MapView.is_virtual` always reporting `true`, even when the map has no plugin renderer.
- Fixed decorations on a map that no plugin renders losing their colour.
- Fixed a custom map renderer blanking the map unless it painted every pixel.
- Fixed a map item losing whether it shows markers when a plugin edited its item metadata.
- Fixed a crash when the server saved the scoreboard after a plugin reset an entry's scores or moved a player to another scoreboard (#539).
- Fixed unregistering a scoreboard objective leaving a stale reference to it behind.

## [0.11.11] - 2026-09-16

### Added

- Added support for BDS version 1.26.51.
- On NetherNet, `server-udp-ports` now defaults to `server-port` when not set.
- On NetherNet, the server now refuses to start when `server-port` is already in use.

### Fixed

- Fixed updating the server leaving out new commented-out `server.properties` entries and restoring entries you had commented out.
- Fixed `Player.get_address()` returning an empty address on NetherNet.
- Fixed `ServerListPingEvent` not firing on NetherNet.
- Fixed `Server.port` and `Server.port_v6` returning 0 on NetherNet.
- Fixed a crash in `MapView` after Bedrock recreated or reloaded a map.
- Fixed `Server.port_v6` returning 65535 on RakNet when IPv6 is disabled.
- Fixed the Python type stubs for `Plugin` missing inherited members such as `logger` and `server`.
- Fixed a malformed `banned-players.json` or `banned-ips.json` being ignored without a log message.
- Fixed `WritableBookMeta`, `BookMeta` and `CrossbowMeta` reaching Python as `ItemMeta`.
- Fixed two handles to the same scoreboard objective not comparing equal.
- Fixed a crash when a player used an empty item while a behavior pack listened to `world.beforeEvents.itemUse` (#528).
- Fixed maps showing only the viewer's own marker (#517).
- Fixed boss bars disappearing after a player changes dimension.
- Fixed `Player.ping` returning a stale average on NetherNet.
- Fixed `Location` not supporting `+` and `-` with a `Vector`, or `*` with a number.

### Security

- Rate-limited `NetworkStackLatencyPacket` in `packetlimitconfig.json`.

## [0.11.10] - 2026-08-28

### Added

- Added support for BDS version 1.26.45.

### Changed

- **BREAKING**: The server no longer listens on IPv6 by default. Set `network.ipv6` to `true` in `endstone.toml` to enable it.

### Fixed

- Fixed items vanishing when `PlayerDropItemEvent` is cancelled for a main-hand drop (#375).

## [0.11.9] - 2026-08-17

### Added

- Added support for BDS version 1.26.44.
- `PlayerInteractEvent` now fires with the `LEFT_CLICK_AIR` action (#316).
- `endstone.block.BlockType` is now importable from Python.

### Changed

- **BREAKING**: `EnchantmentRegistry` and `ItemRegistry` are no longer importable from `endstone` (Python). Use `Server.get_registry()`.

### Fixed

- Fixed a plugin's services not being unregistered when the plugin is disabled.
- Fixed unreadable archives in `logs/`.
- Fixed the last lines of a session missing from `logs/`.
- Fixed `Metrics` reporting the emulated architecture instead of the host's (Python).
- Fixed ARM servers reporting `arm64` to bStats on Windows instead of `aarch64`.
- Fixed `from endstone import ItemRegistry` raising `AttributeError` (Python).
- Fixed scoreboard score removals being misread by clients older than 1.26.44.
- Fixed truncated or corrupt NBT being accepted and empty lists being rejected.
- Fixed `server.properties` not gaining new entries after a BDS update.
- Fixed `Player.address` being unreadable after the player's connection has closed.
- Fixed the server list entry losing its editor world and hardcore fields when a plugin listened for `ServerListPingEvent`.

## [0.11.8] - 2026-08-07

### Fixed

- Fixed a crash on Windows when reading the item charged into a crossbow.
- Fixed clients timing out on the connection screen when the world's `LANBroadcast` flag is off. Servers with `enable-lan-visibility=false` are advertised again as well (#423, #465).

## [0.11.7] - 2026-08-05

### Added

- Added support for BDS version 1.26.40.
- Added equality comparison, hashing and `std::format` support to `endstone::SocketAddress` (C++).

### Changed

- `/reload` now waits up to 2.5 seconds for running async tasks to finish.
- A shared library in `plugins/` without an entry point is now only reported as an error if its name starts with `endstone_`.
- Log files now show the thread name instead of the thread id.
- `endstone_add_plugin` now builds plugins with hidden symbol visibility on Linux.

### Fixed

- Fixed a resource pack being applied twice when it is both listed in `world_resource_packs.json` and present in `resource_packs/`.
- Fixed memory corruption on Linux when a soft enum was updated.
- Fixed clients being disconnected by a custom map render when the map tracks no entities (#459).
- Fixed events fired from `on_load`, or from `on_enable` of a `load: startup` plugin, being rejected as asynchronous.
- Fixed every script log line being followed by a blank line.
- Fixed the `endstone` launcher exiting with `Aborted!` and code 1 on Ctrl+C.
- Fixed `Scheduler.is_running()` returning the opposite value for async tasks.
- Fixed crashes and leaks around async tasks (#436).
- Fixed cancelled tasks holding on to their callbacks until their scheduled tick.
- Fixed `PluginLoader.disable_plugin` enabling the plugin instead of disabling it (Python).
- Fixed a crash when converting NBT containing an empty byte array to a string (#443).
- Fixed death messages for entity and projectile kills showing the generic message (#438).
- Fixed C++ plugins failing to compile with libc++ 18 (#437).
- Fixed C++ plugins on Linux compiling against libstdc++ when Endstone is consumed via CMake FetchContent.
- Fixed the public C++ headers including `<Windows.h>`.

## [0.11.6] - 2026-07-10

### Added

- Added support for BDS version 1.26.33.

### Changed

- The interactive console is now enabled by default on all platforms. Pass `--no-interactive` to disable it.

### Fixed

- Fixed `start.cmd` possibly launching the Microsoft Store Python stub.
- Fixed the interactive console not submitting commands under panels such as Pterodactyl.
- Fixed the crash reporter failing to start on Linux with `error while loading shared libraries: libc++-*.so` (#429).
- Fixed custom map renderers not being called when the map had no decorations (#426).
- Fixed death messages not showing in chat (#424).
- Fixed a crash on server shutdown when plugins were loaded (#339).

## [0.11.5] - 2026-07-05

### Added

- Added support for BDS version 1.26.32.

### Changed

- **BREAKING**: Standalone bundles now ship for both Windows and Linux and provision Python with [uv](https://docs.astral.sh/uv/) instead of bundling an interpreter. The `bin/python/` directory is gone.
- **BREAKING**: Removed `scripts/autoinstall.sh`.

### Fixed

- Fixed a crash on startup when a behavior pack registered a custom command with non-ASCII characters (#406).
- Fixed a `resource deadlock would occur` crash when reloading or cancelling tasks while an async task was pending (#351).
- Fixed scheduled tasks ignoring their delay when registered during plugin enable or `ServerLoadEvent` (#317).
- Fixed a use-after-free crash when a client was disconnected on a connection that was already closing (#395).
- Fixed a crash on Linux when a campfire finished cooking an item.

## [0.11.4] - 2026-05-25

### Added

- Added support for BDS version 1.26.20.

### Fixed

- Fixed optional `message`-type command parameters being received as `['']` instead of `[]` when the argument was omitted.
- Fixed `Player.send_message` silently sending malformed packets when given an empty message. Empty messages are now rejected with an error.

## [0.11.3] - 2026-04-02

### Added

- Added support for BDS version 1.26.12.
- Added `BlockType` to the registry API.
- Added `Lunge` enchantment type for spears.

### Fixed

- Fixed `PacketReceiveEvent` error messages to include the packet ID for easier debugging.
- Fixed `TextPacket` and `InventorySlotPacket` serialization causing bad packet disconnections.
- Fixed `Translatable` messages being sent as raw `Translate` type instead of JSON `TextObject` (#344).
- Fixed several issues in the metrics module.

## [0.11.2] - 2026-03-02

### Added

- Added support for BDS version 1.26.3.1.
- Added `BlockExplodeEvent` for non-actor explosions (e.g., bed in the Nether, respawn anchor in the Overworld).
- Added `Player.send_map()` method for sending full map data to players, enabling custom map renderers to push updates
  on demand (e.g., animated maps via the scheduler).

### Fixed

- Fixed a crash caused by vulnerabilities introduced in Mojang's RakNet modifications (MCPE-228407).
- Fixed missing exports for `BlockFormEvent`, `BlockFromToEvent`, and `BlockGrowEvent` events.

## [0.11.1] - 2026-02-20

### Added

- Added support for BDS version 1.26.1.1.
- Added `ListTag.to_list()` and `CompoundTag.to_dict()` methods (Python) that recursively convert NBT tag trees to
  native Python data structures (`list` and `dict`).
- Exported `attribute`, `effect`, `nbt`, and `potion` submodules from the top-level `endstone` Python package.
- C++ API headers are now self-contained and no longer require additional standard library includes.

### Changed

- **BREAKING**: `ServerListPingEvent.remote_host` and `ServerListPingEvent.remote_port` properties have been replaced by
  a single `ServerListPingEvent.address` property that returns a `SocketAddress`.

### Fixed

- Fixed `PlayerMoveEvent` and `PlayerJumpEvent` not firing.
- Fixed `WeatherChangeEvent` and `ThunderChangeEvent` not firing.
- Fixed `ServerListPingEvent` not firing.
- Fixed `Enchantment` objects being unhashable, preventing their use as dictionary keys and in sets.
- Fixed a duplicate keyword argument error when loading Python plugins that define a `name` class attribute.
- Fixed several issues that caused the Map API to not work correctly in some occasions. Maps now behave consistently
  across different platforms.

## [0.11.0] - 2026-02-13

### Added

- Added support for BDS 1.26.0.
- **NBT API**: Plugins can now read, create, and manipulate NBT data directly. All 11 standard tag types are supported (
  `ByteTag` through `CompoundTag`), with full Python bindings. `CompoundTag` works like a dictionary and `ListTag` like
  a list. Tags can be printed in SNBT format for debugging.
- **ItemStack NBT access**: Read and write NBT data on items using `ItemStack.nbt` (Python) / `ItemStack::getNbt()` and
  `ItemStack::setNbt()` (C++). Useful for inspecting or modifying item data directly.
- **Enchantment API**: All 33 vanilla enchantments are available as named constants. Plugins can check max level,
  conflicts between enchantments, and whether an enchantment can be applied to a given item. Accessible via the new
  Registry system.
- **Map API**: Plugins can now create and customise in-game maps. Draw pixels and images on the map canvas, add map
  cursors (24 types including Player, Mansion, Monument, and TrialChambers), control scale and center position, and
  listen for `MapInitializeEvent` when a new map is created.
- **New events**:
    - `BlockFromToEvent`: fires on liquid flow teleportation. Cancellable.
    - `PlayerPortalEvent`: fires when a player enters a portal, with access to source and destination locations.
      Cancellable.
    - `PlayerDimensionChangeEvent`: fires when a player moves between dimensions (Overworld, Nether, The End).
- **New ItemMeta types**:
    - `BookMeta`: read and write signed book title, author, generation, and pages.
    - `WritableBookMeta`: manage book-and-quill pages.
    - `CrossbowMeta`: inspect and modify loaded crossbow projectiles.
- **Command system**: Commands can now accept entity type arguments with tab completion via the new `entity_type`
  parameter type.
- **Dimension API**: `Dimension.spawn_actor()` creates an entity at a given location. `Dimension.drop_item()` drops an
  item on the ground as a collectible entity.
- **Mob API**: `Mob.max_health` is now writable, allowing plugins to change a mob's maximum health.
- **Interactive console**: New console experience with persistent command history across server restarts. Enabled by
  default on Windows, disabled on Linux. Use `--interactive` / `--no-interactive` CLI flags to override, or set the
  `ENDSTONE_USE_INTERACTIVE_CONSOLE` environment variable.
- **Crash reports**: Server crashes now automatically save a report to `crash_reports/` with cleaned-up stack traces for
  easier debugging.
- **`endstone.asyncio` module**: Run async code from plugins using a background event loop. Call `submit(coro)` to
  schedule a coroutine and get a `Future` back, without blocking the server thread.
- **Registry system**: A unified way to look up game objects (e.g., enchantments) by their identifier. Supports lookup,
  existence checks, and iteration.
- **BossBar**: Added `CREATE_FOG` flag to control whether a boss bar creates fog effects for players.
- **Logging**: Rotated log files are now gzip-compressed to save disk space.
- **`endstone.metrics` module**: Built-in [bStats](https://bstats.org) integration for plugin analytics. Create a
  `Metrics` instance with your plugin and service ID to start reporting. Includes 8 chart types: `SimplePie`,
  `AdvancedPie`, `DrilldownPie`, `SingleLineChart`, `MultiLineChart`, `SimpleBarChart`, `AdvancedBarChart`, and
  `CustomChart`. Data is submitted asynchronously via `endstone.asyncio`.
- **`ItemStack.translation_key`** property for getting an item's localisation key.
- Added support for Python 3.14.

### Changed

- **BREAKING**: `NamespacedKey` has been replaced by `Identifier<T>`, a type-safe template that parses `"namespace:key"`
  strings and defaults to the `"minecraft"` namespace. C++ plugins must update all references. In Python, identifiers
  are simply strings.
- **BREAKING**: `Result<T>` has been removed. API methods now return values directly and throw exceptions on invalid
  input via `Preconditions` checks. These exceptions signal programming errors (e.g., passing invalid arguments).
  Affected areas include health, distance calculations, boss bar progress, colour construction, and scoreboard
  operations. Python plugins are unaffected.
- **BREAKING**: Dimension argument reordered and made optional in several APIs. Call sites may need updating.
- Health methods (`get_health`, `set_health`, `get_max_health`, `set_max_health`) moved from `Actor` to `Mob`, since
  only mobs have health.
- `PlayerDeathEvent` now extends `ActorDeathEvent` instead of `PlayerEvent`.
- Default config file renamed from `endstone.toml` to `endstone.default.toml`.
- Enchantment APIs now use typed `EnchantmentId` constants instead of raw strings.
- Dropped Python 3.9 support (end-of-life). Minimum version is now Python 3.10.
- Crash stack traces are now cleaner and easier to read.
- Suppressed verbose BDS content logs and database auto-compaction messages to reduce log clutter.

### Fixed

- Fixed log files not reopening properly after rotation, which could cause logs to be written to stale files.
- Fixed Python interpreter not being found reliably in multi-Python environments.
- Fixed a crash on server shutdown.
- Fixed plugin loading failing in environments where `pip` is not available (such as `uv`), since `pip` is used at
  runtime to install plugins from file.

## [0.10.18] - 2025-12-11

### Fixed

- Patched a vulnerability where a malformed login packet could crash the server.

## [0.10.17] - 2025-12-11

### Changed

- Verbose content logs are now suppressed.

### Fixed

- Resolved several crashes.

## [0.10.16] - 2025-12-11

### Added

- Added support for BDS version 1.21.130.4.

## [0.10.15] - 2025-11-21

### Added

- Added support for BDS version 1.21.124.2.

## [0.10.14] - 2025-11-18

### Added

- Enable packet rate limiting by default to prevent packet flooding.
- Enabled connection frequency limiting to prevent abuse.

### Fixed

- Patched a vulnerability that allows malicious clients to continue sending packets after the connection is closed.

## [0.10.13] - 2025-11-18

### Fixed

- Resolved a crash that could occur with certain worlds.

## [0.10.12] - 2025-11-18

### Added

- Added support for BDS version 1.21.123.2.

### Fixed

- Resolved a memory leak caused by chunks not unloading properly.
- Patched a vulnerability where a malformed login packet could crash the server.
- Patched a vulnerability where a malformed packet could freeze the server.
- Fixed a crash related to custom dimensions (LeviStone).
- IP bans are now checked before the server processes player login.

## [0.10.11] - 2025-11-06

### Added

- Added support for BDS version 1.21.121.1.

### Changed

- `PlayerChatEvent` is now triggered before Script API's `ChatSendBeforeEvent`.
- Verbose database logs (e.g. `Running AutoCompaction...`) are now suppressed.

### Fixed

- Resolved a crash that could occur when updating the scoreboard of an entity.
- `Player::setWalkSpeed` now correctly sets the player's walk speed.

## [0.10.10] - 2025-11-01

### Fixed

- `PlayerItemHeldEvent` is no longer triggered when the `from` slot is the same as the `to` slot.

## [0.10.9] - 2025-10-30

### Fixed

- Resolved crashes in the chunk-related API.
- Stack traces are no longer shown when the server fails to start due to a port conflict on Windows.
- Fixed an issue where `CommandSenderWrapper` could not capture the output of custom commands.
- Fixed an issue in the `/status` command where permission checks were not performed.
- Fixed a crash that could occur when the Minecraft service was unavailable.

## [0.10.8] - 2025-10-28

### Added

- Added support for BDS version 1.21.120.4.

## [0.10.7] - 2025-10-14

### Added

- Added support for BDS version 1.21.113.1.

### Fixed

- Resolve a crash when joining a server using a grayscale skin with an alpha channel.
- Resolve an issue where item stacks containing blocks could not be given to players.

## [0.10.6] - 2025-10-02

### Added

- Added support for BDS version 1.21.111.1.

## [0.10.5] - 2025-09-26

### Added

- Added support for BDS version 1.21.102.1.
- Added `Level::getSeed` to retrieve the seed of the current level.
- Added the `/seed` command to display the current level's seed.
- Added `PlayerChatEvent::getFormat` and `PlayerChatEvent::setFormat` to customize the message format.

### Changed

- If a command usage includes a parameter of type `message`, it must be the final parameter. No additional parameters
  are allowed after it.
- On Windows, if the automatic loopback exemption fails, a warning will be shown, but the server will no longer stop
  running.

### Fixed

- Fixed a crash that could occur when a sub-client joined.
- Ensured `Inventory::setItem` properly updates the client.
- Item data is now handled correctly during `ItemStack` construction.
- `ItemStack::setCount` now correctly updates the item count instead of clearing the entire stack.
- `PlayerChatEvent::setMessage` now correctly displays the updated message to the client.

## [0.10.4] - 2025-08-10

### Fixed

- Death messages are now correctly displayed on the death screen.
- Resolved a crash that could occur after payload updates in `PacketReceiveEvent`.
- Resolved a crash when running `/reload` after updating native plugins.

## [0.10.3] - 2025-08-06

### Added

- Added support for BDS version 1.21.100.7

## [0.10.2] - 2025-08-05

### Added

- Added support for game version 1.21.100

### Fixed

- Fixed an issue where knockback is still applied when `ActorDamageEvent` is cancelled

## [0.10.1] - 2025-07-31

### Fixed

- Fixed a crash that occurred when parsing a command with an empty message argument.
- Resolve an issue where an actor could be damaged again in their invulnerability window if the damage value from a
  prior `ActorDamageEvent` had been lowered.

## [0.10.0] - 2025-07-30

### Added

- Added support for BDS version 1.21.95.1.
- Added ability to register commands as console-only by setting `console` in the `default` field.
- Added `ItemStack::getData` and `ItemStack::setData` methods for accessing item data values.
- Added `LeavesDecayEvent` by @killcerr in [#209](https://github.com/EndstoneMC/endstone/pull/209)
- Added `BlockCookEvent` by @killcerr in [#212](https://github.com/EndstoneMC/endstone/pull/212)
- Added `PlayerItemHeldEvent` by @killcerr in [#213](https://github.com/EndstoneMC/endstone/pull/213)
- Added `PlayerInteractEvent::Action` enum for distinguishing interaction types.
- Added `BlockPistonExtendEvent` and `BlockPistonRetractEvent` for piston-related events.
- Added `PlayerBedEnterEvent` and `PlayerBedLeaveEvent` for player sleeping events by @dreamguxiang
  in [#196](https://github.com/EndstoneMC/endstone/pull/196)
- Added `Server::getProtocolVersion` to retrieve the supported network protocol version.
- Added `PlayerEmoteEvent::setMuted` to suppress server broadcasts for player emotes.
- Added `PlayerSkinChangeEvent`, triggered when a player changes their in-game skin.
- Added `Player::getEnderChest` to get a player's Ender Chest inventory.
- Added `Item` entity for dropped items.
- Added a new configuration option `commands.log` to `endstone.toml` to control whether the server logs when a player
  executes a command.

### Changed

- `PlayerInteractEvent` now triggers on right- and left-clicks with both air and blocks.
- `PlayerEmoteEvent` is now cancellable; cancelling prevents broadcasting to other players.
- Player bans and IP bans are now checked before the server sends resource packs to clients.
- `PlayerPickupItemEvent::getItem()` now returns an `Item` entity instead of an `ItemStack`.
- **BREAKING**: `Button` class has been moved from the `ActionForm` class to the `endstone.form`
  module.
- **BREAKING**: `PlayerJoinEvent`, `PlayerQuitEvent` and `PlayerDeathEvent` now use `Translatable`
  for messages by default.
- Changed VENV_DIR to "$HOME/.virtualenvs/endstone" in `autoinstall.sh` and `start.sh` to avoid polluting users' home
  directory by @GyanPrakash2483 in [#226](https://github.com/EndstoneMC/endstone/pull/226)

### Fixed

- `PlayerKickEvent` no longer triggers when `PlayerLoginEvent` is cancelled.
- Input (`stdin`) can now be passed down from a parent process when Endstone is running as a subprocess.
- `ActorDamageEvent` now respects the invulnerable time after hurt and will be triggered by damage from a potion.
- Fixed an error that could occur with `ActionForm` when a button's `onClick` is not set.
- Use the correct colour for average TPS in `/status` command output by @MisledWater79
  in [#232](https://github.com/EndstoneMC/endstone/pull/232)
- Fixed a bug where the selector argument got cut short when parsing commands.
- Fixed `Server.name` property in Python API by @cenk in [#220](https://github.com/EndstoneMC/endstone/pull/220)

## [0.9.4] - 2025-07-14

### Added

- Added support for BDS version 1.21.94.2.

## [0.9.3] - 2025-07-04

### Added

- Added support for BDS version 1.21.93.1.

## [0.9.2] - 2025-06-30

### Added

- Added support for BDS version 1.21.92.1.
- Added `ChunkLoadEvent` and `ChunkUnloadEvent`, which are called during chunk loading and unloading.
- Added `PlayerPickupItemEvent`, which is called when a player is about to pick up an item from the ground.

### Changed

- `ActorRemoveEvent` is no longer triggered if `ActorSpawnEvent` is cancelled.
- `PlayerTeleportEvent` is no longer triggered if `PlayerMoveEvent` or `PlayerJumpEvent` is cancelled.

### Fixed

- `Chunk::getZ()` now returns the correct value.
- Fixed a crash when accessing a registry entry multiple times.

## [0.9.1] - 2025-06-19

### Added

- Added support for BDS version 1.21.91.1.

### Fixed

- `ItemType::getTranslationKey` now returns the correct translation key.

## [0.9.0] - 2025-06-17

### Added

- Added support for BDS version 1.21.90.28 (preview).
- Added `PlayerConsumeItemEvent`, triggered when a player consumes an item (e.g., food, milk bucket).
- Added `PlayerMoveEvent`, triggered when a player moves.
- Added `PlayerJumpEvent`, triggered when a player jumps.
- Added the `ItemType` API to retrieve inherent attributes of a known item type, such as max durability.
- Added `Server::getPort` and `Server::getPortV6` to retrieve server ports.
- Expanded the `Inventory` API with additional methods.

### Changed

- **BREAKING**: Renamed various fields in the `Skin` class:
    - `Skin::getSkinImage` -> `Skin::getImage`
    - `Skin::getSkinId` -> `Skin::getId`
- **BREAKING**: `ItemStack::getType` now returns `ItemType` instead of `std::string`. You can still compare an
  `ItemType` with a string.
- **BREAKING**: `PacketSendEvent` and `PacketReceiveEvent` now fire for both pre-login and post-login packets.
  Ensure null safety when accessing the player object, as it may be `null` during pre-login.

## [0.8.2] - 2025-06-07

### Added

- Added support for BDS version 1.21.84.1

### Fixed

- Fixed an issue when parsing arguments in custom commands (#190)
- Ensure only certain server files are overwritten during update (#185)

## [0.8.1] - 2025-05-20

### Added

- Added support for BDS version 1.21.82.1

### Fixed

- Resolve compatibility issues with custom commands registered via the beta Script API (
  `init.customCommandRegistry.registerCommand`).
- Resolve a compatibility issue with LegacyScriptEngine when used in LeviStone, a downstream project.
- Fix [#150](https://github.com/EndstoneMC/endstone/issues/150) by allowing explicit permission grants for non-OP
  players to execute OP commands.
- `ActorDamageEvent` will no longer fire if the `damage_sensor` determines that no damage should be dealt.
- `BlockBreakEvent` will no longer fire when a player uses an item that's not supposed to break blocks in Creative mode.

## [0.8.0] - 2025-05-11

### Added

- Added support for BDS version 1.21.80.3
- Introduced a new Registry API for accessing the built-in definitions (e.g., all available enchantments via
  `Server::getEnchantmentRegistry`)
- Added ability to edit item enchantments via the `ItemMeta` API
- Added ability to get and set an item's repair cost and mark it as unbreakable via the `ItemMeta` API

### Fixed

- C++ plugins can now register event handlers for `PlayerDeathEvent`

## [0.7.3] - 2025-05-06

### Added

- Added support for Minecraft v1.21.80.
- Added divider and header for `ActionForm`.

### Fixed

- Fixed a bug where player initialization could be processed multiple times
  ([#171](https://github.com/EndstoneMC/endstone/issues/171)).
- Death message is now correctly localised on the client side.
- Python interpreter now launches correctly in multiprocessing scenarios.

## [0.7.2] - 2025-03-29

### Added

- Added support for BDS version 1.21.71.01.
- Added `getDamage` and `setDamage` to `ItemMeta` for handling item durability.
- Added `getRuntimeId` to `BlockData` to retrieve the runtime ID of a block permutation (also known as the network hash
  ID).

### Fixed

- Fixed an issue where outgoing packet statistics were not written to `packet-statistics.txt`.

## [0.7.1] - 2025-03-27

### Added

- Added support for BDS version 1.21.70.04.
- Added new `setPayload` method in `PacketSendEvent` and `PacketReceiveEvent` for editing packet contents.
- Introduced a configuration file, `endstone.toml`, for Endstone configurations.

### Changed

- Updated the behavior of server pack enforcement to match vanilla BDS: clients are not allowed to use custom packs when
  `texturepack-required` is set to `true` in `server.properties`. This behavior can be overridden by setting
  `allow-client-packs` in `endstone.toml`.

### Fixed

- Resolved a crash caused by sending packets within the `PacketSendEvent` handler.

## [0.7.0] - 2025-03-25

### Added

- Added support for Minecraft v1.21.70.
- Introduced the `Service` API, enabling plugins to register services that can be utilized by other plugins.
- Implemented dependency resolution for the plugin manager.
- Anonymous enums are now supported in command registration. For example, instead of writing  
  `/home (add|remove)<action: HomeAction>`, you can now simply write `/home <add|remove>`.
- **Inventory API**: Added a basic `ItemMeta` API, allowing you to get and set the display name and lore of an item.
- **Inventory API**: Introduced various methods to get and set items in armor slots as well as main/off-hand slots.
- **Inventory API**: Added methods to get and set the selected hotbar slot.

### Changed

- **BREAKING**: `DataPacketReceiveEvent` and `DataPacketSendEvent` have been renamed to `PacketReceiveEvent`
  and  
  `PacketSendEvent`, respectively. Both events now provide a packet ID and payload instead of a `data` field.
- **BREAKING**: `Player::sendPacket` now requires a packet ID and payload as arguments instead of a `Packet`
  object.

### Fixed

- Fixed a crash caused by a conflict with the event system of the scripting API.

## [0.6.2] - 2025-03-09

### Added

- Added support for Minecraft v1.21.62.
- Added `DataPacketReceiveEvent` and `DataPacketSendEvent` to allow viewing/intercepting low-level packet payloads.
- Added `Actor::remove` to remove an actor from its associated dimension.
- **Python API**: Added `Dimension.get_highest_block_at` to get the top non-air block at a given coordinate.

### Fixed

- Usages are now displayed correctly as percentages in `/status` command output.
- Boss bars are now displayed correctly.
- Death messages are no longer sent when the `SHOW_DEATH_MESSAGES` game rule is set to false.
- Command feedback is now suppressed when the `SEND_COMMAND_FEEDBACK` game rule is set to false.
- `PlayerJoinEvent` is now triggered after the client is fully initialized.
- Crash reporting now works properly on Linux.

## [0.6.1] - 2025-02-20

### Fixed

- Resolved a crash caused by `ProxiedCommandSender`

## [0.6.0] - 2025-02-19

### Added

- Added support for Minecraft v1.21.60.
- Added more liquid-related data to the DevTools by [@smartcmd](https://github.com/smartcmd) in #113.
- Added Sentry for crash reporting.
- Added `Player::playSound`, `Player::stopSound`, and `Player::stopAllSounds` for client-side sound playing.
- Added `Player::isSneaking` and `Player::setSneaking` to toggle the sneaking mode of a player.
- Added `Player::isSprinting` and `Player::setSprinting` to toggle the sprinting mode of a player.
- Added `PlayerGameModeChangeEvent`, triggered when a player's game mode changes. This event is cancellable.
- Added `PlayerEmoteEvent`, triggered when a player sends an emote.
- Added `PlayerRespawnEvent`, triggered when a player respawns after death.
- Added `ActorDamageEvent`, triggered when a living entity receives damage. You can cancel this event to stop the damage
  from being effective.
- Added `ActorExplodeEvent`, triggered when a mob (e.g. Creeper) explodes. You can cancel this event to stop the
  explosion.
- Added more statistics to the `/status` command (e.g., memory usage, chunk status, etc.).
- Added damage source to `ActorDeathEvent` and `PlayerDeathEvent` to retrieve information about the damager.
- Added a basic chunk API.
- Added block collision data to the DevTools by [@smartcmd](https://github.com/smartcmd) in #132.

### Changed

- **Python API**: Events that are cancellable now inherit from `Cancellable`. You can check if an event is cancellable
  by using `isinstance(event, Cancellable)`.
- `Dimension::getBlockAt` now returns a pointer to a `Block` directly instead of a `Result` wrapper, making the
  interface more concise. If the requested block is in an unloaded or unpopulated chunk, it returns an empty block.

### Fixed

- Fixed the logic of finding the Python executable associated with the current interpreter
  by [@killcerr](https://github.com/killcerr) in #114.
- Fixed the logic for parsing the `message` command parameter type.

## [0.5.7.1] - 2024-12-24

### Fixed

- Fixed an issue where the `event.is_cancelled` property in the Python binding was not writable.
- Prevented player command execution from being printed to the console if the `PlayerCommandEvent` was already cancelled
  by plugins.

## [0.5.7] - 2024-12-23

### Added

- Added getter and setter for name tags and score tags in the `Actor` class.
- Added the `Actor::getType` function to retrieve actor types (e.g., `minecraft:pig`).
- Added `isNameTagAlwaysVisible` and `setNameTagAlwaysVisible` methods to the `Actor` class to control the visibility of
  name tags.
- Implemented `/ban-ip` and `/unban-ip` commands.
- Added `Server::getIpBanList` for managing IP bans.
- Added setters for fields in `ServerListPingEvent` by [@theaddonn](https://github.com/theaddonn).
- Added a new color code (`§v`).

### Changed

- Renamed `Server::getPlayerBanList` to `Server::getBanList`.
- Removed deprecated material from DevTools by [@smartcmd](https://github.com/smartcmd).

### Fixed

- Prevented a crash caused by killing a player in a form callback, which invalidated the player object.
- Fixed an issue where the player inventory was not updated after calling `clear`.
- Fixed loading of encrypted resource packs.
- Ensured the correct plugin loader is selected when loading from a file by third-party plugin loaders
  by [@engsr6982](https://github.com/engsr6982).
- Ensured players with matching IP addresses are immediately kicked upon banning.

## [0.5.6] - 2024-12-06

### Added

- Added support for Minecraft v1.21.50 (The Garden Awakens).
- Added `Inventory::getItem` and `Inventory::setItem` methods to manipulate a player's inventory.
- Added `Inventory::getContents` method to retrieve all items in an inventory.
- Added `/ban` and `/unban` commands to add or remove players from the deny list.
- Added `/banlist [ips|players]` command to list all banned players and/or IPs.
- Added `PluginManager::loadPlugin` to allow third-party plugin loaders to load plugins from single files instead of
  directories. [#98](https://github.com/EndstoneMC/endstone/issues/98)

### Changed

- Added support for loading a mixture of folder packs listed in `world_resource_packs.json` (the conventional method)
  and zipped packs in `.zip` or `.mcpack` format placed under `resource_packs`.

### Fixed

- Fixed an issue where `block_palette.nbt` was dumped twice in the DevTools.

## [0.5.5] - 2024-10-26

### Added

- Added support for Minecraft v1.21.40 (Bundles of Bravery).
- Python plugins now receive the correct command sender type (e.g., `Player`) instead of the base type.
- Added the `Objective::isDisplayed` method to check if an objective is being displayed in any of the scoreboard slots.
- Added `Server::getOnlineMode` to check if the server is running with authentication enabled.
- Added `Actor::getScoreboardTags` to get the list of tags added to the actor.
- Added `Actor::addScoreboardTag` and `Actor::removeScoreboardTag` to modify the actor's tags.
- Added support for loading zipped resource packs. You can now put `.zip` and `.mcpack` resource packs under
  the `resource_packs` folder, and they will be loaded automatically when the server starts.
- Added support for encrypted resource packs. You can put the keys in the `.zip.key` or `.mcpack.key` format next to the
  resource packs.
- Added the `ScriptMessageEvent`, which will get called when a script message is sent using the `/scriptevent` command.
- Added `Server::getLanguage` to translate a message into a specific locale.
- Added `Actor::getHealth`, `Actor::setHealth`, and `Actor::getMaxHealth` for getting and setting actor health.
- Added `CommandSenderWrapper` to capture the output of command execution for any command sender.
- Added `Player::spawnParticle` to send a particle effect that is only visible to the player.

### Changed

- Error messages from DevTools, when OpenGL is not available, are now suppressed.
- Several API methods now throw descriptive exceptions on invalid input instead of returning error codes.

### Fixed

- Fixed a crash that occurred while handling server ping
  requests ([#60](https://github.com/EndstoneMC/endstone/issues/60)).

## [0.5.4.1] - 2024-09-19

### Fixed

- Fixed a crash that could occur when the player uses emotes.

## [0.5.4] - 2024-09-19

### Added

- Added support for Minecraft v1.21.30.
- Added support for Python 3.13.
- Added biome data to the DevTools by [@CoolLoong](https://github.com/CoolLoong).

### Changed

- **BREAKING**: `Player::performCommand` now executes the command as a Player to
  resolve [#53](https://github.com/EndstoneMC/endstone/issues/53). This means the command execution will now depend on
  the player's permissions as operator permissions are no longer granted. If you still want to have the player perform a
  command with elevated permissions, consider using `Server::dispatchCommand` to execute
  `execute as {player_name} run {command}`.

### Fixed

- `Actor::isOnGround`, `Actor::isInWater`, and `Actor::isInLava` now return the correct values.
- Fixed a typo in the documentation by [@thatgurkangurk](https://github.com/thatgurkangurk).
- Fixed the command parser logic for chained commands.
- Fixed a crash when spawning a simulated player.

## [0.5.3] - 2024-09-12

### Added

- Added support for Minecraft v1.21.23.
- Introduced the `BlockData` class, which encapsulates both the block type and a specific state from all possible block
  states.
- Block types and block states can now be used as command arguments.
- Added `PlayerKnockbackEvent`, triggered when a player receives knockback. Developers can modify the knockback that the
  player will receive.
- Added `PlayerKickEvent`, triggered when a player is kicked from the server, allowing for customization of kick
  messages.
- Introduced the `BlockState` class, representing a snapshot of a block at a specific point in time.
- `PlayerJoinEvent` and `PlayerQuitEvent` now include getter and setter methods for customizing join/quit messages.
- Integrated bStats metrics.

### Changed

- **BREAKING**: Renamed `Server::getNewScoreboard` to `Server::createScoreboard` for consistency with other
  methods like `createBossbar` and `createBlockData`.
- Lifted the restriction on the `/reload` command for console use. It can now be executed in-game.

### Fixed

- Enforced the use of libc++ for C++ plugins on Linux to resolve symbol errors.
- `Player::setExpProgress` now correctly sets experience progress without precision loss.
- Fixed an issue where death messages were being sent to players twice.
- Resolved a crash when calling `ItemStack::getType` on an item from `PlayerInteractEvent` when the player interacts
  with a block with bare hands.
- `PlayerInteractEvent::hasItem` now correctly returns `false` if the player has no item in hand when interacting.

## [0.5.2] - 2024-08-30

### Added

- Support for Minecraft v1.21.22.
- Boss bar API.
- `Block::getRelative` to get a block relative to a block face.
- `BlockBreakEvent` triggered when a player breaks a block.
- `BlockPlaceEvent` triggered when a player places a block against another block.
- `PlayerInteractEvent` triggered when a player right-clicks a block.
- `PlayerInteractActorEvent` triggered when a player interacts with an actor.
- An auto installer script for installing Endstone on Linux (thanks to [@legitbox](https://github.com/legitbox)).

### Changed

- Check chunk states before getting the block in `Dimension::getBlockAt`.

### Fixed

- [#38](https://github.com/EndstoneMC/endstone/issues/38) - Plugins can now be properly loaded inside a virtual
  environment on Linux.

## [0.5.1] - 2024-08-24

### Added

- Support for Minecraft v1.21.20.
- `Player::getScoreboard` and `Player::setScoreboard` methods to allow each player to have their own scoreboard (
  separate from the main shared scoreboard).
- `PlayerTeleportEvent`, which is called when a player is teleported from one location to another.
- `Actor::teleport` method to teleport an actor to a given location or actor.
- The server can now be gracefully shut down when `Ctrl` + `C` is pressed.
- `/status` command to show the uptime and performance of the server.
- Basic network API to allow plugins to send custom packets. Currently, only `SpawnParticleEffectPacket` is supported.
- `/reload` command to reload plugins in addition to addons.
- `Player::sendToast` method to send a toast message to players.
- Furnace-related item data to DevTools by [@smartcmd](https://github.com/smartcmd).

### Changed

- `Player::isOp` and `Player::setOp` methods are now consistent with the similar methods in the scripting API.
- The fix for the warning message about empty packets is now redundant and has been removed.
- **BREAKING**: `Server::getLevels` has been replaced by `Server::getLevel`.
- **BREAKING**: `Player::getDeviceId` now returns a string object instead of a UUID object, as it is not
  guaranteed to be a UUID on all platforms.

### Fixed

- [#29](https://github.com/EndstoneMC/endstone/issues/29) - Commands will no longer be sent to a player who doesn't have
- [#32](https://github.com/EndstoneMC/endstone/issues/32) - Creating an action form without an `on_submit` callback will
  no longer crashes the server
- Plugin config files are now always read and written in UTF-8 encoding.
- Added a missing parameter to `ActionForm::addButton`.
- Action forms without any buttons can now be displayed correctly on the client side.
- The Python executable can now be located in multiple possible locations on Linux.

## [0.5.0] - 2024-07-29

### Added

- Support for Minecraft v1.21.3.
- `Actor::getId` function to get an actor's unique id, persisting between server runs.
- `Actor::isDead` function to check if an actor is marked for removal post-death.
- `ActorTeleport` event that triggers when an entity teleports (e.g., Enderman, Wolf).
- `Mob::isGliding` function to check if a living entity is gliding.
- `Player::sendTitle` and `Player::resetTitle` functions for sending and resetting an on-screen title.
- `Player::transfer` function to transfer a player to another server.
- `Player::getXuid` to get the Xbox User ID (XUID) of the player.
- Python: package metadata can now be used as a fallback for plugin metadata.
- Python: `isinstance` function can now be used to check if a `CommandSender` is a `Player` or `ConsoleCommandSender`.
- **Experimental** Scoreboard API.
- **Experimental** Form API.

### Changed

- `Player` class now inherits from the `Mob` class instead of `Actor` class.
- **BREAKING**: Plugin names should only contain lowercase letters, numbers, and underscores. Use the prefix
  property to display a different name for the plugin logger.
- **BREAKING**: The `player.ping` property now returns an `int` instead of `datetime.timedelta`.

### Fixed

- Fixed a crash when setting the maximum number of players.
- Fixed issue that python executable cannot be located when running in a virtual environment.

## [0.4.10] - 2024-07-10

### Added

- Support for Minecraft v1.21.2.
- `Player::getSkin` method to retrieve the current skin of a player.
- Support for recipes with output items possessing NBT (Named Binary Tag) tags. These tags are now also included
  in the dumped data.

### Fixed

- Issue with shaped recipes. Recipes that have item tags as input (instead of item names) can now be dumped correctly.

## [0.4.9] - 2024-07-05

### Added

- Support for Minecraft v1.21.1.
- `ActorDeathEvent` and `PlayerDeathEvent` triggers when an actor or a player dies.
- `Player::giveExp` and `Player::giveExpLevels` functionality for adding experience points/levels added.
- `Player::getAllowFlight` and `Player::setAllowFlight` to check or grant the ability for players not in creative mode
  to fly.
- `Player::setFlying` to toggle a player's flying status.
- An overload of `sendMessage` to allow sending of translatable messages with parameters that will be localized on the
  client side.
- `Player::getExpProgress` and `Player::setExpProgress` to get or set a player's progress towards the next level.
- `Player::getExpLevel` and `Player::setExpLevel` to get or set a player's current experience level.
- `Player::getTotalExp` to get the total amount of experiences a player has collected.
- `Player::getLocale` to get the player's current locale.
- `Player::getDeviceId` and `Player::getDeviceOS` to get information related to player's device.
- A DevTools to help community projects get necessary data from BDS (currently only available on Windows). To open the
  DevTools, use command `/devtools` in the console.

### Changed

- `Permissible.op` property in the python binding is renamed to `Permissible.is_op`.
- Crash dumps will now print system and version info in addition to stacktraces.

### Fixed

- Suppressed warning message about empty UDP packets from the output.

## [0.4.8.1] - 2024-06-15

### Added

- Support Minecraft v1.21 (Tricky Trials)

### Fixed

- `Player::getPing` now returns correct value instead of -1 on Linux.
- `Player::isFlying` now works correctly in all conditions.
- Calling python binding of `Server::getPlayer` with uuid no longer crashes.
- Fixed a regression in vanilla command permissions.
- Permission attachment now works as expected.

## [0.4.7] - 2024-06-13

### Added

- `Player::performCommand` allows a player to execute a given command. During the command execution, the player is
  temporarily granted the operator permission.
- `Level::getDimension` and `Level::getDimensions` for getting dimensions within a specific level.
- `Actor::getDimension` for getting the dimension that an actor resides in.
- `Player::getGameMode` and `Player::setGameMode` for getting and setting a player's game mode.
- Plugin configuration for Python plugins.
- World seed will no longer be sent to the client when `client-side-chunk-generation-enabled` is disabled
  in `server.properties`.
- Command permissions are now checked before its parsing.
- `Server::dispatchCommand` allows one to dispatch a command on the server.
- `Server::getMaxPlayers` and `Server::setMaxPlayers` for getting and setting the maximum amount of players allowed to
  be logged in.
- `Server::getPlayer` now also accepts a string argument to get a player by name instead of UUID.

### Changed

- Endstone no longer requires debug symbols at runtime.

### Fixed

- `Actor::getVelocity` now returns the correct velocity when the actor rides a vehicle.
- Python plugin loader now works correctly with Python 3.9.

## [0.4.6] - 2024-05-15

### Fixed

- Improved the detection of Python executable.

## [0.4.5] - 2024-05-14

### Added

- Bootstrap now protects specific files from overwriting during update.
- Python plugin loader now loads all `*.whl` plugins under the `plguins` folder and their dependencies during server
  start up.

### Fixed

- Scheduler now works on Linux.

## [0.4.3] - 2024-05-13

### Added

- `Server::getOnlinePlayers` for getting all online players.
- `Player::kick` for kicking a specific player with a custom message.
- `Player::getPing` for getting the average latency of a connected player.
- `Actor::getLocation` and `Actor::getVelocity` for getting the location and velocity of an actor respectively.
- `Actor::getLevel` for getting the `Level` that an actor resides in.

### Changed

- `Level` is no longer created for each `Dimension` in a Minecraft world. Instead, one `Level` now manages multiple
  `Dimension`s.
- `Player::getAddress` now returns a `SocketAddress` instead of `std::string`. `Player::getPort` was removed,
  use `SocketAddress::getPort` instead.
- Executable `endstone` now accepts `--server-folder` instead of `--install-folder`, and `--no-confirm` instead
  of `--install`.
- Endstone server will now ask the user whether to update the Bedrock Dedicated Server if an older version is found.

## [0.4.2] - 2024-04-30

### Added

- `Level::getDimension` for getting the dimension of a specific level.
- `Player::getAddress` and `Player::getPort` for getting the socket address and port of a specific player, respectively.
- Logs are now written to `logs/latest.log` with rotations.
- Basic scheduler implementation, currently supporting only synchronized task execution.
- `PlayerLoginEvent` is called when a player attempts to log in.

### Changed

- Support for Minecraft v1.20.81 (Bedrock)

### Fixed

- Server no longer crashes when the weather is changed on Linux.

## [0.4.1] - 2024-04-24

### Added

- Commands executed by players are now logged to the console.
- Message of `/say` command will be logged to the console.
- `PlayerCommandEvent` is called when a player attempts to execute a command.
- `Server::broadcastMessage` for broadcasting messages to all players.
- `BroadcastMessageEvent` is called when a message is broadcast by the server.

### Changed

- Support for Minecraft v1.20.80 - Armored Paws (Bedrock)

### Fixed

- Player permissions are recalculated when the op status is changed.
- Incorrect UUID for Players corrected.

## [0.4.0] - 2024-04-20

### Added

- Event system that allows plugins to listen for specific events.
- `ServerLoadEvent` is called when a server is started up.
- `Plugin::registerEventHandler` for registering an event handler in C++ plugins.
- Decorator `@event_handler` for registering an event handler in Python plugins.
- `PluginEnableEvent` and `PluginDisableEvent` are called when a plugin is enabled or disabled.
- `ServerPingListEvent` can be listened to for customizing how the server appears in the client list.
- `ServerCommandEvent` is called when the server executes a command.
- `WeatherChangeEvent` and `ThunderChangeEvent` are called when the weather or thunder status changes in a level.
- Basic interface `endstone::Level` for a level/world.
- Basic interface `endstone::Actor` for entities/actors.
- Basic interface `endstone::Player` for players.
- `Server::getPlayer` for getting a player instance by UUID.
- `Player::sendPopup` and `Player::sendTip` for sending popup and tip messages.
- Stack traces are now printed to the console when an unrecoverable error occurs.
- `PlayerJoinEvent` and `PlayerQuitEvent` are called when a player joins and leaves the server.
- `ActorSpawnEvent` is called when an actor is spawned in the level.
- `ActorRemoveEvent` is called when an actor is removed from the level.
- `PlayerChatEvent` is called when a player sends a message.

### Changed

- Macro `ENDSTONE_PLUGIN` is improved to simplify the definition of plugin metadata.
- `ColorFormat` and `GameMode` have been moved from `endstone.util` to `endstone` in the Python package.
- Release builds now include debug information for stack trace printing.
- Support for Minecraft v1.20.73 (Bedrock)

### Fixed

- Server no longer crashes when `/listd` command is executed.

## [0.3.0] - 2024-03-21

### Added

- Basic permission systems.
- Enforced Plugin API version checks for C++ and Python plugins to ensure ABI/API compatibility.
- Commands are now defined within the plugin metadata which will be automatically registered when the associated plugin
  is enabled.
- PluginDescription properties are extended to support `website`, `load_order`, `depend`, `soft_depend`, `load_before`,
  and `provides`.

### Changed

- Improved `ENDSTONE_PLUGIN` macro to further simplify the definition of plugin metadata.
- Plugin names and websites are now displayed when using `/version [plugin: PluginName]`.
- Support for Minecraft v1.20.72 (Bedrock)

### Fixed

- C++ plugin loader now respects the `prefix` property of a plugin.

## [0.2.0] - 2024-03-19

### Added

- Basic plugin loader for C++ and Python plugins.
- Basic command system that allows plugins to register custom commands.

[Unreleased]: https://github.com/EndstoneMC/endstone/compare/v0.11.19...HEAD
[0.11.19]: https://github.com/EndstoneMC/endstone/compare/v0.11.18...v0.11.19
[0.11.18]: https://github.com/EndstoneMC/endstone/compare/v0.11.17...v0.11.18
[0.11.17]: https://github.com/EndstoneMC/endstone/compare/v0.11.16...v0.11.17
[0.11.16]: https://github.com/EndstoneMC/endstone/compare/v0.11.15...v0.11.16
[0.11.15]: https://github.com/EndstoneMC/endstone/compare/v0.11.14...v0.11.15
[0.11.14]: https://github.com/EndstoneMC/endstone/compare/v0.11.13...v0.11.14
[0.11.13]: https://github.com/EndstoneMC/endstone/compare/v0.11.12...v0.11.13
[0.11.12]: https://github.com/EndstoneMC/endstone/compare/v0.11.11...v0.11.12
[0.11.11]: https://github.com/EndstoneMC/endstone/compare/v0.11.10...v0.11.11
[0.11.10]: https://github.com/EndstoneMC/endstone/compare/v0.11.9...v0.11.10
[0.11.9]: https://github.com/EndstoneMC/endstone/compare/v0.11.8...v0.11.9
[0.11.8]: https://github.com/EndstoneMC/endstone/compare/v0.11.7...v0.11.8
[0.11.7]: https://github.com/EndstoneMC/endstone/compare/v0.11.6...v0.11.7
[0.11.6]: https://github.com/EndstoneMC/endstone/compare/v0.11.5...v0.11.6
[0.11.5]: https://github.com/EndstoneMC/endstone/compare/v0.11.4...v0.11.5
[0.11.4]: https://github.com/EndstoneMC/endstone/compare/v0.11.3...v0.11.4
[0.11.3]: https://github.com/EndstoneMC/endstone/compare/v0.11.2...v0.11.3
[0.11.2]: https://github.com/EndstoneMC/endstone/compare/v0.11.1...v0.11.2
[0.11.1]: https://github.com/EndstoneMC/endstone/compare/v0.11.0...v0.11.1
[0.11.0]: https://github.com/EndstoneMC/endstone/compare/v0.10.18...v0.11.0
[0.10.18]: https://github.com/EndstoneMC/endstone/compare/v0.10.17...v0.10.18
[0.10.17]: https://github.com/EndstoneMC/endstone/compare/v0.10.16...v0.10.17
[0.10.16]: https://github.com/EndstoneMC/endstone/compare/v0.10.15...v0.10.16
[0.10.15]: https://github.com/EndstoneMC/endstone/compare/v0.10.14...v0.10.15
[0.10.14]: https://github.com/EndstoneMC/endstone/compare/v0.10.13...v0.10.14
[0.10.13]: https://github.com/EndstoneMC/endstone/compare/v0.10.12...v0.10.13
[0.10.12]: https://github.com/EndstoneMC/endstone/compare/v0.10.11...v0.10.12
[0.10.11]: https://github.com/EndstoneMC/endstone/compare/v0.10.10...v0.10.11
[0.10.10]: https://github.com/EndstoneMC/endstone/compare/v0.10.9...v0.10.10
[0.10.9]: https://github.com/EndstoneMC/endstone/compare/v0.10.8...v0.10.9
[0.10.8]: https://github.com/EndstoneMC/endstone/compare/v0.10.7...v0.10.8
[0.10.7]: https://github.com/EndstoneMC/endstone/compare/v0.10.6...v0.10.7
[0.10.6]: https://github.com/EndstoneMC/endstone/compare/v0.10.5...v0.10.6
[0.10.5]: https://github.com/EndstoneMC/endstone/compare/v0.10.4...v0.10.5
[0.10.4]: https://github.com/EndstoneMC/endstone/compare/v0.10.3...v0.10.4
[0.10.3]: https://github.com/EndstoneMC/endstone/compare/v0.10.2...v0.10.3
[0.10.2]: https://github.com/EndstoneMC/endstone/compare/v0.10.1...v0.10.2
[0.10.1]: https://github.com/EndstoneMC/endstone/compare/v0.10.0...v0.10.1
[0.10.0]: https://github.com/EndstoneMC/endstone/compare/v0.9.4...v0.10.0
[0.9.4]: https://github.com/EndstoneMC/endstone/compare/v0.9.3...v0.9.4
[0.9.3]: https://github.com/EndstoneMC/endstone/compare/v0.9.2...v0.9.3
[0.9.2]: https://github.com/EndstoneMC/endstone/compare/v0.9.1...v0.9.2
[0.9.1]: https://github.com/EndstoneMC/endstone/compare/v0.9.0...v0.9.1
[0.9.0]: https://github.com/EndstoneMC/endstone/compare/v0.8.2...v0.9.0
[0.8.2]: https://github.com/EndstoneMC/endstone/compare/v0.8.1...v0.8.2
[0.8.1]: https://github.com/EndstoneMC/endstone/compare/v0.8.0...v0.8.1
[0.8.0]: https://github.com/EndstoneMC/endstone/compare/v0.7.3...v0.8.0
[0.7.3]: https://github.com/EndstoneMC/endstone/compare/v0.7.2...v0.7.3
[0.7.2]: https://github.com/EndstoneMC/endstone/compare/v0.7.1...v0.7.2
[0.7.1]: https://github.com/EndstoneMC/endstone/compare/v0.7.0...v0.7.1
[0.7.0]: https://github.com/EndstoneMC/endstone/compare/v0.6.2...v0.7.0
[0.6.2]: https://github.com/EndstoneMC/endstone/compare/v0.6.1...v0.6.2
[0.6.1]: https://github.com/EndstoneMC/endstone/compare/v0.6.0...v0.6.1
[0.6.0]: https://github.com/EndstoneMC/endstone/compare/v0.5.7.1...v0.6.0
[0.5.7.1]: https://github.com/EndstoneMC/endstone/compare/v0.5.7...v0.5.7.1
[0.5.7]: https://github.com/EndstoneMC/endstone/compare/v0.5.6...v0.5.7
[0.5.6]: https://github.com/EndstoneMC/endstone/compare/v0.5.5...v0.5.6
[0.5.5]: https://github.com/EndstoneMC/endstone/compare/v0.5.4.1...v0.5.5
[0.5.4.1]: https://github.com/EndstoneMC/endstone/compare/v0.5.4...v0.5.4.1
[0.5.4]: https://github.com/EndstoneMC/endstone/compare/v0.5.3...v0.5.4
[0.5.3]: https://github.com/EndstoneMC/endstone/compare/v0.5.2...v0.5.3
[0.5.2]: https://github.com/EndstoneMC/endstone/compare/v0.5.1...v0.5.2
[0.5.1]: https://github.com/EndstoneMC/endstone/compare/v0.5.0...v0.5.1
[0.5.0]: https://github.com/EndstoneMC/endstone/compare/v0.4.10...v0.5.0
[0.4.10]: https://github.com/EndstoneMC/endstone/compare/v0.4.9...v0.4.10
[0.4.9]: https://github.com/EndstoneMC/endstone/compare/v0.4.8.1...v0.4.9
[0.4.8.1]: https://github.com/EndstoneMC/endstone/compare/v0.4.7...v0.4.8.1
[0.4.7]: https://github.com/EndstoneMC/endstone/compare/v0.4.6...v0.4.7
[0.4.6]: https://github.com/EndstoneMC/endstone/compare/v0.4.5...v0.4.6
[0.4.5]: https://github.com/EndstoneMC/endstone/compare/v0.4.3...v0.4.5
[0.4.3]: https://github.com/EndstoneMC/endstone/compare/v0.4.2...v0.4.3
[0.4.2]: https://github.com/EndstoneMC/endstone/compare/v0.4.1...v0.4.2
[0.4.1]: https://github.com/EndstoneMC/endstone/compare/v0.4.0...v0.4.1
[0.4.0]: https://github.com/EndstoneMC/endstone/compare/v0.3.0...v0.4.0
[0.3.0]: https://github.com/EndstoneMC/endstone/compare/v0.2.0...v0.3.0
[0.2.0]: https://github.com/EndstoneMC/endstone/releases/tag/v0.2.0
