

# Class endstone::PlayerToggleSprintEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerToggleSprintEvent**](classendstone_1_1PlayerToggleSprintEvent.md)



_Called when a player toggles their sprinting state._ 

* `#include <endstone/event/player/player_toggle_sprint_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerToggleSprintEvent) <br> |
|   | [**PlayerToggleSprintEvent**](#function-playertogglesprintevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, bool sprinting) <br> |
|  bool | [**isSprinting**](#function-issprinting) () const<br>_Gets whether the player is now sprinting or not._  |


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
















































































## Public Functions Documentation




### function ENDSTONE\_EVENT 

```C++
endstone::PlayerToggleSprintEvent::ENDSTONE_EVENT (
    PlayerToggleSprintEvent
) 
```




<hr>



### function PlayerToggleSprintEvent 

```C++
inline explicit endstone::PlayerToggleSprintEvent::PlayerToggleSprintEvent (
    const NotNull < Player > & player,
    bool sprinting
) 
```




<hr>



### function isSprinting 

_Gets whether the player is now sprinting or not._ 
```C++
inline bool endstone::PlayerToggleSprintEvent::isSprinting () const
```





**Returns:**

sprinting state 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_toggle_sprint_event.h`

