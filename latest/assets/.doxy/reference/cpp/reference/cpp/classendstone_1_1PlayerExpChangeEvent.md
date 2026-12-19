

# Class endstone::PlayerExpChangeEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerExpChangeEvent**](classendstone_1_1PlayerExpChangeEvent.md)



_Called when a player's experience changes naturally._ 

* `#include <endstone/event/player/player_exp_change_event.h>`



Inherits the following classes: [endstone::PlayerEvent](classendstone_1_1PlayerEvent.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerExpChangeEvent) <br> |
|   | [**PlayerExpChangeEvent**](#function-playerexpchangeevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, const [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & source, int amount) <br> |
|  int | [**getAmount**](#function-getamount) () const<br>_Gets the amount of experience the player will receive._  |
|  const [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & | [**getSource**](#function-getsource) () const<br>_Gets the source that provided the experience._  |
|  void | [**setAmount**](#function-setamount) (int amount) <br>_Sets the amount of experience the player will receive._  |


## Public Functions inherited from endstone::PlayerEvent

See [endstone::PlayerEvent](classendstone_1_1PlayerEvent.md)

| Type | Name |
| ---: | :--- |
|   | [**PlayerEvent**](classendstone_1_1PlayerEvent.md#function-playerevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & | [**getPlayer**](classendstone_1_1PlayerEvent.md#function-getplayer) () const<br> |
|   | [**~PlayerEvent**](classendstone_1_1PlayerEvent.md#function-playerevent) () override<br> |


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






















## Protected Attributes inherited from endstone::PlayerEvent

See [endstone::PlayerEvent](classendstone_1_1PlayerEvent.md)

| Type | Name |
| ---: | :--- |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; | [**player\_**](classendstone_1_1PlayerEvent.md#variable-player_)  <br> |


























































## Public Functions Documentation




### function ENDSTONE\_EVENT 

```C++
endstone::PlayerExpChangeEvent::ENDSTONE_EVENT (
    PlayerExpChangeEvent
) 
```




<hr>



### function PlayerExpChangeEvent 

```C++
inline endstone::PlayerExpChangeEvent::PlayerExpChangeEvent (
    const NotNull < Player > & player,
    const Nullable < Actor > & source,
    int amount
) 
```




<hr>



### function getAmount 

_Gets the amount of experience the player will receive._ 
```C++
inline int endstone::PlayerExpChangeEvent::getAmount () const
```





**Returns:**

The amount of experience. 





        

<hr>



### function getSource 

_Gets the source that provided the experience._ 
```C++
inline const Nullable < Actor > & endstone::PlayerExpChangeEvent::getSource () const
```





**Returns:**

The source of the experience, or an empty handle if there is none. 





        

<hr>



### function setAmount 

_Sets the amount of experience the player will receive._ 
```C++
inline void endstone::PlayerExpChangeEvent::setAmount (
    int amount
) 
```





**Parameters:**


* `amount` The amount of experience to set. 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_exp_change_event.h`

