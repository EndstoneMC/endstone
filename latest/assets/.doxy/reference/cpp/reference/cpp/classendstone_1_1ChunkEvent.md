

# Class endstone::ChunkEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ChunkEvent**](classendstone_1_1ChunkEvent.md)



_Represents a_ [_**Chunk**_](classendstone_1_1Chunk.md) _related event._

* `#include <endstone/event/chunk/chunk_event.h>`



Inherits the following classes: [endstone::DimensionEvent](classendstone_1_1DimensionEvent.md)


Inherited by the following classes: [endstone::ChunkLoadEvent](classendstone_1_1ChunkLoadEvent.md),  [endstone::ChunkUnloadEvent](classendstone_1_1ChunkUnloadEvent.md)




























































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ChunkEvent**](#function-chunkevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Chunk**](classendstone_1_1Chunk.md) &gt; & chunk) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Chunk**](classendstone_1_1Chunk.md) &gt; & | [**getChunk**](#function-getchunk) () const<br> |


## Public Functions inherited from endstone::DimensionEvent

See [endstone::DimensionEvent](classendstone_1_1DimensionEvent.md)

| Type | Name |
| ---: | :--- |
|   | [**DimensionEvent**](classendstone_1_1DimensionEvent.md#function-dimensionevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; & dimension) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; & | [**getDimension**](classendstone_1_1DimensionEvent.md#function-getdimension) () const<br> |


## Public Functions inherited from endstone::LevelEvent

See [endstone::LevelEvent](classendstone_1_1LevelEvent.md)

| Type | Name |
| ---: | :--- |
|   | [**LevelEvent**](classendstone_1_1LevelEvent.md#function-levelevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Level**](classendstone_1_1Level.md) &gt; & level) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Level**](classendstone_1_1Level.md) &gt; & | [**getLevel**](classendstone_1_1LevelEvent.md#function-getlevel) () const<br> |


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




### function ChunkEvent 

```C++
inline explicit endstone::ChunkEvent::ChunkEvent (
    const NotNull < Chunk > & chunk
) 
```




<hr>



### function getChunk 

```C++
inline const NotNull < Chunk > & endstone::ChunkEvent::getChunk () const
```



Gets the chunk being loaded/unloaded




**Returns:**

[**Chunk**](classendstone_1_1Chunk.md) that triggered this event 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/chunk/chunk_event.h`

