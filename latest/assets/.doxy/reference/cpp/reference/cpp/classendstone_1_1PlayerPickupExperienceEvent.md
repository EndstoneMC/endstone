

# Class endstone::PlayerPickupExperienceEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerPickupExperienceEvent**](classendstone_1_1PlayerPickupExperienceEvent.md)



_Called when a player is attempting to pick up an experience orb._ [More...](#detailed-description)

* `#include <endstone/event/player/player_pickup_experience_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerPickupExperienceEvent) <br> |
|   | [**PlayerPickupExperienceEvent**](#function-playerpickupexperienceevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & experience\_orb) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & | [**getExperienceOrb**](#function-getexperienceorb) () const<br>_Gets the experience orb that the player is picking up._  |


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


Cancelling the event cancels picking up the experience orb, leaving it in the world. 


    
## Public Functions Documentation




### function ENDSTONE\_EVENT 

```C++
endstone::PlayerPickupExperienceEvent::ENDSTONE_EVENT (
    PlayerPickupExperienceEvent
) 
```




<hr>



### function PlayerPickupExperienceEvent 

```C++
inline endstone::PlayerPickupExperienceEvent::PlayerPickupExperienceEvent (
    const NotNull < Player > & player,
    const NotNull < Actor > & experience_orb
) 
```




<hr>



### function getExperienceOrb 

_Gets the experience orb that the player is picking up._ 
```C++
inline const NotNull < Actor > & endstone::PlayerPickupExperienceEvent::getExperienceOrb () const
```





**Returns:**

The experience orb as an actor. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_pickup_experience_event.h`

