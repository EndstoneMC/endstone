

# Class endstone::PlayerLevelChangeEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerLevelChangeEvent**](classendstone_1_1PlayerLevelChangeEvent.md)



_Called when a player's level changes._ 

* `#include <endstone/event/player/player_level_change_event.h>`



Inherits the following classes: [endstone::PlayerEvent](classendstone_1_1PlayerEvent.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerLevelChangeEvent) <br> |
|   | [**PlayerLevelChangeEvent**](#function-playerlevelchangeevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, int old\_level, int new\_level) <br> |
|  int | [**getNewLevel**](#function-getnewlevel) () const<br>_Gets the new level of the player._  |
|  int | [**getOldLevel**](#function-getoldlevel) () const<br>_Gets the old level of the player._  |


## Public Functions inherited from endstone::PlayerEvent

See [endstone::PlayerEvent](classendstone_1_1PlayerEvent.md)

| Type | Name |
| ---: | :--- |
|   | [**PlayerEvent**](classendstone_1_1PlayerEvent.md#function-playerevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & | [**getPlayer**](classendstone_1_1PlayerEvent.md#function-getplayer) () const<br> |
|   | [**~PlayerEvent**](classendstone_1_1PlayerEvent.md#function-playerevent) () override<br> |


## Public Functions inherited from endstone::Event

See [endstone::Event](classendstone_1_1Event.md)

| Type | Name |
| ---: | :--- |
|   | [**Event**](classendstone_1_1Event.md#function-event-13) (bool async=false) <br> |
|   | [**Event**](classendstone_1_1Event.md#function-event-23) (const Event &) = delete<br> |
|   | [**Event**](classendstone_1_1Event.md#function-event-33) (Event &&) = default<br> |
| virtual std::string | [**getEventName**](classendstone_1_1Event.md#function-geteventname) () const = 0<br> |
|  bool | [**isAsynchronous**](classendstone_1_1Event.md#function-isasynchronous) () const<br> |
|  Event & | [**operator=**](classendstone_1_1Event.md#function-operator) (const Event &) = delete<br> |
|  Event & | [**operator=**](classendstone_1_1Event.md#function-operator_1) (Event &&) = default<br> |
| virtual  | [**~Event**](classendstone_1_1Event.md#function-event) () = default<br> |






















## Protected Attributes inherited from endstone::PlayerEvent

See [endstone::PlayerEvent](classendstone_1_1PlayerEvent.md)

| Type | Name |
| ---: | :--- |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; | [**player\_**](classendstone_1_1PlayerEvent.md#variable-player_)  <br> |


























































## Public Functions Documentation




### function ENDSTONE\_EVENT 

```C++
endstone::PlayerLevelChangeEvent::ENDSTONE_EVENT (
    PlayerLevelChangeEvent
) 
```




<hr>



### function PlayerLevelChangeEvent 

```C++
inline endstone::PlayerLevelChangeEvent::PlayerLevelChangeEvent (
    const NotNull < Player > & player,
    int old_level,
    int new_level
) 
```




<hr>



### function getNewLevel 

_Gets the new level of the player._ 
```C++
inline int endstone::PlayerLevelChangeEvent::getNewLevel () const
```





**Returns:**

The new (current) level of the player. 





        

<hr>



### function getOldLevel 

_Gets the old level of the player._ 
```C++
inline int endstone::PlayerLevelChangeEvent::getOldLevel () const
```





**Returns:**

The old level of the player. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_level_change_event.h`

