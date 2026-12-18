

# Class endstone::WeatherEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**WeatherEvent**](classendstone_1_1WeatherEvent.md)



_Represents a Weather-related event._ 

* `#include <endstone/event/weather/weather_event.h>`



Inherits the following classes: [endstone::Event](classendstone_1_1Event.md)


Inherited by the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)




















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**WeatherEvent**](#function-weatherevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Level**](classendstone_1_1Level.md) &gt; & level) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Level**](classendstone_1_1Level.md) &gt; & | [**getLevel**](#function-getlevel) () const<br> |
|   | [**~WeatherEvent**](#function-weatherevent) () override<br> |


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




### function WeatherEvent 

```C++
inline explicit endstone::WeatherEvent::WeatherEvent (
    const NotNull < Level > & level
) 
```




<hr>



### function getLevel 

```C++
inline const NotNull < Level > & endstone::WeatherEvent::getLevel () const
```



Returns the [**Level**](classendstone_1_1Level.md) where this event is occurring




**Returns:**

[**Level**](classendstone_1_1Level.md) this event is occurring in 





        

<hr>



### function ~WeatherEvent 

```C++
endstone::WeatherEvent::~WeatherEvent () override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/weather/weather_event.h`

