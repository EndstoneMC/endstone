

# Class endstone::ActorEvent

**template &lt;typename T&gt;**



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ActorEvent**](classendstone_1_1ActorEvent.md)



_Represents an Actor-related event._ 

* `#include <endstone/event/actor/actor_event.h>`



Inherits the following classes: [endstone::Event](classendstone_1_1Event.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ActorEvent**](#function-actorevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; T &gt; & actor) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; T &gt; & | [**getActor**](#function-getactor) () const<br>_Returns the_ [_**Actor**_](classendstone_1_1Actor.md) _involved in this event._ |
|  const [**ActorType**](classendstone_1_1ActorType.md) & | [**getActorType**](#function-getactortype) () const<br> |
|   | [**~ActorEvent**](#function-actorevent) () override<br> |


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




### function ActorEvent 

```C++
inline explicit endstone::ActorEvent::ActorEvent (
    const NotNull < T > & actor
) 
```




<hr>



### function getActor 

_Returns the_ [_**Actor**_](classendstone_1_1Actor.md) _involved in this event._
```C++
inline const NotNull < T > & endstone::ActorEvent::getActor () const
```





**Returns:**

[**Actor**](classendstone_1_1Actor.md) which is involved in this event 





        

<hr>



### function getActorType 

```C++
inline const ActorType & endstone::ActorEvent::getActorType () const
```



Gets the [**ActorType**](classendstone_1_1ActorType.md) of the [**Actor**](classendstone_1_1Actor.md) involved in this event.




**Returns:**

[**ActorType**](classendstone_1_1ActorType.md) of the [**Actor**](classendstone_1_1Actor.md) involved in this event 





        

<hr>



### function ~ActorEvent 

```C++
endstone::ActorEvent::~ActorEvent () override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/actor/actor_event.h`

