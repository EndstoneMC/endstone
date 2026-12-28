

# Class endstone::ActorToggleGlideEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ActorToggleGlideEvent**](classendstone_1_1ActorToggleGlideEvent.md)



_Called when an_ [_**Actor**_](classendstone_1_1Actor.md) _'s gliding state is toggled with an elytra._

* `#include <endstone/event/actor/actor_toggle_glide_event.h>`



Inherits the following classes: [endstone::ActorEvent](classendstone_1_1ActorEvent.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ActorToggleGlideEvent**](#function-actortoggleglideevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Mob**](classendstone_1_1Mob.md) &gt; & actor, bool gliding) <br> |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (ActorToggleGlideEvent) <br> |
|  bool | [**isGliding**](#function-isgliding) () const<br>_Returns whether the actor is now gliding or has stopped gliding._  |


## Public Functions inherited from endstone::ActorEvent

See [endstone::ActorEvent](classendstone_1_1ActorEvent.md)

| Type | Name |
| ---: | :--- |
|   | [**ActorEvent**](classendstone_1_1ActorEvent.md#function-actorevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; T &gt; & actor) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; T &gt; & | [**getActor**](classendstone_1_1ActorEvent.md#function-getactor) () const<br>_Returns the_ [_**Actor**_](classendstone_1_1Actor.md) _involved in this event._ |
|  const [**ActorType**](classendstone_1_1ActorType.md) & | [**getActorType**](classendstone_1_1ActorEvent.md#function-getactortype) () const<br> |
|   | [**~ActorEvent**](classendstone_1_1ActorEvent.md#function-actorevent) () override<br> |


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

