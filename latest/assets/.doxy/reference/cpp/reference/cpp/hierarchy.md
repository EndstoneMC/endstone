
# Class Hierarchy

This inheritance list is sorted roughly, but not completely, alphabetically:


* **class** [**endstone::Form**](classendstone_1_1Form.md) _Represents a generic form._ 
* **class** [**endstone::ICancellable**](classendstone_1_1ICancellable.md)     
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
* **class** [**endstone::Event**](classendstone_1_1Event.md) _Represents an event._     
    * **class** [**endstone::ActorEvent**](classendstone_1_1ActorEvent.md) _Represents an Actor-related event._ 
    * **class** [**endstone::ActorEvent**](classendstone_1_1ActorEvent.md) _Represents an Actor-related event._ 
    * **class** [**endstone::ActorEvent**](classendstone_1_1ActorEvent.md) _Represents an Actor-related event._ 
    * **class** [**endstone::BlockEvent**](classendstone_1_1BlockEvent.md) _Represents an Block-related event._     
        * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::InventoryEvent**](classendstone_1_1InventoryEvent.md)     
        * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::LevelEvent**](classendstone_1_1LevelEvent.md) _Represents events within a level._     
        * **class** [**endstone::DimensionEvent**](classendstone_1_1DimensionEvent.md) _Represents events within a level._     
            * **class** [**endstone::ChunkEvent**](classendstone_1_1ChunkEvent.md) _Represents a_ [_**Chunk**_](classendstone_1_1Chunk.md) _related event._    
                * **class** [**endstone::ChunkLoadEvent**](classendstone_1_1ChunkLoadEvent.md) _Called when a chunk is loaded._ 
                * **class** [**endstone::ChunkUnloadEvent**](classendstone_1_1ChunkUnloadEvent.md) _Called when a chunk is unloaded._ 
    * **class** [**endstone::PlayerEvent**](classendstone_1_1PlayerEvent.md) _Represents a player related event._     
        * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
        * **class** [**endstone::PlayerBedLeaveEvent**](classendstone_1_1PlayerBedLeaveEvent.md) _Called when a player is leaving a bed._ 
        * **class** [**endstone::PlayerDimensionChangeEvent**](classendstone_1_1PlayerDimensionChangeEvent.md) _Called when a player switches to another dimension._ 
        * **class** [**endstone::PlayerExpChangeEvent**](classendstone_1_1PlayerExpChangeEvent.md) _Called when a player's experience changes naturally._ 
        * **class** [**endstone::PlayerJoinEvent**](classendstone_1_1PlayerJoinEvent.md) _Called when a player joins a server._ 
        * **class** [**endstone::PlayerLevelChangeEvent**](classendstone_1_1PlayerLevelChangeEvent.md) _Called when a player's level changes._ 
        * **class** [**endstone::PlayerQuitEvent**](classendstone_1_1PlayerQuitEvent.md) _Called when a player leaves a server._ 
        * **class** [**endstone::PlayerRespawnEvent**](classendstone_1_1PlayerRespawnEvent.md) _Called when a player respawns._ 
        * **class** [**endstone::PlayerToggleCrawlEvent**](classendstone_1_1PlayerToggleCrawlEvent.md) _Called when a player toggles their crawling state._ 
    * **class** [**endstone::ServerEvent**](classendstone_1_1ServerEvent.md) _Represents a Server-related event._     
        * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
        * **class** [**endstone::MapInitializeEvent**](classendstone_1_1MapInitializeEvent.md) _Called when a map is initialized._ 
        * **class** [**endstone::PluginDisableEvent**](classendstone_1_1PluginDisableEvent.md) _Called when a plugin is disabled._ 
        * **class** [**endstone::PluginEnableEvent**](classendstone_1_1PluginEnableEvent.md) _Called when a plugin is enabled._ 
        * **class** [**endstone::ServerLoadEvent**](classendstone_1_1ServerLoadEvent.md) _Called when either the server startup or reload has completed._ 
    * **class** [**endstone::UnknownCommandEvent**](classendstone_1_1UnknownCommandEvent.md) _Called when a command sender executes a command that is not defined._ 
    * **class** [**endstone::WeatherEvent**](classendstone_1_1WeatherEvent.md) _Represents a Weather-related event._     
        * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
* **class** [**endstone::Registry::Type**](classendstone_1_1Registry_1_1Type.md) _CRTP base for registry-backed types identified by an_ [_**Identifier**_](classendstone_1_1Identifier.md) _._    
    * **class** [**endstone::ActorType**](classendstone_1_1ActorType.md) 
    * **class** [**endstone::BlockType**](classendstone_1_1BlockType.md) 
    * **class** [**endstone::Enchantment**](classendstone_1_1Enchantment.md) 
    * **class** [**endstone::ItemType**](classendstone_1_1ItemType.md) 
* **class** [**endstone::Attribute**](classendstone_1_1Attribute.md) _All attribute types._ 
* **class** [**endstone::AttributeInstance**](classendstone_1_1AttributeInstance.md) _Represents a mutable instance of an attribute and its associated modifiers and values._ 
* **class** [**endstone::AttributeModifier**](classendstone_1_1AttributeModifier.md) _Represents an attribute modifier._ 
* **class** [**endstone::BanEntry**](classendstone_1_1BanEntry.md) _A single entry from a ban list._     
    * **class** [**endstone::IpBanEntry**](classendstone_1_1IpBanEntry.md) _Represents an entry for a banned IP address._ 
    * **class** [**endstone::PlayerBanEntry**](classendstone_1_1PlayerBanEntry.md) _Represents an entry for a banned player._ 
* **class** [**endstone::BanList**](classendstone_1_1BanList.md) _Represents a ban list, containing bans._ 
* **class** [**endstone::Block**](classendstone_1_1Block.md) _Represents a block._ 
* **class** [**endstone::BlockData**](classendstone_1_1BlockData.md) _Represents the data related to a live block._ 
* **class** [**endstone::BlockState**](classendstone_1_1BlockState.md) _Represents a captured state of a block, which will not update automatically._ 
* **class** [**endstone::BossBar**](classendstone_1_1BossBar.md) _Represents a boss bar that is displayed to players._ 
* **class** [**endstone::Button**](classendstone_1_1Button.md) _Represents a button with text and an optional icon._ 
* **class** [**endstone::Chunk**](classendstone_1_1Chunk.md) _Represents a chunk of blocks._ 
* **class** [**endstone::ClassInfo**](classendstone_1_1ClassInfo.md) 
* **class** [**endstone::Color**](classendstone_1_1Color.md) _Represents a color with red, green, blue, and alpha components._ 
* **class** [**endstone::Colors**](classendstone_1_1Colors.md) 
* **class** [**endstone::CommandExecutor**](classendstone_1_1CommandExecutor.md) _Represents a class which contains a single method for executing commands._     
    * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
* **class** [**endstone::CommandMap**](classendstone_1_1CommandMap.md) _Represents a command map that manages all commands of the_ [_**Server**_](classendstone_1_1Server.md) _._
* **struct** [**endstone::nbt::TagBase**](structendstone_1_1nbt_1_1TagBase.md)     
    * **class** [**endstone::nbt::ArrayTag**](classendstone_1_1nbt_1_1ArrayTag.md) 
    * **class** [**endstone::nbt::ArrayTag**](classendstone_1_1nbt_1_1ArrayTag.md) 
    * **class** [**endstone::nbt::ValueTag**](classendstone_1_1nbt_1_1ValueTag.md) 
    * **class** [**endstone::nbt::ValueTag**](classendstone_1_1nbt_1_1ValueTag.md) 
    * **class** [**endstone::nbt::ValueTag**](classendstone_1_1nbt_1_1ValueTag.md) 
    * **class** [**endstone::nbt::ValueTag**](classendstone_1_1nbt_1_1ValueTag.md) 
    * **class** [**endstone::nbt::ValueTag**](classendstone_1_1nbt_1_1ValueTag.md) 
    * **class** [**endstone::nbt::ValueTag**](classendstone_1_1nbt_1_1ValueTag.md) 
    * **class** [**endstone::nbt::ValueTag**](classendstone_1_1nbt_1_1ValueTag.md) 
    * **class** [**endstone::CompoundTag**](classendstone_1_1CompoundTag.md) 
    * **class** [**endstone::ListTag**](classendstone_1_1ListTag.md) 
    * **class** [**endstone::nbt::ArrayTag**](classendstone_1_1nbt_1_1ArrayTag.md) 
    * **class** [**endstone::nbt::ValueTag**](classendstone_1_1nbt_1_1ValueTag.md) 
* **class** [**endstone::Criteria**](classendstone_1_1Criteria.md) _Represents a scoreboard criteria._ 
* **class** [**endstone::DamageSource**](classendstone_1_1DamageSource.md) _Represents a source of damage._ 
* **class** [**endstone::Dimension**](classendstone_1_1Dimension.md) _Represents a dimension within a_ [_**Level**_](classendstone_1_1Level.md) _._
* **class** [**endstone::Divider**](classendstone_1_1Divider.md) _Represents a divider._ 
* **class** [**endstone::Dropdown**](classendstone_1_1Dropdown.md) _Represents a dropdown with a set of predefined options._     
    * **class** [**endstone::StepSlider**](classendstone_1_1StepSlider.md) _Represents a step slider with a set of predefined options._ 
* **class** [**endstone::Effect**](classendstone_1_1Effect.md) 
* **class** [**endstone::EffectType**](classendstone_1_1EffectType.md) _All effect types._ 
* **class** [**endstone::EventHandler**](classendstone_1_1EventHandler.md) _Represents a registered_ [_**EventHandler**_](classendstone_1_1EventHandler.md) _which associates with a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
* **class** [**endstone::HandlerList**](classendstone_1_1HandlerList.md) _A list of event handlers. Should be instantiated on a per-event basis._ 
* **class** [**endstone::Header**](classendstone_1_1Header.md) _Represents a header with a label._ 
* **class** [**endstone::IRegistry**](classendstone_1_1IRegistry.md)     
    * **class** [**endstone::Registry**](classendstone_1_1Registry.md) _Abstract registry interface for objects with identifiers._ 
* **class** [**endstone::Identifier**](classendstone_1_1Identifier.md) _Represents a identifier consisting of two components: a namespace and a key._ 
* **class** [**endstone::Image**](classendstone_1_1Image.md) _Represents an RGBA image._ 
* **class** [**endstone::Inventory**](classendstone_1_1Inventory.md) _Interface to the various inventories._     
    * **class** [**endstone::PlayerInventory**](classendstone_1_1PlayerInventory.md) _Interface to the inventory of a_ [_**Player**_](classendstone_1_1Player.md) _, including the four armor slots and any extra slots._
* **class** [**endstone::ItemFactory**](classendstone_1_1ItemFactory.md) 
* **class** [**endstone::ItemStack**](classendstone_1_1ItemStack.md) _Represents a stack of items._ 
* **class** [**endstone::Label**](classendstone_1_1Label.md) _Represents a text label._ 
* **class** [**endstone::Language**](classendstone_1_1Language.md) _Represents the interface for translating text into different languages._ 
* **class** [**endstone::Location**](classendstone_1_1Location.md) _Represents a 3-dimensional location in a dimension within a level._ 
* **class** [**endstone::Logger**](classendstone_1_1Logger.md) [_**Logger**_](classendstone_1_1Logger.md) _class which can format and output varies levels of logs._
* **class** [**endstone::MapCanvas**](classendstone_1_1MapCanvas.md) _Represents a canvas for drawing to a map._ 
* **class** [**endstone::MapCursor**](classendstone_1_1MapCursor.md) _Represents a cursor on a map._ 
* **class** [**endstone::MapRenderer**](classendstone_1_1MapRenderer.md) _Represents a renderer for a map._ 
* **class** [**endstone::NotNull**](classendstone_1_1NotNull.md) 
* **class** [**endstone::Nullable**](classendstone_1_1Nullable.md) 
* **class** [**endstone::Objective**](classendstone_1_1Objective.md) _Represents an objective on a scoreboard that can show scores specific to entries._ 
* **class** [**endstone::OfflinePlayer**](classendstone_1_1OfflinePlayer.md) _Represents a reference to a player identity and the data belonging to a player that is stored on the disk and can, thus, be retrieved without the player needing to be online._     
    * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
* **class** [**endstone::PermissionAttachmentInfo**](classendstone_1_1PermissionAttachmentInfo.md) _Holds information on a permission and which_ [_**PermissionAttachment**_](classendstone_1_1PermissionAttachment.md) _provides it._
* **class** [**endstone::PluginDescription**](classendstone_1_1PluginDescription.md) _Represents the basic information about a plugin that the plugin loader needs to know._ 
* **class** [**endstone::PluginLoader**](classendstone_1_1PluginLoader.md) _Represents a plugin loader, which handles direct access to specific types of plugins._ 
* **class** [**endstone::PluginManager**](classendstone_1_1PluginManager.md) _Represents a plugin manager that handles all plugins from the_ [_**Server**_](classendstone_1_1Server.md) _._
* **class** [**endstone::PotionType**](classendstone_1_1PotionType.md) _All potion types._ 
* **class** [**endstone::Preconditions**](classendstone_1_1Preconditions.md) 
* **class** [**endstone::Scheduler**](classendstone_1_1Scheduler.md) _Represents a scheduler that executes various tasks._ 
* **class** [**endstone::Score**](classendstone_1_1Score.md) _Represents a score for an objective on a scoreboard._ 
* **class** [**endstone::Server**](classendstone_1_1Server.md) _Represents a server implementation._ 
* **class** [**endstone::Service**](classendstone_1_1Service.md) _Services represent a list of methods._ 
* **class** [**endstone::ServiceManager**](classendstone_1_1ServiceManager.md) _Represent a service manager that manages services and service providers._ 
* **class** [**endstone::Skin**](classendstone_1_1Skin.md) _Represents a player skin._ 
* **class** [**endstone::Slider**](classendstone_1_1Slider.md) _Represents a slider with a label._ 
* **class** [**endstone::SocketAddress**](classendstone_1_1SocketAddress.md) _Represents an IP Socket Address (hostname + port number)._ 
* **class** [**endstone::Task**](classendstone_1_1Task.md) _Represents a task being executed by the scheduler._ 
* **class** [**endstone::TextInput**](classendstone_1_1TextInput.md) _Represents a text input field._ 
* **class** [**endstone::Toggle**](classendstone_1_1Toggle.md) _Represents a toggle button with a label._ 
* **class** [**endstone::Translatable**](classendstone_1_1Translatable.md) _Represents an object with a text representation that can be translated by the Minecraft client._ 
* **class** [**endstone::UUID**](classendstone_1_1UUID.md) _Implementation of Universally Unique_ [_**Identifier**_](classendstone_1_1Identifier.md) _(_[_**UUID**_](classendstone_1_1UUID.md) _)._
* **class** [**endstone::Vector**](classendstone_1_1Vector.md) _Represents a 3-dimensional vector._ 
* **class** [**endstone::WeakReference**](classendstone_1_1WeakReference.md) _Weak reference to an object, which does not prevent the object from being destroyed._ 
* **class** [**endstone::detail::CommandBuilder**](classendstone_1_1detail_1_1CommandBuilder.md) 
* **class** [**endstone::detail::PermissionBuilder**](classendstone_1_1detail_1_1PermissionBuilder.md) 
* **class** [**endstone::nbt::Tag**](classendstone_1_1nbt_1_1Tag.md) 
* **class** [**endstone::ItemStack::Impl**](classendstone_1_1ItemStack_1_1Impl.md) 
* **struct** [**endstone::ColorFormat**](structendstone_1_1ColorFormat.md) _All supported color and format codes._ 
* **struct** [**endstone::detail::JoinView**](structendstone_1_1detail_1_1JoinView.md) 
* **struct** [**endstone::detail::PluginDescriptionBuilder**](structendstone_1_1detail_1_1PluginDescriptionBuilder.md) 
* **struct** [**endstone::nbt::escape\_view**](structendstone_1_1nbt_1_1escape__view.md) 
* **struct** [**std::hash&lt; endstone::ClassInfo &gt;**](structstd_1_1hash_3_01endstone_1_1ClassInfo_01_4.md) 
* **struct** [**std::hash&lt; endstone::Identifier&lt; T &gt; &gt;**](structstd_1_1hash_3_01endstone_1_1Identifier_3_01T_01_4_01_4.md) 
* **struct** [**std::hash&lt; endstone::NotNull&lt; T &gt; &gt;**](structstd_1_1hash_3_01endstone_1_1NotNull_3_01T_01_4_01_4.md) 
* **struct** [**std::hash&lt; endstone::Nullable&lt; T &gt; &gt;**](structstd_1_1hash_3_01endstone_1_1Nullable_3_01T_01_4_01_4.md) 
* **struct** [**std::hash&lt; endstone::SocketAddress &gt;**](structstd_1_1hash_3_01endstone_1_1SocketAddress_01_4.md) 
* **struct** [**std::hash&lt; endstone::UUID &gt;**](structstd_1_1hash_3_01endstone_1_1UUID_01_4.md) 
* **struct** [**std::owner\_less&lt; endstone::WeakReference&lt; T &gt; &gt;**](structstd_1_1owner__less_3_01endstone_1_1WeakReference_3_01T_01_4_01_4.md) 
* **class** **std::enable_shared_from_this< Object >**    
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
    * **class** [**endstone::Object**](classendstone_1_1Object.md)     
        * **class** [**endstone::Command**](classendstone_1_1Command.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _, which executes various tasks upon user input._    
            * **class** [**endstone::PluginCommand**](classendstone_1_1PluginCommand.md) _Represents a_ [_**Command**_](classendstone_1_1Command.md) _belonging to a_[_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::ItemMeta**](classendstone_1_1ItemMeta.md) _Represents the metadata of a generic item._     
            * **class** [**endstone::CrossbowMeta**](classendstone_1_1CrossbowMeta.md) _Represents the meta for a crossbow that can have a charged projectile._ 
            * **class** [**endstone::MapMeta**](classendstone_1_1MapMeta.md) _Represents the metadata for a map item._ 
            * **class** [**endstone::WritableBookMeta**](classendstone_1_1WritableBookMeta.md) _Represents the meta for a writable book that can have pages._     
                * **class** [**endstone::BookMeta**](classendstone_1_1BookMeta.md) _Represents the meta for a written book that can have a title, an author, and pages._ 
        * **class** [**endstone::Level**](classendstone_1_1Level.md) _Represents a level, which may contain actors, chunks and blocks._ 
        * **class** [**endstone::MapView**](classendstone_1_1MapView.md) _Represents a map item._ 
        * **class** [**endstone::Permissible**](classendstone_1_1Permissible.md) _Represents an object that may become a server operator and can be assigned permissions._     
            * **class** [**endstone::CommandSender**](classendstone_1_1CommandSender.md) _Represents a command sender._     
                * **class** [**endstone::Actor**](classendstone_1_1Actor.md) _Represents a base actor in the level._     
                    * **class** [**endstone::Item**](classendstone_1_1Item.md) _Represents a base actor in the level._ 
                    * **class** [**endstone::Mob**](classendstone_1_1Mob.md) _Represents a mobile entity (i.e. living entity), such as a monster or player._     
                        * **class** [**endstone::Player**](classendstone_1_1Player.md) _Represents a player._ 
                * **class** [**endstone::BlockCommandSender**](classendstone_1_1BlockCommandSender.md) _Represents a block command sender._ 
                * **class** [**endstone::CommandSenderWrapper**](classendstone_1_1CommandSenderWrapper.md) _Represents a wrapper that forwards commands to the wrapped_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _and captures its output._
                * **class** [**endstone::ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) _Represents a console command sender._ 
        * **class** [**endstone::Permission**](classendstone_1_1Permission.md) _Represents a unique permission that may be attached to a_ [_**Permissible**_](classendstone_1_1Permissible.md) _._
        * **class** [**endstone::PermissionAttachment**](classendstone_1_1PermissionAttachment.md) _Holds information about a permission attachment on a_ [_**Permissible**_](classendstone_1_1Permissible.md) _object._
        * **class** [**endstone::Plugin**](classendstone_1_1Plugin.md) _Represents a_ [_**Plugin**_](classendstone_1_1Plugin.md) _._
        * **class** [**endstone::Recipe**](classendstone_1_1Recipe.md) _Represents some type of crafting recipe._     
            * **class** [**endstone::CookingRecipe**](classendstone_1_1CookingRecipe.md)     
                * **class** [**endstone::BlastingRecipe**](classendstone_1_1BlastingRecipe.md) 
                * **class** [**endstone::CampfireRecipe**](classendstone_1_1CampfireRecipe.md) 
                * **class** [**endstone::FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md) 
                * **class** [**endstone::SmokingRecipe**](classendstone_1_1SmokingRecipe.md) 
            * **class** [**endstone::CraftingRecipe**](classendstone_1_1CraftingRecipe.md)     
                * **class** [**endstone::ShapedRecipe**](classendstone_1_1ShapedRecipe.md) 
                * **class** [**endstone::ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md) 
        * **class** [**endstone::RecipeChoice**](classendstone_1_1RecipeChoice.md)     
            * **class** [**endstone::RecipeChoice::ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) 
            * **class** [**endstone::RecipeChoice::ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) 
            * **class** [**endstone::RecipeChoice::PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) 
        * **class** [**endstone::Scoreboard**](classendstone_1_1Scoreboard.md) _Represents a scoreboard._ 
* **class** **EventType**    
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
    * **class** [**endstone::Cancellable**](classendstone_1_1Cancellable.md) _A type characterizing events that may be cancelled by a plugin or the server._ 
* **class** **Func...**    
    * **struct** [**endstone::overloaded**](structendstone_1_1overloaded.md) _Helper type for visitors._ 
* **class** **std::formatter< std::string_view >**    
    * **struct** [**std::formatter&lt; T &gt;**](structstd_1_1formatter_3_01T_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::Actor &gt;**](structstd_1_1formatter_3_01endstone_1_1Actor_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::Block &gt;**](structstd_1_1formatter_3_01endstone_1_1Block_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::BlockData &gt;**](structstd_1_1formatter_3_01endstone_1_1BlockData_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::BlockState &gt;**](structstd_1_1formatter_3_01endstone_1_1BlockState_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::BlockStates &gt;**](structstd_1_1formatter_3_01endstone_1_1BlockStates_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::BlockStates::mapped\_type &gt;**](structstd_1_1formatter_3_01endstone_1_1BlockStates_1_1mapped__type_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::BlockStates::value\_type &gt;**](structstd_1_1formatter_3_01endstone_1_1BlockStates_1_1value__type_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::ByteArrayTag &gt;**](structstd_1_1formatter_3_01endstone_1_1ByteArrayTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::ByteTag &gt;**](structstd_1_1formatter_3_01endstone_1_1ByteTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::Chunk &gt;**](structstd_1_1formatter_3_01endstone_1_1Chunk_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::CompoundTag &gt;**](structstd_1_1formatter_3_01endstone_1_1CompoundTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::CompoundTag::map\_type::value\_type &gt;**](structstd_1_1formatter_3_01endstone_1_1CompoundTag_1_1map__type_1_1value__type_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::DamageSource &gt;**](structstd_1_1formatter_3_01endstone_1_1DamageSource_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::Dimension &gt;**](structstd_1_1formatter_3_01endstone_1_1Dimension_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::DoubleTag &gt;**](structstd_1_1formatter_3_01endstone_1_1DoubleTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::FloatTag &gt;**](structstd_1_1formatter_3_01endstone_1_1FloatTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::Identifier&lt; T &gt; &gt;**](structstd_1_1formatter_3_01endstone_1_1Identifier_3_01T_01_4_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::IntArrayTag &gt;**](structstd_1_1formatter_3_01endstone_1_1IntArrayTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::IntTag &gt;**](structstd_1_1formatter_3_01endstone_1_1IntTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::ItemStack &gt;**](structstd_1_1formatter_3_01endstone_1_1ItemStack_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::ListTag &gt;**](structstd_1_1formatter_3_01endstone_1_1ListTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::Location &gt;**](structstd_1_1formatter_3_01endstone_1_1Location_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::LongTag &gt;**](structstd_1_1formatter_3_01endstone_1_1LongTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::ShortTag &gt;**](structstd_1_1formatter_3_01endstone_1_1ShortTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::SocketAddress &gt;**](structstd_1_1formatter_3_01endstone_1_1SocketAddress_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::StringTag &gt;**](structstd_1_1formatter_3_01endstone_1_1StringTag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::Vector &gt;**](structstd_1_1formatter_3_01endstone_1_1Vector_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::detail::JoinView&lt; It, Sentinel &gt; &gt;**](structstd_1_1formatter_3_01endstone_1_1detail_1_1JoinView_3_01It_00_01Sentinel_01_4_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::nbt::Tag &gt;**](structstd_1_1formatter_3_01endstone_1_1nbt_1_1Tag_01_4.md) 
    * **struct** [**std::formatter&lt; endstone::nbt::escape\_view &gt;**](structstd_1_1formatter_3_01endstone_1_1nbt_1_1escape__view_01_4.md) 

