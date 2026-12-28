

# Class endstone::PlayerDeathEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerDeathEvent**](classendstone_1_1PlayerDeathEvent.md)



_Called when a_ [_**Player**_](classendstone_1_1Player.md) _dies._

* `#include <endstone/event/actor/player_death_event.h>`



Inherits the following classes: [endstone::ActorDeathEvent](classendstone_1_1ActorDeathEvent.md)






























































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerDeathEvent) <br> |
|   | [**PlayerDeathEvent**](#function-playerdeathevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**DamageSource**](classendstone_1_1DamageSource.md) &gt; & damage\_source, std::optional&lt; Message &gt; death\_message) <br> |
|  std::optional&lt; Message &gt; | [**getDeathMessage**](#function-getdeathmessage) () const<br>_Get the death message that will appear to everyone on the server._  |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; | [**getPlayer**](#function-getplayer) () const<br>_Returns the_ [_**Player**_](classendstone_1_1Player.md) _involved in this event._ |
|  void | [**setDeathMessage**](#function-setdeathmessage) (std::optional&lt; Message &gt; death\_message) <br>_Set the death message that will appear to everyone on the server._  |


## Public Functions inherited from endstone::ActorDeathEvent

See [endstone::ActorDeathEvent](classendstone_1_1ActorDeathEvent.md)

| Type | Name |
| ---: | :--- |
|   | [**ActorDeathEvent**](classendstone_1_1ActorDeathEvent.md#function-actordeathevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Mob**](classendstone_1_1Mob.md) &gt; & actor, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**DamageSource**](classendstone_1_1DamageSource.md) &gt; & damage\_source) <br> |
|   | [**ENDSTONE\_EVENT**](classendstone_1_1ActorDeathEvent.md#function-endstone_event) (ActorDeathEvent) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**DamageSource**](classendstone_1_1DamageSource.md) &gt; & | [**getDamageSource**](classendstone_1_1ActorDeathEvent.md#function-getdamagesource) () const<br>_Gets the source of damage which caused the death._  |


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




### function ENDSTONE\_EVENT 

```C++
endstone::PlayerDeathEvent::ENDSTONE_EVENT (
    PlayerDeathEvent
) 
```




<hr>



### function PlayerDeathEvent 

```C++
inline explicit endstone::PlayerDeathEvent::PlayerDeathEvent (
    const NotNull < Player > & player,
    const NotNull < DamageSource > & damage_source,
    std::optional< Message > death_message
) 
```




<hr>



### function getDeathMessage 

_Get the death message that will appear to everyone on the server._ 
```C++
inline std::optional< Message > endstone::PlayerDeathEvent::getDeathMessage () const
```





**Returns:**

Message to appear to other players on the server. 





        

<hr>



### function getPlayer 

_Returns the_ [_**Player**_](classendstone_1_1Player.md) _involved in this event._
```C++
inline NotNull < Player > endstone::PlayerDeathEvent::getPlayer () const
```





**Returns:**

[**Player**](classendstone_1_1Player.md) which is involved in this event 





        

<hr>



### function setDeathMessage 

_Set the death message that will appear to everyone on the server._ 
```C++
inline void endstone::PlayerDeathEvent::setDeathMessage (
    std::optional< Message > death_message
) 
```





**Parameters:**


* `death_message` Message to appear to other players on the server. 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/actor/player_death_event.h`

