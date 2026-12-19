

# Class endstone::ActorChangeBlockEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ActorChangeBlockEvent**](classendstone_1_1ActorChangeBlockEvent.md)



_Called when any_ [_**Actor**_](classendstone_1_1Actor.md) _changes a block and a more specific event is not available._[More...](#detailed-description)

* `#include <endstone/event/actor/actor_change_block_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ActorChangeBlockEvent**](#function-actorchangeblockevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & actor, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; & block) <br> |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (ActorChangeBlockEvent) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; & | [**getBlock**](#function-getblock) () const<br>_Gets the block the actor is changing._  |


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


It is not called for falling blocks landing or for sheep eating grass. 


    
## Public Functions Documentation




### function ActorChangeBlockEvent 

```C++
inline explicit endstone::ActorChangeBlockEvent::ActorChangeBlockEvent (
    const NotNull < Actor > & actor,
    const NotNull < Block > & block
) 
```




<hr>



### function ENDSTONE\_EVENT 

```C++
endstone::ActorChangeBlockEvent::ENDSTONE_EVENT (
    ActorChangeBlockEvent
) 
```




<hr>



### function getBlock 

_Gets the block the actor is changing._ 
```C++
inline const NotNull < Block > & endstone::ActorChangeBlockEvent::getBlock () const
```





**Returns:**

the block that is changing 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/actor/actor_change_block_event.h`

