

# Class endstone::ActorDeathEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ActorDeathEvent**](classendstone_1_1ActorDeathEvent.md)



_Called when an_ [_**Actor**_](classendstone_1_1Actor.md) _dies._

* `#include <endstone/event/actor/actor_death_event.h>`



Inherits the following classes: [endstone::ActorEvent](classendstone_1_1ActorEvent.md)


Inherited by the following classes: [endstone::PlayerDeathEvent](classendstone_1_1PlayerDeathEvent.md)








































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ActorDeathEvent**](#function-actordeathevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Mob**](classendstone_1_1Mob.md) &gt; & actor, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**DamageSource**](classendstone_1_1DamageSource.md) &gt; & damage\_source) <br> |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (ActorDeathEvent) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**DamageSource**](classendstone_1_1DamageSource.md) &gt; & | [**getDamageSource**](#function-getdamagesource) () const<br>_Gets the source of damage which caused the death._  |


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




### function ActorDeathEvent 

```C++
inline endstone::ActorDeathEvent::ActorDeathEvent (
    const NotNull < Mob > & actor,
    const NotNull < DamageSource > & damage_source
) 
```




<hr>



### function ENDSTONE\_EVENT 

```C++
endstone::ActorDeathEvent::ENDSTONE_EVENT (
    ActorDeathEvent
) 
```




<hr>



### function getDamageSource 

_Gets the source of damage which caused the death._ 
```C++
inline const NotNull < DamageSource > & endstone::ActorDeathEvent::getDamageSource () const
```





**Returns:**

a [**DamageSource**](classendstone_1_1DamageSource.md) detailing the source of the damage for the death. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/actor/actor_death_event.h`

