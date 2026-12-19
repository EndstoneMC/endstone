

# Class endstone::ActorPickupItemEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ActorPickupItemEvent**](classendstone_1_1ActorPickupItemEvent.md)



[More...](#detailed-description)

* `#include <endstone/event/actor/actor_pickup_item_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ActorPickupItemEvent**](#function-actorpickupitemevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Mob**](classendstone_1_1Mob.md) &gt; & actor, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Item**](classendstone_1_1Item.md) &gt; & item, int remaining) <br> |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (ActorPickupItemEvent) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Item**](classendstone_1_1Item.md) &gt; & | [**getItem**](#function-getitem) () const<br> |
|  int | [**getRemaining**](#function-getremaining) () const<br> |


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


Called when an [**Actor**](classendstone_1_1Actor.md) picks an item up from the ground. 


    
## Public Functions Documentation




### function ActorPickupItemEvent 

```C++
inline explicit endstone::ActorPickupItemEvent::ActorPickupItemEvent (
    const NotNull < Mob > & actor,
    const NotNull < Item > & item,
    int remaining
) 
```




<hr>



### function ENDSTONE\_EVENT 

```C++
endstone::ActorPickupItemEvent::ENDSTONE_EVENT (
    ActorPickupItemEvent
) 
```




<hr>



### function getItem 

```C++
inline const NotNull < Item > & endstone::ActorPickupItemEvent::getItem () const
```



Gets the [**Item**](classendstone_1_1Item.md) picked up by the actor.




**Returns:**

[**Item**](classendstone_1_1Item.md) 





        

<hr>



### function getRemaining 

```C++
inline int endstone::ActorPickupItemEvent::getRemaining () const
```



Gets the amount remaining on the ground, if any.




**Returns:**

amount remaining on the ground 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/actor/actor_pickup_item_event.h`

