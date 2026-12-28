

# Class endstone::ActorToggleSwimEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ActorToggleSwimEvent**](classendstone_1_1ActorToggleSwimEvent.md)



_Called when an_ [_**Actor**_](classendstone_1_1Actor.md) _'s swimming state is toggled._

* `#include <endstone/event/actor/actor_toggle_swim_event.h>`



Inherits the following classes: [endstone::ActorEvent](classendstone_1_1ActorEvent.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ActorToggleSwimEvent**](#function-actortoggleswimevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Mob**](classendstone_1_1Mob.md) &gt; & actor, bool swimming) <br> |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (ActorToggleSwimEvent) <br> |
|  bool | [**isSwimming**](#function-isswimming) () const<br>_Returns whether the actor is now swimming or has stopped swimming._  |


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




### function ActorToggleSwimEvent 

```C++
inline explicit endstone::ActorToggleSwimEvent::ActorToggleSwimEvent (
    const NotNull < Mob > & actor,
    bool swimming
) 
```




<hr>



### function ENDSTONE\_EVENT 

```C++
endstone::ActorToggleSwimEvent::ENDSTONE_EVENT (
    ActorToggleSwimEvent
) 
```




<hr>



### function isSwimming 

_Returns whether the actor is now swimming or has stopped swimming._ 
```C++
inline bool endstone::ActorToggleSwimEvent::isSwimming () const
```





**Returns:**

New swimming state 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/actor/actor_toggle_swim_event.h`

