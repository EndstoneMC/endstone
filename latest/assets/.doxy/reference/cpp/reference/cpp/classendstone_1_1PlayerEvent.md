

# Class endstone::PlayerEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerEvent**](classendstone_1_1PlayerEvent.md)



_Represents a player related event._ 

* `#include <endstone/event/player/player_event.h>`



Inherits the following classes: [endstone::Event](classendstone_1_1Event.md)


Inherited by the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md),  [endstone::PlayerBedLeaveEvent](classendstone_1_1PlayerBedLeaveEvent.md),  [endstone::PlayerDimensionChangeEvent](classendstone_1_1PlayerDimensionChangeEvent.md),  [endstone::PlayerExpChangeEvent](classendstone_1_1PlayerExpChangeEvent.md),  [endstone::PlayerJoinEvent](classendstone_1_1PlayerJoinEvent.md),  [endstone::PlayerLevelChangeEvent](classendstone_1_1PlayerLevelChangeEvent.md),  [endstone::PlayerQuitEvent](classendstone_1_1PlayerQuitEvent.md),  [endstone::PlayerRespawnEvent](classendstone_1_1PlayerRespawnEvent.md),  [endstone::PlayerToggleCrawlEvent](classendstone_1_1PlayerToggleCrawlEvent.md),  [endstone::PlayerToggleFlightEvent](classendstone_1_1PlayerToggleFlightEvent.md),  [endstone::PlayerToggleSneakEvent](classendstone_1_1PlayerToggleSneakEvent.md),  [endstone::PlayerToggleSprintEvent](classendstone_1_1PlayerToggleSprintEvent.md)




















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**PlayerEvent**](#function-playerevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & | [**getPlayer**](#function-getplayer) () const<br> |
|   | [**~PlayerEvent**](#function-playerevent) () override<br> |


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














## Protected Attributes

| Type | Name |
| ---: | :--- |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; | [**player\_**](#variable-player_)  <br> |








































## Public Functions Documentation




### function PlayerEvent 

```C++
inline explicit endstone::PlayerEvent::PlayerEvent (
    const NotNull < Player > & player
) 
```




<hr>



### function getPlayer 

```C++
inline const NotNull < Player > & endstone::PlayerEvent::getPlayer () const
```



Returns the player involved in this event




**Returns:**

[**Player**](classendstone_1_1Player.md) who is involved in this event 





        

<hr>



### function ~PlayerEvent 

```C++
endstone::PlayerEvent::~PlayerEvent () override
```




<hr>
## Protected Attributes Documentation




### variable player\_ 

```C++
NotNull<Player> endstone::PlayerEvent::player_;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_event.h`

