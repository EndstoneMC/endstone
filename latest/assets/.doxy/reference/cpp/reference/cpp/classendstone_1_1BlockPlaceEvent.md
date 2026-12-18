

# Class endstone::BlockPlaceEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**BlockPlaceEvent**](classendstone_1_1BlockPlaceEvent.md)



_Called when a block is placed by a player._ [More...](#detailed-description)

* `#include <endstone/event/block/block_place_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**BlockPlaceEvent**](#function-blockplaceevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BlockState**](classendstone_1_1BlockState.md) &gt; & placed\_block, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; & replaced\_block, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; & placed\_against, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player) <br> |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (BlockPlaceEvent) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; & | [**getBlockAgainst**](#function-getblockagainst) () const<br>_Gets the block that this block was placed against._  |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BlockState**](classendstone_1_1BlockState.md) &gt; & | [**getBlockPlacedState**](#function-getblockplacedstate) () const<br>_Gets the_ [_**BlockState**_](classendstone_1_1BlockState.md) _for the block which was placed._ |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; & | [**getBlockReplaced**](#function-getblockreplaced) () const<br>_Gets the block which was replaced._  |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & | [**getPlayer**](#function-getplayer) () const<br>_Gets the player who placed the block involved in this event._  |
|   | [**~BlockPlaceEvent**](#function-blockplaceevent) () override<br> |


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


If a [**BlockPlaceEvent**](classendstone_1_1BlockPlaceEvent.md) is cancelled, the block will not be placed. 


    
## Public Functions Documentation




### function BlockPlaceEvent 

```C++
inline explicit endstone::BlockPlaceEvent::BlockPlaceEvent (
    const NotNull < BlockState > & placed_block,
    const NotNull < Block > & replaced_block,
    const NotNull < Block > & placed_against,
    const NotNull < Player > & player
) 
```




<hr>



### function ENDSTONE\_EVENT 

```C++
endstone::BlockPlaceEvent::ENDSTONE_EVENT (
    BlockPlaceEvent
) 
```




<hr>



### function getBlockAgainst 

_Gets the block that this block was placed against._ 
```C++
inline const NotNull < Block > & endstone::BlockPlaceEvent::getBlockAgainst () const
```





**Returns:**

[**Block**](classendstone_1_1Block.md) the block that the new block was placed against 





        

<hr>



### function getBlockPlacedState 

_Gets the_ [_**BlockState**_](classendstone_1_1BlockState.md) _for the block which was placed._
```C++
inline const NotNull < BlockState > & endstone::BlockPlaceEvent::getBlockPlacedState () const
```





**Returns:**

The [**BlockState**](classendstone_1_1BlockState.md) for the block which was placed. 





        

<hr>



### function getBlockReplaced 

_Gets the block which was replaced._ 
```C++
inline const NotNull < Block > & endstone::BlockPlaceEvent::getBlockReplaced () const
```





**Returns:**

The [**Block**](classendstone_1_1Block.md) which was replaced. 





        

<hr>



### function getPlayer 

_Gets the player who placed the block involved in this event._ 
```C++
inline const NotNull < Player > & endstone::BlockPlaceEvent::getPlayer () const
```





**Returns:**

The [**Player**](classendstone_1_1Player.md) who placed the block involved in this event 





        

<hr>



### function ~BlockPlaceEvent 

```C++
endstone::BlockPlaceEvent::~BlockPlaceEvent () override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/block/block_place_event.h`

