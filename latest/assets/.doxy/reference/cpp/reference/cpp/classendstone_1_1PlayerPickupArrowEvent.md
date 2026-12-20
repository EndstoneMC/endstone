

# Class endstone::PlayerPickupArrowEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerPickupArrowEvent**](classendstone_1_1PlayerPickupArrowEvent.md)



[More...](#detailed-description)

* `#include <endstone/event/player/player_pickup_arrow_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerPickupArrowEvent) <br> |
|   | [**PlayerPickupArrowEvent**](#function-playerpickuparrowevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & arrow) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & | [**getArrow**](#function-getarrow) () const<br> |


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


Called when a player picks up an arrow from the ground. 


    
## Public Functions Documentation




### function ENDSTONE\_EVENT 

```C++
endstone::PlayerPickupArrowEvent::ENDSTONE_EVENT (
    PlayerPickupArrowEvent
) 
```




<hr>



### function PlayerPickupArrowEvent 

```C++
inline endstone::PlayerPickupArrowEvent::PlayerPickupArrowEvent (
    const NotNull < Player > & player,
    const NotNull < Actor > & arrow
) 
```




<hr>



### function getArrow 

```C++
inline const NotNull < Actor > & endstone::PlayerPickupArrowEvent::getArrow () const
```



Gets the arrow being picked up by the player.




**Returns:**

The arrow being picked up. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_pickup_arrow_event.h`

