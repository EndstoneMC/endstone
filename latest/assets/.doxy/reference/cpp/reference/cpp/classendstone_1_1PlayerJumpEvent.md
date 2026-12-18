

# Class endstone::PlayerJumpEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerJumpEvent**](classendstone_1_1PlayerJumpEvent.md)



_Called when a player jumps._ [More...](#detailed-description)

* `#include <endstone/event/player/player_jump_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerJumpEvent) <br> |
|   | [**PlayerJumpEvent**](#function-playerjumpevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, [**Location**](classendstone_1_1Location.md) from, [**Location**](classendstone_1_1Location.md) to) <br> |
|  const [**Location**](classendstone_1_1Location.md) & | [**getFrom**](#function-getfrom) () const<br>_Gets the location this player jumped from._  |
|  const [**Location**](classendstone_1_1Location.md) & | [**getTo**](#function-getto) () const<br>_Gets the location this player jumped to._  |
|  void | [**setFrom**](#function-setfrom) (const [**Location**](classendstone_1_1Location.md) & from) <br>_Sets the location to mark as where the player jumped from._  |


## Public Functions inherited from endstone::Cancellable

See [endstone::Cancellable](classendstone_1_1Cancellable.md)

| Type | Name |
| ---: | :--- |
| virtual void | [**cancel**](classendstone_1_1Cancellable.md#function-cancel) () <br>_Cancel this event. A cancelled event will not be executed in the server, but will still pass to other plugins._  |
| virtual bool | [**isCancelled**](classendstone_1_1Cancellable.md#function-iscancelled) () override const<br>_Gets the cancellation state of this event. A cancelled event will not be executed in the server, but will still pass to other plugins._  |
| virtual void | [**setCancelled**](classendstone_1_1Cancellable.md#function-setcancelled) (bool cancel) override<br>_Sets the cancellation state of this event. A cancelled event will not be executed in the server, but will still pass to other plugins._  |


## Public Functions inherited from endstone::ICancellable

See [endstone::ICancellable](classendstone_1_1ICancellable.md)

| Type | Name |
| ---: | :--- |
| virtual void | [**cancel**](classendstone_1_1ICancellable.md#function-cancel) () = 0<br> |
| virtual bool | [**isCancelled**](classendstone_1_1ICancellable.md#function-iscancelled) () const = 0<br> |
| virtual void | [**setCancelled**](classendstone_1_1ICancellable.md#function-setcancelled) (bool cancel) = 0<br> |
| virtual  | [**~ICancellable**](classendstone_1_1ICancellable.md#function-icancellable) () = default<br> |
















































































## Detailed Description


If this event is cancelled, the player will be moved back to the location given by [**getFrom()**](classendstone_1_1PlayerJumpEvent.md#function-getfrom). This will not call an event. 


    
## Public Functions Documentation




### function ENDSTONE\_EVENT 

```C++
endstone::PlayerJumpEvent::ENDSTONE_EVENT (
    PlayerJumpEvent
) 
```




<hr>



### function PlayerJumpEvent 

```C++
inline explicit endstone::PlayerJumpEvent::PlayerJumpEvent (
    const NotNull < Player > & player,
    Location from,
    Location to
) 
```




<hr>



### function getFrom 

_Gets the location this player jumped from._ 
```C++
inline const Location & endstone::PlayerJumpEvent::getFrom () const
```





**Returns:**

[**Location**](classendstone_1_1Location.md) the player jumped from 





        

<hr>



### function getTo 

_Gets the location this player jumped to._ 
```C++
inline const Location & endstone::PlayerJumpEvent::getTo () const
```



This information is based on what the client sends, it typically has little relation to the arc of the jump at any given point.




**Returns:**

[**Location**](classendstone_1_1Location.md) the player jumped to 





        

<hr>



### function setFrom 

_Sets the location to mark as where the player jumped from._ 
```C++
inline void endstone::PlayerJumpEvent::setFrom (
    const Location & from
) 
```





**Parameters:**


* `from` New location to mark as the players previous location 



**Exception:**


* `std::invalid_argument` if the location has no dimension 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_jump_event.h`

