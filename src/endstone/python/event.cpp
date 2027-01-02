// Copyright (c) 2024, The Endstone Project. (https://endstone.dev) All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "event.h"

#include <type_traits>
#include <utility>

#include "endstone_python.h"

namespace py = pybind11;

namespace endstone::python {

template <typename T, typename... Bases, typename... Args>
static auto bind_event(py::module_ &m, const char *name, Args &&...args)
{
    auto cls = py::class_<T, Bases..., py::smart_holder>(m, name, std::forward<Args>(args)...);
    if constexpr (std::is_base_of_v<ICancellable, T>) {
        cls.def_property(
               "cancelled",
               [](const T &self) {
                   PyErr_WarnEx(
                       PyExc_FutureWarning,
                       "The event.cancelled property is deprecated and will be removed from endstone in a future "
                       "version. Use event.is_cancelled instead.",
                       1);
                   return self.isCancelled();
               },
               [](T &self, const bool value) {
                   PyErr_WarnEx(
                       PyExc_FutureWarning,
                       "The event.cancelled property is deprecated and will be removed from endstone in a future "
                       "version. Use event.is_cancelled instead.",
                       1);
                   self.setCancelled(value);
               },
               "Gets or sets the cancellation state of this event. A cancelled event will not be executed in "
               "the server, but will still pass to other plugins. [Warning] Deprecated: Use is_cancelled instead.")
            .def_property(
                "is_cancelled", &ICancellable::isCancelled, &ICancellable::setCancelled,
                "Gets or sets the cancellation state of this event. A cancelled event will not be executed in "
                "the server, but will still pass to other plugins.")
            .def(
                "cancel", &ICancellable::cancel,
                "Cancel this event. A cancelled event will not be executed in the server, but will still pass to other "
                "plugins.");
    }
    return cls;
}

void init_event(py::module_ &m, py::class_<Event, PyEvent, py::smart_holder> &event)
{
    py::native_enum<EventResult>(m, "EventResult", "enum.Enum")
        .value("DENY", EventResult::Deny)
        .value("DEFAULT", EventResult::Default)
        .value("ALLOW", EventResult::Allow)
        .finalize();

    event.def(py::init<bool>(), py::arg("is_async") = false)
        .def_property_readonly("event_name", &Event::getEventName, "Gets a user-friendly identifier for this event.")
        .def_property_readonly("is_asynchronous", &Event::isAsynchronous, "Whether the event fires asynchronously.");

    bind_event<ICancellable>(m, "Cancellable", "Represents an event that may be cancelled by a plugin or the server.");

    // Actor events
    bind_event<ActorEvent<Actor>, Event>(m, "ActorEvent", "Represents an Actor-related event.")
        .def_property_readonly("actor", &ActorEvent<Actor>::getActor, "Returns the Actor involved in this event")
        .def_property_readonly("actor_type", &ActorEvent<Actor>::getActorType, py::return_value_policy::reference,
                               "The `ActorType` of the actor involved in this event.");
    bind_event<ActorEvent<Mob>, Event>(m, "MobEvent", "Represents an Mob-related event.")
        .def_property_readonly("actor", &ActorEvent<Mob>::getActor, "Returns the Mob involved in this event")
        .def_property_readonly("actor_type", &ActorEvent<Mob>::getActorType, py::return_value_policy::reference,
                               "The `ActorType` of the actor involved in this event.");
    bind_event<ActorDamageEvent, ActorEvent<Mob>, ICancellable>(m, "ActorDamageEvent",
                                                                "Called when an Actor is damaged.")
        .def_property("damage", &ActorDamageEvent::getDamage, &ActorDamageEvent::setDamage,
                      "Gets or sets the amount of damage caused by the event")
        .def_property_readonly("damage_source", &ActorDamageEvent::getDamageSource, "Gets the source of damage.");
    bind_event<ActorDeathEvent, ActorEvent<Mob>>(m, "ActorDeathEvent", "Called when an Actor dies.")
        .def_property_readonly("damage_source", &ActorDeathEvent::getDamageSource,
                               "Gets the source of damage which caused the death.");
    bind_event<PlayerDeathEvent, ActorDeathEvent>(m, "PlayerDeathEvent", "Called when a player dies")
        .def_property_readonly("player", &PlayerDeathEvent::getPlayer, "Returns the player involved in this event.")
        .def_property("death_message", &PlayerDeathEvent::getDeathMessage, &PlayerDeathEvent::setDeathMessage,
                      "Gets or sets the death message that will appear to everyone on the server.");
    bind_event<ActorExplodeEvent, ActorEvent<Actor>, ICancellable>(m, "ActorExplodeEvent",
                                                                   "Called when an Actor explodes.")
        .def_property_readonly("location", &ActorExplodeEvent::getLocation,
                               "Returns the location where the explosion happened.")
        .def_property_readonly("block_list", py::overload_cast<>(&ActorExplodeEvent::getBlockList),
                               py::return_value_policy::reference_internal,
                               "Returns the list of blocks that would have been removed or were removed from the "
                               "explosion event.");
    bind_event<ActorChangeBlockEvent, ActorEvent<Actor>, ICancellable>(
        m, "ActorChangeBlockEvent",
        "Called when any Actor changes a block and a more specific event is not available.\n\nIt is not called for "
        "falling blocks landing or for sheep eating grass.")
        .def_property_readonly("block", &ActorChangeBlockEvent::getBlock, "Gets the block the actor is changing.");
    bind_event<ActorDismountEvent, ActorEvent<Actor>, ICancellable>(m, "ActorDismountEvent",
                                                                    "Called when an Actor stops riding another Actor.")
        .def_property_readonly("dismounted", &ActorDismountEvent::getDismounted,
                               "Gets the actor which will no longer be ridden.")
        .def_property_readonly("is_cancellable", &ActorDismountEvent::isCancellable,
                               "Gets whether this dismount can be cancelled.\n\nDismounts the server carries out "
                               "regardless, such as when the actor is destroyed or switches vehicles, ignore "
                               "cancellation.");
    bind_event<ActorKnockbackEvent, ActorEvent<Mob>, ICancellable>(m, "ActorKnockbackEvent",
                                                                   "Called when a living entity receives knockback.")
        .def_property_readonly("source", &ActorKnockbackEvent::getSource,
                               "Get the source actor that has caused knockback to the defender, if exists.")
        .def_property("knockback", &ActorKnockbackEvent::getKnockback, &ActorKnockbackEvent::setKnockback,
                      "Gets or sets the knockback that will be applied to the entity.");
    bind_event<ActorPickupItemEvent, ActorEvent<Mob>, ICancellable>(
        m, "ActorPickupItemEvent", "Called when an Actor picks an item up from the ground.")
        .def_property_readonly("item", &ActorPickupItemEvent::getItem, "Gets the Item picked up by the actor.")
        .def_property_readonly("remaining", &ActorPickupItemEvent::getRemaining,
                               "Gets the amount remaining on the ground, if any.");
    bind_event<ActorRemoveEvent, ActorEvent<Actor>>(m, "ActorRemoveEvent", "Called when an Actor is removed.");
    bind_event<ActorSpawnEvent, ActorEvent<Actor>, ICancellable>(m, "ActorSpawnEvent",
                                                                 "Called when an Actor is spawned into a world.");
    bind_event<ActorTeleportEvent, ActorEvent<Actor>, ICancellable>(
        m, "ActorTeleportEvent", "Called when a non-player entity is teleported from one location to another.")
        .def_property("from_location", &ActorTeleportEvent::getFrom, &ActorTeleportEvent::setFrom,
                      "Gets or sets the location that this actor moved from.")
        .def_property("to_location", &ActorTeleportEvent::getTo, &ActorTeleportEvent::setTo,
                      "Gets or sets the location that this actor moved to.");
    bind_event<ActorToggleGlideEvent, ActorEvent<Mob>, ICancellable>(
        m, "ActorToggleGlideEvent", "Called when an Actor's gliding state is toggled with an elytra.")
        .def_property_readonly("is_gliding", &ActorToggleGlideEvent::isGliding,
                               "Whether the actor is now gliding or has stopped gliding.");
    bind_event<ActorToggleSwimEvent, ActorEvent<Mob>>(m, "ActorToggleSwimEvent",
                                                      "Called when an Actor's swimming state is toggled.")
        .def_property_readonly("is_swimming", &ActorToggleSwimEvent::isSwimming,
                               "Whether the actor is now swimming or has stopped swimming.");

    // Block events
    bind_event<BlockEvent, Event>(m, "BlockEvent", "Represents an Block-related event")
        .def_property_readonly("block", &BlockEvent::getBlock, "Gets the block involved in this event.");
    bind_event<BlockBreakEvent, BlockEvent, ICancellable>(m, "BlockBreakEvent",
                                                          "Called when a block is broken by a player.")
        .def_property_readonly("player", &BlockBreakEvent::getPlayer,
                               "Gets the Player that is breaking the block involved in this event.");
    bind_event<BlockExplodeEvent, BlockEvent, ICancellable>(m, "BlockExplodeEvent", "Called when a block explodes.")
        .def_property_readonly("block_list", py::overload_cast<>(&BlockExplodeEvent::getBlockList),
                               py::return_value_policy::reference_internal,
                               "Returns the list of blocks that would have been removed or were removed from the "
                               "explosion event.");
    bind_event<BlockCookEvent, BlockEvent, ICancellable>(m, "BlockCookEvent",
                                                         "Called when an ItemStack is successfully cooked in a block.")
        .def_property_readonly("source", &BlockCookEvent::getSource, py::return_value_policy::reference_internal,
                               "Gets the smelted ItemStack for this event")
        .def_property("result", &BlockCookEvent::getResult, &BlockCookEvent::setResult,
                      "Gets or sets the resultant ItemStack for this event")
        .def_property_readonly("recipe", &BlockCookEvent::getRecipe,
                               "Gets the cooking recipe associated with this event, or None if no loaded recipe "
                               "matches the source");
    bind_event<BlockGrowEvent, BlockEvent, ICancellable>(m, "BlockGrowEvent",
                                                         "Called when a block grows naturally in the world.\n"
                                                         "If a Block Grow event is cancelled, the block will not grow.")
        .def_property_readonly("new_state", &BlockGrowEvent::getNewState,
                               "Gets the state of the block where it will form or spread to.");
    bind_event<BlockFormEvent, BlockGrowEvent>(m, "BlockFormEvent",
                                               "Called when a block is formed or spreads based on world conditions.\n"
                                               "If a Block Form event is cancelled, the block will not be formed.");
    bind_event<BlockFromToEvent, BlockEvent, ICancellable>(
        m, "BlockFromToEvent",
        "Represents events with a source block and a destination block, currently only applies to liquid "
        "(lava and water) and teleporting dragon eggs.\n"
        "If a Block From To event is cancelled, the block will not move (the liquid will not flow).")
        .def_property_readonly("to_block", &BlockFromToEvent::getToBlock, "Gets the faced Block.");
    bind_event<BlockPistonEvent, BlockEvent, ICancellable>(m, "BlockPistonEvent",
                                                           "Called when a piston block is triggered")
        .def_property_readonly("direction", &BlockPistonEvent::getDirection,
                               "Return the direction in which the piston will operate.");
    bind_event<BlockPistonExtendEvent, BlockPistonEvent>(m, "BlockPistonExtendEvent", "Called when a piston extends.");
    bind_event<BlockPistonRetractEvent, BlockPistonEvent>(m, "BlockPistonRetractEvent",
                                                          "Called when a piston retracts.");
    bind_event<BlockPlaceEvent, BlockEvent, ICancellable>(m, "BlockPlaceEvent",
                                                          "Called when a block is placed by a player.")
        .def_property_readonly("player", &BlockPlaceEvent::getPlayer,
                               "Gets the player who placed the block involved in this event.")
        .def_property_readonly("block_placed", &BlockPlaceEvent::getBlockPlaced, "Gets the block placed.")
        .def_property_readonly("block_replaced_state", &BlockPlaceEvent::getBlockReplacedState,
                               "Gets the BlockState for the block which was replaced.")
        .def_property_readonly("block_against", &BlockPlaceEvent::getBlockAgainst,
                               "Gets the block that this block was placed against");
    bind_event<LeavesDecayEvent, BlockEvent, ICancellable>(
        m, "LeavesDecayEvent",
        "Called when leaves are decaying naturally.\nIf a Leaves Decay event is cancelled, the leaves will not decay.");

    // Level events
    bind_event<LevelEvent, Event>(m, "LevelEvent", "Represents events within a level")
        .def_property_readonly("level", &LevelEvent::getLevel, "Gets the level primarily involved with this event");
    bind_event<DimensionEvent, LevelEvent>(m, "DimensionEvent", "Represents events within a dimension")
        .def_property_readonly("dimension", &DimensionEvent::getDimension,
                               "Gets the dimension primarily involved with this event");

    // Chunk events
    bind_event<ChunkEvent, DimensionEvent>(m, "ChunkEvent", "Represents a Chunk related event")
        .def_property_readonly("chunk", &ChunkEvent::getChunk, "Gets the chunk being loaded/unloaded");
    bind_event<ChunkLoadEvent, ChunkEvent>(m, "ChunkLoadEvent", "Called when a chunk is loaded");
    bind_event<ChunkUnloadEvent, ChunkEvent>(m, "ChunkUnloadEvent", "Called when a chunk is unloaded");

    bind_event<UnknownCommandEvent, Event>(m, "UnknownCommandEvent",
                                           "Called when a command sender executes a command that is not defined.")
        .def_property_readonly("sender", &UnknownCommandEvent::getSender, "The command sender.")
        .def_property_readonly("command_line", &UnknownCommandEvent::getCommandLine, "The command that was sent.")
        .def_property("message", &UnknownCommandEvent::getMessage, &UnknownCommandEvent::setMessage,
                      "Gets or sets the message that will be returned, or `None` if no message will be sent.");

    // Player events
    bind_event<PlayerEvent, Event>(m, "PlayerEvent", "Represents a player related event")
        .def_property_readonly("player", &PlayerEvent::getPlayer, "Returns the player involved in this event.");
    auto player_bed_enter_event = bind_event<PlayerBedEnterEvent, PlayerEvent, ICancellable>(
        m, "PlayerBedEnterEvent", "Called when a player is almost about to enter the bed.");
    player_bed_enter_event.def_property_readonly("bed", &PlayerBedEnterEvent::getBed,
                                                 "Returns the bed block involved in this event.");

    bind_event<PlayerBedLeaveEvent, PlayerEvent>(m, "PlayerBedLeaveEvent", "Called when a player is leaving a bed.")
        .def_property_readonly("bed", &PlayerBedLeaveEvent::getBed, "Returns the bed block involved in this event.");
    bind_event<PlayerChatEvent, PlayerEvent, ICancellable>(m, "PlayerChatEvent",
                                                           "Called when a player sends a chat message.")
        .def_property("message", &PlayerChatEvent::getMessage, &PlayerChatEvent::setMessage,
                      "Gets or sets the message that the player will send.")
        .def_property("player", &PlayerChatEvent::getPlayer, &PlayerChatEvent::setPlayer,
                      "Gets or sets the player that this message will display as")
        .def_property("format", &PlayerChatEvent::getFormat, &PlayerChatEvent::setFormat,
                      "Sets the format to use to display this chat message")
        .def_property_readonly("recipients", py::overload_cast<>(&PlayerChatEvent::getRecipients),
                               py::return_value_policy::reference_internal,
                               "Gets a set of recipients that this chat message will be displayed to");
    bind_event<PlayerCommandEvent, PlayerEvent, ICancellable>(m, "PlayerCommandEvent",
                                                              "Called whenever a player runs a command.")
        .def_property("command", &PlayerCommandEvent::getCommand, &PlayerCommandEvent::setCommand,
                      "Gets or sets the command that the player will send.");
    bind_event<PlayerDimensionChangeEvent, PlayerEvent>(m, "PlayerDimensionChangeEvent",
                                                        "Called when a player switches to another dimension.")
        .def_property_readonly("from_dimension", &PlayerDimensionChangeEvent::getFrom,
                               "Gets the dimension the player is switching from.")
        .def_property_readonly("to_dimension", &PlayerDimensionChangeEvent::getTo,
                               "Gets the dimension the player is switching to.");
    bind_event<PlayerDropItemEvent, PlayerEvent, ICancellable>(
        m, "PlayerDropItemEvent", "Called when a player drops an item from their inventory")
        .def_property_readonly("item", &PlayerDropItemEvent::getItem, py::return_value_policy::reference_internal,
                               "Gets the ItemStack dropped by the player");
    bind_event<PlayerEditBookEvent, PlayerEvent, ICancellable>(
        m, "PlayerEditBookEvent",
        "Called when a player edits or signs a book and quill item. If the event is cancelled, no changes are made to "
        "the BookMeta.")
        .def_property_readonly("previous_book_meta", &PlayerEditBookEvent::getPreviousBookMeta, R"doc(
    The book meta currently on the book.

    Note:
        This is a copy of the book meta. You cannot use this object to change the existing book meta.
)doc")
        .def_property("new_book_meta", &PlayerEditBookEvent::getNewBookMeta, &PlayerEditBookEvent::setNewBookMeta,
                      R"doc(
    Gets or sets the book meta that will actually be added to the book.

    Note:
        Reading this gives a copy of the proposed new book meta: assign to it to change what will actually be added to
        the book.
)doc")
        .def_property_readonly("slot", &PlayerEditBookEvent::getSlot,
                               "The inventory slot number for the book item that triggered this event. This is a slot "
                               "number in the player's inventory, where 0-8 is the hotbar.")
        .def_property("is_signing", &PlayerEditBookEvent::isSigning, &PlayerEditBookEvent::setSigning,
                      "Gets or sets whether the book is being signed.");
    bind_event<PlayerEmoteEvent, PlayerEvent, ICancellable>(m, "PlayerEmoteEvent",
                                                            "Called when a player uses and emote")
        .def_property_readonly("emote_id", &PlayerEmoteEvent::getEmoteId, "Gets the emote piece ID")
        .def_property("is_muted", &PlayerEmoteEvent::isMuted, &PlayerEmoteEvent::setMuted,
                      "Gets or sets the muted state for the emote.");
    bind_event<PlayerExpChangeEvent, PlayerEvent>(m, "PlayerExpChangeEvent",
                                                  "Called when a player's experience changes naturally.")
        .def_property_readonly("source", &PlayerExpChangeEvent::getSource,
                               "The source that provided the experience, or `None` if there is none.")
        .def_property("amount", &PlayerExpChangeEvent::getAmount, &PlayerExpChangeEvent::setAmount,
                      "Gets or sets the amount of experience the player will receive.");
    bind_event<PlayerGameModeChangeEvent, PlayerEvent, ICancellable>(
        m, "PlayerGameModeChangeEvent", "Called when the GameMode of the player is changed.")
        .def_property_readonly("new_game_mode", &PlayerGameModeChangeEvent::getNewGameMode,
                               "Gets the GameMode the player is switched to.");
    auto player_interact_event = bind_event<PlayerInteractEvent, PlayerEvent, ICancellable>(
        m, "PlayerInteractEvent", "Represents an event that is called when a player interacts with an object or air.");
    py::native_enum<PlayerInteractEvent::Action>(player_interact_event, "Action", "enum.Enum")
        .value("LEFT_CLICK_BLOCK", PlayerInteractEvent::Action::LeftClickBlock)
        .value("RIGHT_CLICK_BLOCK", PlayerInteractEvent::Action::RightClickBlock)
        .value("LEFT_CLICK_AIR", PlayerInteractEvent::Action::LeftClickAir)
        .value("RIGHT_CLICK_AIR", PlayerInteractEvent::Action::RightClickAir)
        .export_values()
        .finalize();
    player_interact_event
        .def_property_readonly("action", &PlayerInteractEvent::getAction, "Returns the action type of interaction")
        .def_property_readonly("has_item", &PlayerInteractEvent::hasItem, "Check if this event involved an item")
        .def_property_readonly("item", &PlayerInteractEvent::getItem,
                               "Returns the item in hand represented by this event")
        .def_property_readonly("has_block", &PlayerInteractEvent::hasBlock, "Check if this event involved a block")
        .def_property_readonly("block", &PlayerInteractEvent::getBlock, "Returns the clicked block")
        .def_property_readonly("block_face", &PlayerInteractEvent::getBlockFace,
                               "Returns the face of the block that was clicked")
        .def_property_readonly("clicked_position", &PlayerInteractEvent::getClickedPosition,
                               "Gets the exact position on the block the player interacted with.");
    bind_event<PlayerInteractActorEvent, PlayerEvent, ICancellable>(
        m, "PlayerInteractActorEvent", "Represents an event that is called when a player right-clicks an actor.")
        .def_property_readonly("actor", &PlayerInteractActorEvent::getActor,
                               "Gets the actor that was right-clicked by the player.");
    bind_event<PlayerItemConsumeEvent, PlayerEvent, ICancellable>(
        m, "PlayerItemConsumeEvent", "Called when a player is finishing consuming an item (food, potion, milk bucket).")
        .def_property_readonly("item", &PlayerItemConsumeEvent::getItem, "Gets the item that is being consumed.")
        .def_property_readonly("hand", &PlayerItemConsumeEvent::getHand, "Get the hand used to consume the item.");
    bind_event<PlayerItemHeldEvent, PlayerEvent, ICancellable>(
        m, "PlayerItemHeldEvent", "Called when a player changes their currently held item.")
        .def_property_readonly("new_slot", &PlayerItemHeldEvent::getNewSlot, "Gets the new held slot index")
        .def_property_readonly("previous_slot", &PlayerItemHeldEvent::getPreviousSlot,
                               "Gets the previous held slot index.");
    bind_event<PlayerJoinEvent, PlayerEvent>(m, "PlayerJoinEvent", "Called when a player joins a server")
        .def_property("join_message", &PlayerJoinEvent::getJoinMessage, &PlayerJoinEvent::setJoinMessage,
                      "Gets or sets the join message to send to all online players.");
    bind_event<PlayerKickEvent, PlayerEvent, ICancellable>(m, "PlayerKickEvent",
                                                           "Called when a player gets kicked from the server")
        .def_property("reason", &PlayerKickEvent::getReason, &PlayerKickEvent::setReason,
                      "Gets or sets the reason why the player is getting kicked");
    bind_event<PlayerLevelChangeEvent, PlayerEvent>(m, "PlayerLevelChangeEvent",
                                                    "Called when a player's level changes.")
        .def_property_readonly("old_level", &PlayerLevelChangeEvent::getOldLevel, "The old level of the player.")
        .def_property_readonly("new_level", &PlayerLevelChangeEvent::getNewLevel,
                               "The new (current) level of the player.");
    bind_event<PlayerLoginEvent, PlayerEvent, ICancellable>(m, "PlayerLoginEvent",
                                                            "Called when a player attempts to login in.")
        .def_property("kick_message", &PlayerLoginEvent::getKickMessage, &PlayerLoginEvent::setKickMessage,
                      "Gets or sets kick message to display if event is cancelled");
    bind_event<PlayerMoveEvent, PlayerEvent, ICancellable>(m, "PlayerMoveEvent", "Called when a player moves.")
        .def_property("from_location", &PlayerMoveEvent::getFrom, &PlayerMoveEvent::setFrom,
                      R"doc(
    Gets or sets the location that this player moved from.

    Raises:
        ValueError: If the location assigned has no dimension.
)doc")
        .def_property("to_location", &PlayerMoveEvent::getTo, &PlayerMoveEvent::setTo,
                      R"doc(
    Gets or sets the location that this player moved to.

    Raises:
        ValueError: If the location assigned has no dimension.
)doc");
    bind_event<PlayerJumpEvent, PlayerEvent, ICancellable>(m, "PlayerJumpEvent", R"doc(
    Called when a player jumps.

    If this event is cancelled, the player will be moved back to the location given by `from_location`. This will not
    call an event.
)doc")
        .def_property("from_location", &PlayerJumpEvent::getFrom, &PlayerJumpEvent::setFrom,
                      R"doc(
    Gets or sets the location that this player jumped from.

    Raises:
        ValueError: If the location assigned has no dimension.
)doc")
        .def_property_readonly("to_location", &PlayerJumpEvent::getTo,
                               R"doc(
    Gets the location that this player jumped to.

    This information is based on what the client sends, it typically has little relation to the arc of the jump at any
    given point.
)doc");
    bind_event<PlayerQuitEvent, PlayerEvent>(m, "PlayerQuitEvent", "Called when a player leaves a server.")
        .def_property("quit_message", &PlayerQuitEvent::getQuitMessage, &PlayerQuitEvent::setQuitMessage,
                      "Gets or sets the quit message to send to all online players.");
    auto player_respawn_event =
        bind_event<PlayerRespawnEvent, PlayerEvent>(m, "PlayerRespawnEvent", "Called when a player respawns.");
    py::native_enum<PlayerRespawnEvent::RespawnReason>(player_respawn_event, "RespawnReason", "enum.Enum",
                                                       "An enum to specify the reason a respawn event was called.")
        .value("DEATH", PlayerRespawnEvent::RespawnReason::Death,
               "When the player dies and presses the respawn button.")
        .value("END_PORTAL", PlayerRespawnEvent::RespawnReason::EndPortal,
               "When the player exits the end through the end portal.")
        .export_values()
        .finalize();
    player_respawn_event.def_property_readonly("respawn_reason", &PlayerRespawnEvent::getRespawnReason,
                                               "Gets the reason this respawn event was called.");
    auto player_set_spawn_event =
        bind_event<PlayerSetSpawnEvent, PlayerEvent, ICancellable>(m, "PlayerSetSpawnEvent", R"doc(
    Called when a player's spawn is set, either by themselves or otherwise.

    Cancelling this event will prevent the spawn from being set.

    Note:
        Only the block coordinates and the dimension of the location are written back, since Bedrock does not keep a
        yaw or pitch for a respawn point. Bedrock still reports success for a cancelled `/spawnpoint`, and still plays
        the sound and shows the message of a cancelled respawn anchor, while the spawn stays unchanged. Bedrock sends
        its own message when a spawn is set, so the event carries no notification. It is not called when Bedrock
        clears a respawn point as a player respawns, through `/clearspawnpoint`, through `/spawnpoint` below y 0 in
        command version 12 or earlier, when a player breaks their own bed, or while a player first spawns after
        joining.
)doc");
    py::native_enum<PlayerSetSpawnEvent::Cause>(player_set_spawn_event, "Cause", "enum.Enum",
                                                "Represents the cause of the spawn change.")
        .value("BED", PlayerSetSpawnEvent::Cause::Bed, "When a player interacts successfully with a bed.")
        .value("RESPAWN_ANCHOR", PlayerSetSpawnEvent::Cause::RespawnAnchor,
               "When a player interacts successfully with a respawn anchor.")
        .value("COMMAND", PlayerSetSpawnEvent::Cause::Command, "When the `/spawnpoint` command is used on a player.")
        .value("PLUGIN", PlayerSetSpawnEvent::Cause::Plugin, "When a plugin uses `Player.set_respawn_location`.")
        .value("UNKNOWN", PlayerSetSpawnEvent::Cause::Unknown, "Fallback cause.")
        .export_values()
        .finalize();
    player_set_spawn_event
        .def_property_readonly("cause", &PlayerSetSpawnEvent::getCause, "Gets the cause of this event.")
        .def_property("location", &PlayerSetSpawnEvent::getLocation, &PlayerSetSpawnEvent::setLocation, R"doc(
    Gets or sets the location that the spawn is set to, or `None` to remove the spawn location. A location whose
    dimension is unloaded is ignored, and the spawn is set to the location the event was called with.
)doc")
        .def_property("is_forced", &PlayerSetSpawnEvent::isForced, &PlayerSetSpawnEvent::setForced,
                      "Gets or sets if this is a forced spawn location.");
    bind_event<PlayerShearActorEvent, PlayerEvent, ICancellable>(m, "PlayerShearActorEvent",
                                                                 "Called when a player shears an actor.")
        .def_property_readonly("actor", &PlayerShearActorEvent::getActor, "Gets the actor the player is shearing.")
        .def_property_readonly("item", &PlayerShearActorEvent::getItem, "Gets the item used to shear the actor.")
        .def_property_readonly("hand", &PlayerShearActorEvent::getHand, "Gets the hand used to shear the actor.");
    bind_event<PlayerSkinChangeEvent, PlayerEvent, ICancellable>(m, "PlayerSkinChangeEvent",
                                                                 "Called when a player changes their skin.")
        .def_property_readonly("new_skin", &PlayerSkinChangeEvent::getNewSkin, "Gets the player's new skin.")
        .def_property("skin_change_message", &PlayerSkinChangeEvent::getSkinChangeMessage,
                      &PlayerSkinChangeEvent::setSkinChangeMessage,
                      "Gets or sets the message to send to all online players for this skin change.");
    bind_event<PlayerTeleportEvent, PlayerMoveEvent>(
        m, "PlayerTeleportEvent", "Called when a player is teleported from one location to another.");
    bind_event<PlayerToggleSneakEvent, PlayerEvent, ICancellable>(m, "PlayerToggleSneakEvent",
                                                                  "Called when a player toggles their sneaking state.")
        .def_property_readonly("is_sneaking", &PlayerToggleSneakEvent::isSneaking,
                               "Returns whether the player is now sneaking or not.");
    bind_event<PlayerToggleSprintEvent, PlayerEvent, ICancellable>(
        m, "PlayerToggleSprintEvent", "Called when a player toggles their sprinting state.")
        .def_property_readonly("is_sprinting", &PlayerToggleSprintEvent::isSprinting,
                               "Gets whether the player is now sprinting or not.");
    bind_event<PlayerPortalEvent, PlayerTeleportEvent>(m, "PlayerPortalEvent", R"doc(
    Called when a player is about to teleport because it is in contact with a portal.

    For a nether portal, `to_location` is initially just the starting point for the search for a portal to teleport
    to. It will initially just be `from_location` scaled for dimension scaling.

    For an end portal, `to_location` will initially be the exact destination.
)doc");
    bind_event<PlayerPickupArrowEvent, PlayerEvent, ICancellable>(
        m, "PlayerPickupArrowEvent", "Called when a player picks up an arrow from the ground.")
        .def_property_readonly("arrow", &PlayerPickupArrowEvent::getArrow,
                               "Gets the arrow being picked up by the player.");
    bind_event<PlayerPickupExperienceEvent, PlayerEvent, ICancellable>(m, "PlayerPickupExperienceEvent", R"doc(
    Called when a player is attempting to pick up an experience orb.

    Cancelling the event cancels picking up the experience orb, leaving it in the world.
)doc")
        .def_property_readonly("experience_orb", &PlayerPickupExperienceEvent::getExperienceOrb,
                               "The experience orb that the player is picking up.");
    bind_event<PlayerPickupItemEvent, PlayerEvent, ICancellable>(
        m, "PlayerPickupItemEvent", "Called when a player picks an item up from the ground.")
        .def_property_readonly("item", &PlayerPickupItemEvent::getItem, "Gets the Item picked up by the entity.");
    bind_event<PlayerToggleCrawlEvent, PlayerEvent>(m, "PlayerToggleCrawlEvent",
                                                    "Called when a player toggles their crawling state.")
        .def_property_readonly("is_crawling", &PlayerToggleCrawlEvent::isCrawling,
                               "Whether the player is trying to start or stop crawling.");
    bind_event<PlayerToggleFlightEvent, PlayerEvent, ICancellable>(m, "PlayerToggleFlightEvent",
                                                                   "Called when a player toggles their flying state.")
        .def_property_readonly("is_flying", &PlayerToggleFlightEvent::isFlying,
                               "Whether the player is trying to start or stop flying.");

    // Inventory events
    bind_event<InventoryEvent, Event>(m, "InventoryEvent", "Represents a player related inventory event.")
        .def_property_readonly("inventory", &InventoryEvent::getInventory,
                               "The primary `Inventory` involved in this transaction.");
    bind_event<InventoryInteractEvent, InventoryEvent, ICancellable>(m, "InventoryInteractEvent", R"doc(
    An abstract base class for events that describe an interaction between a `Player` and the contents of an
    `Inventory`.
)doc")
        .def_property_readonly("who_clicked", &InventoryInteractEvent::getWhoClicked,
                               "The player who performed the click.")
        .def_property("result", &InventoryInteractEvent::getResult, &InventoryInteractEvent::setResult,
                      R"doc(
    Gets or sets the result of this event. The result describes the behavior that will be applied to the inventory
    in relation to this event, and changes whether this event is considered cancelled.
)doc");

    // Server events
    bind_event<ServerEvent, Event>(m, "ServerEvent", "Represents a server-related event");
    bind_event<BroadcastMessageEvent, ServerEvent, ICancellable>(
        m, "BroadcastMessageEvent", "Event triggered for server broadcast messages such as from Server.broadcast")
        .def_property("message", &BroadcastMessageEvent::getMessage, &BroadcastMessageEvent::setMessage,
                      "Gets or sets the message to broadcast.")
        .def_property_readonly("recipients", py::overload_cast<>(&BroadcastMessageEvent::getRecipients),
                               py::return_value_policy::reference_internal,
                               "Gets a set of recipients that this broadcast message will be displayed to.");
    bind_event<MapInitializeEvent, ServerEvent>(m, "MapInitializeEvent", "Called when a map is initialized.")
        .def_property_readonly("map", &MapInitializeEvent::getMap, "Gets the map initialized in this event.");
    bind_event<PacketReceiveEvent, ServerEvent, ICancellable>(
        m, "PacketReceiveEvent", "Called when the server receives a packet from a connected client.")
        .def_property_readonly("packet_id", &PacketReceiveEvent::getPacketId, "Gets the ID of the packet.")
        .def_property(
            "payload", [](const PacketReceiveEvent &self) { return py::bytes(self.getPayload()); },
            [](PacketReceiveEvent &self, const py::bytes &payload) { self.setPayload(payload); },
            "Gets or sets the raw packet data **excluding** the header.")
        .def_property_readonly(
            "player", &PacketReceiveEvent::getPlayer,
            "Gets the player involved in this event\n"
            "NOTE: This may return None if the packet is sent before the player completes the login process.")
        .def_property_readonly("address", &PacketReceiveEvent::getAddress,
                               "Gets the network address to which this packet is being sent.")
        .def_property_readonly("sub_client_id", &PacketReceiveEvent::getSubClientId,
                               "Gets the SubClient ID (0 = primary client; 1-3 = split-screen clients).");

    bind_event<PacketSendEvent, ServerEvent, ICancellable>(
        m, "PacketSendEvent", "Called when the server sends a packet to a connected client.")
        .def_property_readonly("packet_id", &PacketSendEvent::getPacketId, "Gets the ID of the packet.")
        .def_property(
            "payload", [](const PacketSendEvent &self) { return py::bytes(self.getPayload()); },
            [](PacketSendEvent &self, const py::bytes &payload) { self.setPayload(payload); },
            "Gets or sets the raw packet data **excluding** the header.")
        .def_property_readonly(
            "player", &PacketSendEvent::getPlayer,
            "Gets the player involved in this event\n"
            "NOTE: This may return None if the packet is sent before the player completes the login process.")
        .def_property_readonly("address", &PacketSendEvent::getAddress,
                               "Gets the network address to which this packet is being sent.")
        .def_property_readonly("sub_client_id", &PacketSendEvent::getSubClientId,
                               "Gets the SubClient ID (0 = primary client; 1-3 = split-screen clients).");

    bind_event<PluginEnableEvent, ServerEvent>(m, "PluginEnableEvent", "Called when a plugin is enabled.")
        .def_property_readonly("plugin", &PluginEnableEvent::getPlugin);

    bind_event<PluginDisableEvent, ServerEvent>(m, "PluginDisableEvent", "Called when a plugin is disabled.")
        .def_property_readonly("plugin", &PluginDisableEvent::getPlugin);

    bind_event<ScriptMessageEvent, ServerEvent, ICancellable>(m, "ScriptMessageEvent",
                                                              "Called when a message is sent by `/scriptevent` command")
        .def_property_readonly("message_id", &ScriptMessageEvent::getMessageId, "Get the message id to send.")
        .def_property_readonly("message", &ScriptMessageEvent::getMessage, "Get the message to send.")
        .def_property_readonly("sender", &ScriptMessageEvent::getSender,
                               "Gets the command sender who initiated the command.");

    bind_event<ServerCommandEvent, ServerEvent, ICancellable>(
        m, "ServerCommandEvent", "Called when the console runs a command, early in the process.")
        .def_property_readonly("sender", &ServerCommandEvent::getSender, "Get the command sender.")
        .def_property("command", &ServerCommandEvent::getCommand, &ServerCommandEvent::setCommand,
                      "Gets or sets the command that the server will execute");

    bind_event<ServerListPingEvent, ServerEvent, ICancellable>(m, "ServerListPingEvent",
                                                               "Called when a server ping is coming in.")
        .def_property_readonly("address", &ServerListPingEvent::getAddress, "Get the address the ping is coming from.")
        .def_property("server_guid", &ServerListPingEvent::getServerGuid, &ServerListPingEvent::setServerGuid,
                      "Get or set the unique identifier of the server.")
        .def_property("local_port", &ServerListPingEvent::getLocalPort, &ServerListPingEvent::setLocalPort,
                      "Get or set the local port of the server.")
        .def_property("motd", &ServerListPingEvent::getMotd, &ServerListPingEvent::setMotd,
                      "Gets or sets the message of the day message.")
        .def_property_readonly("network_protocol_version", &ServerListPingEvent::getNetworkProtocolVersion,
                               "Get the network protocol version of this server")
        .def_property("minecraft_version_network", &ServerListPingEvent::getMinecraftVersionNetwork,
                      &ServerListPingEvent::setMinecraftVersionNetwork,
                      "Gets or sets the network version of Minecraft that is supported by this server")
        .def_property("num_players", &ServerListPingEvent::getNumPlayers, &ServerListPingEvent::setNumPlayers,
                      "Gets or sets the number of players online.")
        .def_property("max_players", &ServerListPingEvent::getMaxPlayers, &ServerListPingEvent::setMaxPlayers,
                      "Gets or sets the maximum number of players allowed.")
        .def_property("level_name", &ServerListPingEvent::getLevelName, &ServerListPingEvent::setLevelName,
                      "Gets or sets the level name.")
        .def_property("game_mode", &ServerListPingEvent::getGameMode, &ServerListPingEvent::setGameMode,
                      "Gets or sets the current game mode.");

    auto server_load_event = bind_event<ServerLoadEvent, ServerEvent>(
        m, "ServerLoadEvent", "Called when either the server startup or reload has completed.");
    py::native_enum<ServerLoadEvent::LoadType>(server_load_event, "LoadType", "enum.Enum")
        .value("STARTUP", ServerLoadEvent::LoadType::Startup)
        .value("RELOAD", ServerLoadEvent::LoadType::Reload)
        .export_values()
        .finalize();
    server_load_event.def_property_readonly("type", &ServerLoadEvent::getType);

    bind_event<WeatherEvent, Event>(m, "WeatherEvent", "Represents a weather-related event")
        .def_property_readonly("level", &WeatherChangeEvent::getLevel,
                               "Returns the Level where this event is occurring");
    bind_event<ThunderChangeEvent, WeatherEvent, ICancellable>(m, "ThunderChangeEvent",
                                                               "Called when the thunder state in a world is changing.")
        .def_property_readonly("to_thunder_state", &ThunderChangeEvent::toThunderState,
                               "Gets the state of thunder that the world is being set to");
    bind_event<WeatherChangeEvent, WeatherEvent, ICancellable>(
        m, "WeatherChangeEvent", "Called when the weather (rain) state in a world is changing.")
        .def_property_readonly("to_weather_state", &WeatherChangeEvent::toWeatherState,
                               "Gets the state of weather that the world is being set to");
}

}  // namespace endstone::python
