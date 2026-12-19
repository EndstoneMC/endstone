

# Class endstone::PlayerShearActorEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerShearActorEvent**](classendstone_1_1PlayerShearActorEvent.md)



_Called when a player shears an actor._ 

* `#include <endstone/event/player/player_shear_actor_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerShearActorEvent) <br> |
|   | [**PlayerShearActorEvent**](#function-playershearactorevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & actor, [**ItemStack**](classendstone_1_1ItemStack.md) item, [**EquipmentSlot**](namespaceendstone.md#enum-equipmentslot) hand) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & | [**getActor**](#function-getactor) () const<br>_Gets the actor the player is shearing._  |
|  [**EquipmentSlot**](namespaceendstone.md#enum-equipmentslot) | [**getHand**](#function-gethand) () const<br>_Gets the hand used to shear the actor._  |
|  const [**ItemStack**](classendstone_1_1ItemStack.md) & | [**getItem**](#function-getitem) () const<br>_Gets the item used to shear the actor._  |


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




### function ENDSTONE\_EVENT 

```C++
endstone::PlayerShearActorEvent::ENDSTONE_EVENT (
    PlayerShearActorEvent
) 
```




<hr>



### function PlayerShearActorEvent 

```C++
inline endstone::PlayerShearActorEvent::PlayerShearActorEvent (
    const NotNull < Player > & player,
    const NotNull < Actor > & actor,
    ItemStack item,
    EquipmentSlot hand
) 
```




<hr>



### function getActor 

_Gets the actor the player is shearing._ 
```C++
inline const NotNull < Actor > & endstone::PlayerShearActorEvent::getActor () const
```





**Returns:**

The actor the player is shearing. 





        

<hr>



### function getHand 

_Gets the hand used to shear the actor._ 
```C++
inline EquipmentSlot endstone::PlayerShearActorEvent::getHand () const
```





**Returns:**

The hand. 





        

<hr>



### function getItem 

_Gets the item used to shear the actor._ 
```C++
inline const ItemStack & endstone::PlayerShearActorEvent::getItem () const
```





**Returns:**

The shears. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_shear_actor_event.h`

