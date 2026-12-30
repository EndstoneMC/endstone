

# Class endstone::ActorToggleGlideEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ActorToggleGlideEvent**](classendstone_1_1ActorToggleGlideEvent.md)



_Called when an_ [_**Actor**_](classendstone_1_1Actor.md) _'s gliding state is toggled with an elytra._

* `#include <endstone/event/actor/actor_toggle_glide_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ActorToggleGlideEvent**](#function-actortoggleglideevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Mob**](classendstone_1_1Mob.md) &gt; & actor, bool gliding) <br> |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (ActorToggleGlideEvent) <br> |
|  bool | [**isGliding**](#function-isgliding) () const<br>_Returns whether the actor is now gliding or has stopped gliding._  |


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




### function ActorToggleGlideEvent 

```C++
inline explicit endstone::ActorToggleGlideEvent::ActorToggleGlideEvent (
    const NotNull < Mob > & actor,
    bool gliding
) 
```




<hr>



### function ENDSTONE\_EVENT 

```C++
endstone::ActorToggleGlideEvent::ENDSTONE_EVENT (
    ActorToggleGlideEvent
) 
```




<hr>



### function isGliding 

_Returns whether the actor is now gliding or has stopped gliding._ 
```C++
inline bool endstone::ActorToggleGlideEvent::isGliding () const
```





**Returns:**

New gliding state 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/actor/actor_toggle_glide_event.h`

