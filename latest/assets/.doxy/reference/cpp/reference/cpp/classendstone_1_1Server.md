

# Class endstone::Server



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Server**](classendstone_1_1Server.md)



_Represents a server implementation._ 

* `#include <endstone/server.h>`























## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  const std::string | [**BroadcastChannelAdmin**](#variable-broadcastchanneladmin)   = `"endstone.broadcast.admin"`<br>_Used for all administrative messages, such as an operator using a command._  |
|  const std::string | [**BroadcastChannelUser**](#variable-broadcastchanneluser)   = `"endstone.broadcast.user"`<br>_Used for all announcement messages, such as informing users that a player has joined._  |














## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Server**](#function-server-12) () = default<br> |
|   | [**Server**](#function-server-22) (const Server &) = delete<br> |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**IRegistry**](classendstone_1_1IRegistry.md) &gt; | [**\_getRegistry**](#function-_getregistry) ([**ClassInfo**](classendstone_1_1ClassInfo.md) type) const = 0<br>_Returns the registry for the given element type._  |
| virtual void | [**broadcast**](#function-broadcast) (const Message & message, const std::string & permission) const = 0<br>_Broadcasts the specified message to every user with the given permission name._  |
| virtual void | [**broadcastMessage**](#function-broadcastmessage-12) (const Message & message) const = 0<br>_Broadcasts the specified message to every user with permission endstone.broadcast.user._  |
|  void | [**broadcastMessage**](#function-broadcastmessage-22) (const std::format\_string&lt; Args... &gt; format, Args &&... args) const<br> |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BlockData**](classendstone_1_1BlockData.md) &gt; | [**createBlockData**](#function-createblockdata-12) ([**Identifier**](classendstone_1_1Identifier.md)&lt; [**BlockType**](classendstone_1_1BlockType.md) &gt; type) const = 0<br>_Creates a new_ [_**BlockData**_](classendstone_1_1BlockData.md) _instance for the specified block type, with all properties initialized to defaults._ |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BlockData**](classendstone_1_1BlockData.md) &gt; | [**createBlockData**](#function-createblockdata-22) ([**Identifier**](classendstone_1_1Identifier.md)&lt; [**BlockType**](classendstone_1_1BlockType.md) &gt; type, BlockStates block\_states) const = 0<br>_Creates a new_ [_**BlockData**_](classendstone_1_1BlockData.md) _instance for the specified block type, with all properties initialized to defaults, except for those provided in data._ |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BossBar**](classendstone_1_1BossBar.md) &gt; | [**createBossBar**](#function-createbossbar-12) (std::string title, BarColor color, [**BarStyle**](namespaceendstone.md#enum-barstyle) style) const = 0<br>_Creates a boss bar instance to display to players. The progress defaults to 1.0._  |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BossBar**](classendstone_1_1BossBar.md) &gt; | [**createBossBar**](#function-createbossbar-22) (std::string title, BarColor color, [**BarStyle**](namespaceendstone.md#enum-barstyle) style, std::vector&lt; [**BarFlag**](namespaceendstone.md#enum-barflag) &gt; flags) const = 0<br>_Creates a boss bar instance to display to players. The progress defaults to 1.0._  |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**MapView**](classendstone_1_1MapView.md) &gt; | [**createMap**](#function-createmap) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; & dimension) const = 0<br>_Create a new map with an automatically assigned ID._  |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Scoreboard**](classendstone_1_1Scoreboard.md) &gt; | [**createScoreboard**](#function-createscoreboard) () = 0<br>_Creates a new_ [_**Scoreboard**_](classendstone_1_1Scoreboard.md) _to be tracked by the server._ |
| virtual bool | [**dispatchCommand**](#function-dispatchcommand) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**CommandSender**](classendstone_1_1CommandSender.md) &gt; & sender, std::string command\_line) const = 0<br>_Dispatches a command on this server, and executes it if found._  |
| virtual float | [**getAverageMillisecondsPerTick**](#function-getaveragemillisecondspertick) () = 0<br>_Gets the average milliseconds per tick (MSPT)._  |
| virtual float | [**getAverageTickUsage**](#function-getaveragetickusage) () = 0<br>_Gets the average tick usage of the server._  |
| virtual float | [**getAverageTicksPerSecond**](#function-getaveragetickspersecond) () = 0<br>_Gets the average ticks per second (TPS)._  |
| virtual [**PlayerBanList**](classendstone_1_1PlayerBanList.md) & | [**getBanList**](#function-getbanlist) () const = 0<br> |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**ConsoleCommandSender**](classendstone_1_1ConsoleCommandSender.md) &gt; | [**getCommandSender**](#function-getcommandsender) () const = 0<br>_Gets a_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _for this server._ |
| virtual float | [**getCurrentMillisecondsPerTick**](#function-getcurrentmillisecondspertick) () = 0<br>_Gets the current milliseconds per tick (MSPT)._  |
| virtual float | [**getCurrentTickUsage**](#function-getcurrenttickusage) () = 0<br>_Gets the current tick usage of the server._  |
| virtual float | [**getCurrentTicksPerSecond**](#function-getcurrenttickspersecond) () = 0<br>_Gets the current ticks per second (TPS)._  |
| virtual [**IpBanList**](classendstone_1_1IpBanList.md) & | [**getIpBanList**](#function-getipbanlist) () const = 0<br> |
| virtual [**ItemFactory**](classendstone_1_1ItemFactory.md) & | [**getItemFactory**](#function-getitemfactory) () const = 0<br> |
| virtual [**Language**](classendstone_1_1Language.md) & | [**getLanguage**](#function-getlanguage) () const = 0<br>_Gets the current language interface used by the server._  |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Level**](classendstone_1_1Level.md) &gt; | [**getLevel**](#function-getlevel) () const = 0<br>_Gets the server level._  |
| virtual [**Logger**](classendstone_1_1Logger.md) & | [**getLogger**](#function-getlogger) () const = 0<br>_Returns the primary logger associated with this server instance._  |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**MapView**](classendstone_1_1MapView.md) &gt; | [**getMap**](#function-getmap) (std::int64\_t id) const = 0<br>_Gets the map from the given item ID._  |
| virtual int | [**getMaxPlayers**](#function-getmaxplayers) () const = 0<br>_Get the maximum amount of players which can login to this server._  |
| virtual std::string | [**getMinecraftVersion**](#function-getminecraftversion) () const = 0<br>_Gets the Minecraft version that this server is running._  |
| virtual std::string | [**getName**](#function-getname) () const = 0<br>_Gets the name of this server implementation._  |
| virtual bool | [**getOnlineMode**](#function-getonlinemode) () const = 0<br>_Gets whether the_ [_**Server**_](classendstone_1_1Server.md) _is in online mode or not._ |
| virtual std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; &gt; | [**getOnlinePlayers**](#function-getonlineplayers) () const = 0<br>_Gets a list of all currently online players._  |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; | [**getPlayer**](#function-getplayer-12) ([**endstone::UUID**](classendstone_1_1UUID.md) id) const = 0<br>_Gets the player with the given_ [_**UUID**_](classendstone_1_1UUID.md) _._ |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; | [**getPlayer**](#function-getplayer-22) (std::string name) const = 0<br>_Gets the player with the exact given name, case-insensitive._  |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**PluginCommand**](classendstone_1_1PluginCommand.md) &gt; | [**getPluginCommand**](#function-getplugincommand) (std::string name) const = 0<br>_Gets a_ [_**PluginCommand**_](classendstone_1_1PluginCommand.md) _with the given name or alias._ |
| virtual [**PluginManager**](classendstone_1_1PluginManager.md) & | [**getPluginManager**](#function-getpluginmanager) () const = 0<br>_Gets the plugin manager for interfacing with plugins._  |
| virtual int | [**getPort**](#function-getport) () const = 0<br>_Get the game port that the server runs on._  |
| virtual int | [**getProtocolVersion**](#function-getprotocolversion) () const = 0<br>_Gets the network protocol version that this server supports._  |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Recipe**](classendstone_1_1Recipe.md) &gt; | [**getRecipe**](#function-getrecipe) ([**Identifier**](classendstone_1_1Identifier.md)&lt; [**Recipe**](classendstone_1_1Recipe.md) &gt; id) const = 0<br> |
| virtual std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Recipe**](classendstone_1_1Recipe.md) &gt; &gt; | [**getRecipes**](#function-getrecipes) () const = 0<br> |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Registry**](classendstone_1_1Registry.md)&lt; T &gt; &gt; | [**getRegistry**](#function-getregistry) () const<br>_Returns the registry for the given element type._  |
| virtual [**Scheduler**](classendstone_1_1Scheduler.md) & | [**getScheduler**](#function-getscheduler) () const = 0<br>_Gets the scheduler for managing scheduled events._  |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Scoreboard**](classendstone_1_1Scoreboard.md) &gt; | [**getScoreboard**](#function-getscoreboard) () const = 0<br>_Gets the primary_ [_**Scoreboard**_](classendstone_1_1Scoreboard.md) _controlled by the server._ |
| virtual [**ServiceManager**](classendstone_1_1ServiceManager.md) & | [**getServiceManager**](#function-getservicemanager) () const = 0<br> |
| virtual std::chrono::system\_clock::time\_point | [**getStartTime**](#function-getstarttime) () = 0<br>_Gets the start time of the server._  |
| virtual std::string | [**getVersion**](#function-getversion) () const = 0<br>_Gets the version string of this server implementation._  |
| virtual bool | [**isPrimaryThread**](#function-isprimarythread) () const = 0<br>_Checks the current thread against the expected primary server thread._  |
|  Server & | [**operator=**](#function-operator) (const Server &) = delete<br> |
| virtual void | [**reload**](#function-reload) () = 0<br>_Reloads the server configuration, functions, scripts and plugins._  |
| virtual void | [**reloadData**](#function-reloaddata) () = 0<br>_Reload only the Minecraft data for the server._  |
| virtual void | [**setMaxPlayers**](#function-setmaxplayers) (int max\_players) = 0<br>_Set the maximum amount of players allowed to be logged in at once._  |
| virtual void | [**shutdown**](#function-shutdown) () = 0<br>_Shutdowns the server, stopping everything._  |
| virtual  | [**~Server**](#function-server) () = default<br> |




























## Public Static Attributes Documentation




### variable BroadcastChannelAdmin 

_Used for all administrative messages, such as an operator using a command._ 
```C++
const std::string endstone::Server::BroadcastChannelAdmin;
```




<hr>



### variable BroadcastChannelUser 

_Used for all announcement messages, such as informing users that a player has joined._ 
```C++
const std::string endstone::Server::BroadcastChannelUser;
```




<hr>
## Public Functions Documentation




### function Server [1/2]

```C++
endstone::Server::Server () = default
```




<hr>



### function Server [2/2]

```C++
endstone::Server::Server (
    const Server &
) = delete
```




<hr>



### function \_getRegistry 

_Returns the registry for the given element type._ 
```C++
virtual Nullable < IRegistry > endstone::Server::_getRegistry (
    ClassInfo type
) const = 0
```



If no registry is present for the given type, an empty handle will be returned.




**Parameters:**


* `type` the element type of the registry to get



**Returns:**

the corresponding registry, or an empty handle if not present 





        

<hr>



### function broadcast 

_Broadcasts the specified message to every user with the given permission name._ 
```C++
virtual void endstone::Server::broadcast (
    const Message & message,
    const std::string & permission
) const = 0
```





**Parameters:**


* `message` message to broadcast 
* `permission` the required permission Permissibles must have to receive the broadcast 




        

<hr>



### function broadcastMessage [1/2]

_Broadcasts the specified message to every user with permission endstone.broadcast.user._ 
```C++
virtual void endstone::Server::broadcastMessage (
    const Message & message
) const = 0
```





**Parameters:**


* `message` the message 




        

<hr>



### function broadcastMessage [2/2]

```C++
template<typename... Args>
inline void endstone::Server::broadcastMessage (
    const std::format_string< Args... > format,
    Args &&... args
) const
```




<hr>



### function createBlockData [1/2]

_Creates a new_ [_**BlockData**_](classendstone_1_1BlockData.md) _instance for the specified block type, with all properties initialized to defaults._
```C++
virtual NotNull < BlockData > endstone::Server::createBlockData (
    Identifier < BlockType > type
) const = 0
```





**Parameters:**


* `type` the block type 



**Returns:**

new data instance 





        

<hr>



### function createBlockData [2/2]

_Creates a new_ [_**BlockData**_](classendstone_1_1BlockData.md) _instance for the specified block type, with all properties initialized to defaults, except for those provided in data._
```C++
virtual NotNull < BlockData > endstone::Server::createBlockData (
    Identifier < BlockType > type,
    BlockStates block_states
) const = 0
```





**Parameters:**


* `type` the block type 
* `block_states` block states, for example `{"old_leaf_type":"birch", "persistent_bit":true}` 



**Returns:**

new data instance 





        

<hr>



### function createBossBar [1/2]

_Creates a boss bar instance to display to players. The progress defaults to 1.0._ 
```C++
virtual NotNull < BossBar > endstone::Server::createBossBar (
    std::string title,
    BarColor color,
    BarStyle style
) const = 0
```





**Parameters:**


* `title` the title of the boss bar 
* `color` the color of the boss bar 
* `style` the style of the boss bar 



**Returns:**

the created boss bar 





        

<hr>



### function createBossBar [2/2]

_Creates a boss bar instance to display to players. The progress defaults to 1.0._ 
```C++
virtual NotNull < BossBar > endstone::Server::createBossBar (
    std::string title,
    BarColor color,
    BarStyle style,
    std::vector< BarFlag > flags
) const = 0
```





**Parameters:**


* `title` the title of the boss bar 
* `color` the color of the boss bar 
* `style` the style of the boss bar 
* `flags` a list of flags to set on the boss bar 



**Returns:**

the created boss bar 





        

<hr>



### function createMap 

_Create a new map with an automatically assigned ID._ 
```C++
virtual NotNull < MapView > endstone::Server::createMap (
    const NotNull < Dimension > & dimension
) const = 0
```





**Parameters:**


* `dimension` the [**Dimension**](classendstone_1_1Dimension.md) the map will belong to



**Returns:**

a newly created map view 





        

<hr>



### function createScoreboard 

_Creates a new_ [_**Scoreboard**_](classendstone_1_1Scoreboard.md) _to be tracked by the server._
```C++
virtual NotNull < Scoreboard > endstone::Server::createScoreboard () = 0
```



This will not be saved by the server and is not affected by the /scoreboard command.




**Returns:**

the newly created [**Scoreboard**](classendstone_1_1Scoreboard.md) 





        

<hr>



### function dispatchCommand 

_Dispatches a command on this server, and executes it if found._ 
```C++
virtual bool endstone::Server::dispatchCommand (
    const NotNull < CommandSender > & sender,
    std::string command_line
) const = 0
```





**Parameters:**


* `sender` the apparent sender of the command 
* `command_line` the command + arguments. 



**Returns:**

returns false if no target is found 





        

<hr>



### function getAverageMillisecondsPerTick 

_Gets the average milliseconds per tick (MSPT)._ 
```C++
virtual float endstone::Server::getAverageMillisecondsPerTick () = 0
```





**Returns:**

The average number of milliseconds per tick. 





        

<hr>



### function getAverageTickUsage 

_Gets the average tick usage of the server._ 
```C++
virtual float endstone::Server::getAverageTickUsage () = 0
```





**Returns:**

The average tick usage in percentage. 





        

<hr>



### function getAverageTicksPerSecond 

_Gets the average ticks per second (TPS)._ 
```C++
virtual float endstone::Server::getAverageTicksPerSecond () = 0
```





**Returns:**

The average ticks per second 





        

<hr>



### function getBanList 

```C++
virtual PlayerBanList & endstone::Server::getBanList () const = 0
```



Gets the player ban list.




**Returns:**

The player ban list 





        

<hr>



### function getCommandSender 

_Gets a_ [_**CommandSender**_](classendstone_1_1CommandSender.md) _for this server._
```C++
virtual NotNull < ConsoleCommandSender > endstone::Server::getCommandSender () const = 0
```





**Returns:**

a console command sender 





        

<hr>



### function getCurrentMillisecondsPerTick 

_Gets the current milliseconds per tick (MSPT)._ 
```C++
virtual float endstone::Server::getCurrentMillisecondsPerTick () = 0
```





**Returns:**

The average current of milliseconds per tick. 





        

<hr>



### function getCurrentTickUsage 

_Gets the current tick usage of the server._ 
```C++
virtual float endstone::Server::getCurrentTickUsage () = 0
```





**Returns:**

The current tick usage in percentage. 





        

<hr>



### function getCurrentTicksPerSecond 

_Gets the current ticks per second (TPS)._ 
```C++
virtual float endstone::Server::getCurrentTicksPerSecond () = 0
```





**Returns:**

The current ticks per second 





        

<hr>



### function getIpBanList 

```C++
virtual IpBanList & endstone::Server::getIpBanList () const = 0
```



Gets the IP ban list.




**Returns:**

The IP ban list 





        

<hr>



### function getItemFactory 

```C++
virtual ItemFactory & endstone::Server::getItemFactory () const = 0
```



Gets the instance of the item factory (for [**ItemMeta**](classendstone_1_1ItemMeta.md)).




**Returns:**

the item factory 




**See also:** [**ItemFactory**](classendstone_1_1ItemFactory.md) 



        

<hr>



### function getLanguage 

_Gets the current language interface used by the server._ 
```C++
virtual Language & endstone::Server::getLanguage () const = 0
```





**Returns:**

[**Language**](classendstone_1_1Language.md) interface used by the server for translations. 





        

<hr>



### function getLevel 

_Gets the server level._ 
```C++
virtual Nullable < Level > endstone::Server::getLevel () const = 0
```





**Returns:**

the server level 





        

<hr>



### function getLogger 

_Returns the primary logger associated with this server instance._ 
```C++
virtual Logger & endstone::Server::getLogger () const = 0
```





**Returns:**

[**Logger**](classendstone_1_1Logger.md) associated with this server 





        

<hr>



### function getMap 

_Gets the map from the given item ID._ 
```C++
virtual Nullable < MapView > endstone::Server::getMap (
    std::int64_t id
) const = 0
```





**Parameters:**


* `id` the id of the map to get



**Returns:**

a map view if it exists, or an empty handle otherwise 





        

<hr>



### function getMaxPlayers 

_Get the maximum amount of players which can login to this server._ 
```C++
virtual int endstone::Server::getMaxPlayers () const = 0
```





**Returns:**

the amount of players this server allows 





        

<hr>



### function getMinecraftVersion 

_Gets the Minecraft version that this server is running._ 
```C++
virtual std::string endstone::Server::getMinecraftVersion () const = 0
```





**Returns:**

version of Minecraft 





        

<hr>



### function getName 

_Gets the name of this server implementation._ 
```C++
virtual std::string endstone::Server::getName () const = 0
```





**Returns:**

name of this server implementation 





        

<hr>



### function getOnlineMode 

_Gets whether the_ [_**Server**_](classendstone_1_1Server.md) _is in online mode or not._
```C++
virtual bool endstone::Server::getOnlineMode () const = 0
```





**Returns:**

true if the server authenticates clients, false otherwise 





        

<hr>



### function getOnlinePlayers 

_Gets a list of all currently online players._ 
```C++
virtual std::vector< NotNull < Player > > endstone::Server::getOnlinePlayers () const = 0
```





**Returns:**

a list of currently online players. 





        

<hr>



### function getPlayer [1/2]

_Gets the player with the given_ [_**UUID**_](classendstone_1_1UUID.md) _._
```C++
virtual Nullable < Player > endstone::Server::getPlayer (
    endstone::UUID id
) const = 0
```





**Parameters:**


* `id` [**UUID**](classendstone_1_1UUID.md) of the player to retrieve 



**Returns:**

a player object if one was found, an empty handle otherwise 





        

<hr>



### function getPlayer [2/2]

_Gets the player with the exact given name, case-insensitive._ 
```C++
virtual Nullable < Player > endstone::Server::getPlayer (
    std::string name
) const = 0
```





**Parameters:**


* `name` Exact name of the player to retrieve 



**Returns:**

a player object if one was found, an empty handle otherwise 





        

<hr>



### function getPluginCommand 

_Gets a_ [_**PluginCommand**_](classendstone_1_1PluginCommand.md) _with the given name or alias._
```C++
virtual Nullable < PluginCommand > endstone::Server::getPluginCommand (
    std::string name
) const = 0
```





**Parameters:**


* `name` the name of the command to retrieve 



**Returns:**

a plugin command if found, null otherwise 





        

<hr>



### function getPluginManager 

_Gets the plugin manager for interfacing with plugins._ 
```C++
virtual PluginManager & endstone::Server::getPluginManager () const = 0
```





**Returns:**

a plugin manager for this [**Server**](classendstone_1_1Server.md) instance 





        

<hr>



### function getPort 

_Get the game port that the server runs on._ 
```C++
virtual int endstone::Server::getPort () const = 0
```





**Returns:**

the port number of this server 





        

<hr>



### function getProtocolVersion 

_Gets the network protocol version that this server supports._ 
```C++
virtual int endstone::Server::getProtocolVersion () const = 0
```





**Returns:**

version of network protocol 





        

<hr>



### function getRecipe 

```C++
virtual Nullable < Recipe > endstone::Server::getRecipe (
    Identifier < Recipe > id
) const = 0
```



Get the [**Recipe**](classendstone_1_1Recipe.md) for the given identifier.




**Note:**

An identifier shared by several cooking stations gives the recipe of the first of furnace, blast furnace, smoker and campfire that has it.




**Parameters:**


* `id` the identifier of the recipe to return 



**Returns:**

the recipe for the given identifier or nullptr 





        

<hr>



### function getRecipes 

```C++
virtual std::vector< NotNull < Recipe > > endstone::Server::getRecipes () const = 0
```



Gets the list of shaped, shapeless and cooking recipes.




**Returns:**

the recipes, empty before the level is loaded 





        

<hr>



### function getRegistry 

_Returns the registry for the given element type._ 
```C++
template<typename T>
inline NotNull < Registry < T > > endstone::Server::getRegistry () const
```





**Template parameters:**


* `T` The element type whose registry to retrieve. 



**Returns:**

the corresponding registry. 




**Exception:**


* `std::invalid_argument` if the registry is not available yet, which is the case until the world is loaded. 




        

<hr>



### function getScheduler 

_Gets the scheduler for managing scheduled events._ 
```C++
virtual Scheduler & endstone::Server::getScheduler () const = 0
```





**Returns:**

a scheduling service for this server 





        

<hr>



### function getScoreboard 

_Gets the primary_ [_**Scoreboard**_](classendstone_1_1Scoreboard.md) _controlled by the server._
```C++
virtual Nullable < Scoreboard > endstone::Server::getScoreboard () const = 0
```



This [**Scoreboard**](classendstone_1_1Scoreboard.md) is saved by the server, is affected by the /scoreboard command, and is the scoreboard shown by default to players. This will only exist after the level has been loaded.




**Returns:**

the default server scoreboard 





        

<hr>



### function getServiceManager 

```C++
virtual ServiceManager & endstone::Server::getServiceManager () const = 0
```



Gets the service manager.




**Returns:**

The service manager 





        

<hr>



### function getStartTime 

_Gets the start time of the server._ 
```C++
virtual std::chrono::system_clock::time_point endstone::Server::getStartTime () = 0
```





**Returns:**

The start time of the server. 





        

<hr>



### function getVersion 

_Gets the version string of this server implementation._ 
```C++
virtual std::string endstone::Server::getVersion () const = 0
```





**Returns:**

version of this server implementation 





        

<hr>



### function isPrimaryThread 

_Checks the current thread against the expected primary server thread._ 
```C++
virtual bool endstone::Server::isPrimaryThread () const = 0
```





**Returns:**

true if the current thread matches the expected primary thread, false otherwise 





        

<hr>



### function operator= 

```C++
Server & endstone::Server::operator= (
    const Server &
) = delete
```




<hr>



### function reload 

_Reloads the server configuration, functions, scripts and plugins._ 
```C++
virtual void endstone::Server::reload () = 0
```




<hr>



### function reloadData 

_Reload only the Minecraft data for the server._ 
```C++
virtual void endstone::Server::reloadData () = 0
```



This includes functions and script files from all behaviour packs. 


        

<hr>



### function setMaxPlayers 

_Set the maximum amount of players allowed to be logged in at once._ 
```C++
virtual void endstone::Server::setMaxPlayers (
    int max_players
) = 0
```





**Parameters:**


* `max_players` The maximum amount of concurrent players 




        

<hr>



### function shutdown 

_Shutdowns the server, stopping everything._ 
```C++
virtual void endstone::Server::shutdown () = 0
```




<hr>



### function ~Server 

```C++
virtual endstone::Server::~Server () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/server.h`

