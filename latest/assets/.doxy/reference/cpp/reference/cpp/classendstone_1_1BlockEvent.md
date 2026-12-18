

# Class endstone::BlockEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**BlockEvent**](classendstone_1_1BlockEvent.md)



_Represents an Block-related event._ 

* `#include <endstone/event/block/block_event.h>`



Inherits the following classes: [endstone::Event](classendstone_1_1Event.md)


Inherited by the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)




















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**BlockEvent**](#function-blockevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; & block) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; & | [**getBlock**](#function-getblock) () const<br>_Gets the block involved in this event._  |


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














## Protected Attributes

| Type | Name |
| ---: | :--- |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; | [**block\_**](#variable-block_)  <br> |








































## Public Functions Documentation




### function BlockEvent 

```C++
inline explicit endstone::BlockEvent::BlockEvent (
    const NotNull < Block > & block
) 
```




<hr>



### function getBlock 

_Gets the block involved in this event._ 
```C++
inline const NotNull < Block > & endstone::BlockEvent::getBlock () const
```





**Returns:**

The [**Block**](classendstone_1_1Block.md) which block is involved in this event 





        

<hr>
## Protected Attributes Documentation




### variable block\_ 

```C++
NotNull<Block> endstone::BlockEvent::block_;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/block/block_event.h`

