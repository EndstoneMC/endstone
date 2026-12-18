

# Class endstone::PlayerEmoteEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerEmoteEvent**](classendstone_1_1PlayerEmoteEvent.md)



_Called when a player uses an emote._ 

* `#include <endstone/event/player/player_emote_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerEmoteEvent) <br> |
|   | [**PlayerEmoteEvent**](#function-playeremoteevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, std::string emote\_id, bool muted) <br> |
|  std::string | [**getEmoteId**](#function-getemoteid) () const<br>_Gets the emote piece ID._  |
|  bool | [**isMuted**](#function-ismuted) () const<br>_Gets the muted state for the emote._  |
|  void | [**setMuted**](#function-setmuted) (bool muted) <br>_Sets the muted state for the emote._  |
|   | [**~PlayerEmoteEvent**](#function-playeremoteevent) () override<br> |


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
endstone::PlayerEmoteEvent::ENDSTONE_EVENT (
    PlayerEmoteEvent
) 
```




<hr>



### function PlayerEmoteEvent 

```C++
inline explicit endstone::PlayerEmoteEvent::PlayerEmoteEvent (
    const NotNull < Player > & player,
    std::string emote_id,
    bool muted
) 
```




<hr>



### function getEmoteId 

_Gets the emote piece ID._ 
```C++
inline std::string endstone::PlayerEmoteEvent::getEmoteId () const
```





**Returns:**

The emote piece ID 





        

<hr>



### function isMuted 

_Gets the muted state for the emote._ 
```C++
inline bool endstone::PlayerEmoteEvent::isMuted () const
```



This method determines whether the emote is being executed without sending a chat message about the emote.




**Returns:**

true if the emote is muted, false otherwise. 





        

<hr>



### function setMuted 

_Sets the muted state for the emote._ 
```C++
inline void endstone::PlayerEmoteEvent::setMuted (
    bool muted
) 
```





**Note:**

If set to true, the emote will be executed silently, and no chat messages will be sent.




**Parameters:**


* `muted` true to mute the emote and disable chat messages, false to unmute it. 




        

<hr>



### function ~PlayerEmoteEvent 

```C++
endstone::PlayerEmoteEvent::~PlayerEmoteEvent () override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_emote_event.h`

