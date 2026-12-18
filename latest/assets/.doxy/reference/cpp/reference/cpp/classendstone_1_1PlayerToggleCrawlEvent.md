

# Class endstone::PlayerToggleCrawlEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerToggleCrawlEvent**](classendstone_1_1PlayerToggleCrawlEvent.md)



_Called when a player toggles their crawling state._ 

* `#include <endstone/event/player/player_toggle_crawl_event.h>`



Inherits the following classes: [endstone::PlayerEvent](classendstone_1_1PlayerEvent.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerToggleCrawlEvent) <br> |
|   | [**PlayerToggleCrawlEvent**](#function-playertogglecrawlevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, bool crawling) <br> |
|  bool | [**isCrawling**](#function-iscrawling) () const<br>_Returns whether the player is trying to start or stop crawling._  |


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
endstone::PlayerToggleCrawlEvent::ENDSTONE_EVENT (
    PlayerToggleCrawlEvent
) 
```




<hr>



### function PlayerToggleCrawlEvent 

```C++
inline explicit endstone::PlayerToggleCrawlEvent::PlayerToggleCrawlEvent (
    const NotNull < Player > & player,
    bool crawling
) 
```




<hr>



### function isCrawling 

_Returns whether the player is trying to start or stop crawling._ 
```C++
inline bool endstone::PlayerToggleCrawlEvent::isCrawling () const
```





**Returns:**

Crawling state 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_toggle_crawl_event.h`

