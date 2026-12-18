

# Class endstone::PlayerPortalEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerPortalEvent**](classendstone_1_1PlayerPortalEvent.md)



_Called when a player is about to teleport because it is in contact with a portal._ [More...](#detailed-description)

* `#include <endstone/event/player/player_portal_event.h>`



Inherits the following classes: [endstone::PlayerTeleportEvent](classendstone_1_1PlayerTeleportEvent.md)






































## Public Attributes inherited from endstone::PlayerMoveEvent

See [endstone::PlayerMoveEvent](classendstone_1_1PlayerMoveEvent.md)

| Type | Name |
| ---: | :--- |
|  [**Location**](classendstone_1_1Location.md) | [**from\_**](classendstone_1_1PlayerMoveEvent.md#variable-from_)  <br> |
|  [**Location**](classendstone_1_1Location.md) | [**to\_**](classendstone_1_1PlayerMoveEvent.md#variable-to_)  <br> |












































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) ([**PlayerPortalEvent**](classendstone_1_1PlayerPortalEvent.md)) <br> |


## Public Functions inherited from endstone::PlayerTeleportEvent

See [endstone::PlayerTeleportEvent](classendstone_1_1PlayerTeleportEvent.md)

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](classendstone_1_1PlayerTeleportEvent.md#function-endstone_event) ([**PlayerTeleportEvent**](classendstone_1_1PlayerTeleportEvent.md)) <br> |
|   | [**PlayerMoveEvent**](classendstone_1_1PlayerTeleportEvent.md#function-playermoveevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, [**Location**](classendstone_1_1Location.md) from, [**Location**](classendstone_1_1Location.md) to) <br> |


## Public Functions inherited from endstone::PlayerMoveEvent

See [endstone::PlayerMoveEvent](classendstone_1_1PlayerMoveEvent.md)

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](classendstone_1_1PlayerMoveEvent.md#function-endstone_event) (PlayerMoveEvent) <br> |
|   | [**PlayerMoveEvent**](classendstone_1_1PlayerMoveEvent.md#function-playermoveevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, [**Location**](classendstone_1_1Location.md) from, [**Location**](classendstone_1_1Location.md) to) <br> |
|  const [**Location**](classendstone_1_1Location.md) & | [**getFrom**](classendstone_1_1PlayerMoveEvent.md#function-getfrom) () const<br>_Gets the location this player moved from._  |
|  const [**Location**](classendstone_1_1Location.md) & | [**getTo**](classendstone_1_1PlayerMoveEvent.md#function-getto) () const<br>_Gets the location this player moved to._  |
|  void | [**setFrom**](classendstone_1_1PlayerMoveEvent.md#function-setfrom) (const [**Location**](classendstone_1_1Location.md) & from) <br>_Sets the location to mark as where the player moved from._  |
|  void | [**setTo**](classendstone_1_1PlayerMoveEvent.md#function-setto) (const [**Location**](classendstone_1_1Location.md) & to) <br>_Sets the location that this player will move to._  |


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


For a nether portal, [**PlayerMoveEvent::getTo()**](classendstone_1_1PlayerMoveEvent.md#function-getto) is initially just the starting point for the search for a portal to teleport to. It will initially just be [**PlayerMoveEvent::getFrom()**](classendstone_1_1PlayerMoveEvent.md#function-getfrom) scaled for dimension scaling.


For an end portal, [**PlayerMoveEvent::getTo()**](classendstone_1_1PlayerMoveEvent.md#function-getto) will initially be the exact destination. 


    
## Public Functions Documentation




### function ENDSTONE\_EVENT 

```C++
endstone::PlayerPortalEvent::ENDSTONE_EVENT (
    PlayerPortalEvent
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_portal_event.h`

