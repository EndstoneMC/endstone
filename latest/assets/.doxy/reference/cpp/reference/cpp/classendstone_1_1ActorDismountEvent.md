

# Class endstone::ActorDismountEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ActorDismountEvent**](classendstone_1_1ActorDismountEvent.md)



[More...](#detailed-description)

* `#include <endstone/event/actor/actor_dismount_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ActorDismountEvent**](#function-actordismountevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & actor, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & dismounted, bool cancellable=true) <br> |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (ActorDismountEvent) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & | [**getDismounted**](#function-getdismounted) () const<br> |
|  bool | [**isCancellable**](#function-iscancellable) () const<br> |
| virtual void | [**setCancelled**](#function-setcancelled) (bool cancel) override<br> |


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


Called when an [**Actor**](classendstone_1_1Actor.md) stops riding another [**Actor**](classendstone_1_1Actor.md). 


    
## Public Functions Documentation




### function ActorDismountEvent 

```C++
inline explicit endstone::ActorDismountEvent::ActorDismountEvent (
    const NotNull < Actor > & actor,
    const NotNull < Actor > & dismounted,
    bool cancellable=true
) 
```




<hr>



### function ENDSTONE\_EVENT 

```C++
endstone::ActorDismountEvent::ENDSTONE_EVENT (
    ActorDismountEvent
) 
```




<hr>



### function getDismounted 

```C++
inline const NotNull < Actor > & endstone::ActorDismountEvent::getDismounted () const
```



Gets the actor which will no longer be ridden.




**Returns:**

dismounted actor 





        

<hr>



### function isCancellable 

```C++
inline bool endstone::ActorDismountEvent::isCancellable () const
```



Gets whether this dismount can be cancelled.


Dismounts the server carries out regardless, such as when the actor is destroyed or switches vehicles, ignore cancellation.




**Returns:**

`true` if cancelling this event will keep the actor mounted 





        

<hr>



### function setCancelled 

```C++
inline virtual void endstone::ActorDismountEvent::setCancelled (
    bool cancel
) override
```



Implements [*endstone::ICancellable::setCancelled*](classendstone_1_1ICancellable.md#function-setcancelled)


<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/actor/actor_dismount_event.h`

