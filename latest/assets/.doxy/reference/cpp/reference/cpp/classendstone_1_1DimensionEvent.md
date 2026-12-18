

# Class endstone::DimensionEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**DimensionEvent**](classendstone_1_1DimensionEvent.md)



_Represents events within a level._ 

* `#include <endstone/event/level/dimension_event.h>`



Inherits the following classes: [endstone::LevelEvent](classendstone_1_1LevelEvent.md)


Inherited by the following classes: [endstone::ChunkEvent](classendstone_1_1ChunkEvent.md)








































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**DimensionEvent**](#function-dimensionevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; & dimension) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; & | [**getDimension**](#function-getdimension) () const<br> |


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




### function DimensionEvent 

```C++
inline explicit endstone::DimensionEvent::DimensionEvent (
    const NotNull < Dimension > & dimension
) 
```




<hr>



### function getDimension 

```C++
inline const NotNull < Dimension > & endstone::DimensionEvent::getDimension () const
```



Gets the dimension primarily involved with this event




**Returns:**

[**Dimension**](classendstone_1_1Dimension.md) which caused this event 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/level/dimension_event.h`

