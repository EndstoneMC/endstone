

# Class endstone::InventoryInteractEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**InventoryInteractEvent**](classendstone_1_1InventoryInteractEvent.md)



[More...](#detailed-description)

* `#include <endstone/event/inventory/inventory_interact_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**InventoryInteractEvent**](#function-inventoryinteractevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Inventory**](classendstone_1_1Inventory.md) &gt; & inventory, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & who\_clicked) <br> |
|  [**EventResult**](namespaceendstone.md#enum-eventresult) | [**getResult**](#function-getresult) () const<br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & | [**getWhoClicked**](#function-getwhoclicked) () const<br> |
| virtual bool | [**isCancelled**](#function-iscancelled) () override const<br> |
| virtual void | [**setCancelled**](#function-setcancelled) (bool cancel) override<br> |
|  void | [**setResult**](#function-setresult) ([**EventResult**](namespaceendstone.md#enum-eventresult) result) <br> |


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


An abstract base class for events that describe an interaction between a [**Player**](classendstone_1_1Player.md) and the contents of an [**Inventory**](classendstone_1_1Inventory.md). 


    
## Public Functions Documentation




### function InventoryInteractEvent 

```C++
inline endstone::InventoryInteractEvent::InventoryInteractEvent (
    const NotNull < Inventory > & inventory,
    const NotNull < Player > & who_clicked
) 
```




<hr>



### function getResult 

```C++
inline EventResult endstone::InventoryInteractEvent::getResult () const
```



Gets the result of this event. The result describes the behavior that will be applied to the inventory in relation to this event.




**Returns:**

the result of this event. 





        

<hr>



### function getWhoClicked 

```C++
inline const NotNull < Player > & endstone::InventoryInteractEvent::getWhoClicked () const
```



Gets the player who performed the click.




**Returns:**

The clicking player. 





        

<hr>



### function isCancelled 

```C++
inline virtual bool endstone::InventoryInteractEvent::isCancelled () override const
```



Gets whether this event is cancelled. This is based off of the value returned by [**getResult()**](classendstone_1_1InventoryInteractEvent.md#function-getresult). `EventResult::Allow` and `EventResult::Default` will result in a returned value of `false`, but `EventResult::Deny` will result in a returned value of `true`.




**Returns:**

whether the event is cancelled 





        
Implements [*endstone::Cancellable::isCancelled*](classendstone_1_1Cancellable.md#function-iscancelled)


<hr>



### function setCancelled 

```C++
inline virtual void endstone::InventoryInteractEvent::setCancelled (
    bool cancel
) override
```



Proxy method to [**setResult()**](classendstone_1_1InventoryInteractEvent.md#function-setresult) for the [**Cancellable**](classendstone_1_1Cancellable.md) interface. [**setResult()**](classendstone_1_1InventoryInteractEvent.md#function-setresult) is preferred, as it allows you to specify the result beyond `EventResult::Deny` and `EventResult::Allow`.




**Parameters:**


* `cancel` result becomes `EventResult::Deny` if `true`, `EventResult::Allow` if `false` 




        
Implements [*endstone::Cancellable::setCancelled*](classendstone_1_1Cancellable.md#function-setcancelled)


<hr>



### function setResult 

```C++
inline void endstone::InventoryInteractEvent::setResult (
    EventResult result
) 
```



Sets the result of this event. This will change whether this event is considered cancelled.




**Parameters:**


* `result` the new result for this event 



**See also:** [**isCancelled()**](classendstone_1_1InventoryInteractEvent.md#function-iscancelled) 



        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/inventory/inventory_interact_event.h`

