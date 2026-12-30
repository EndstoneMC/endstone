

# Class endstone::InventoryEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**InventoryEvent**](classendstone_1_1InventoryEvent.md)



[More...](#detailed-description)

* `#include <endstone/event/inventory/inventory_event.h>`



Inherits the following classes: [endstone::Event](classendstone_1_1Event.md)


Inherited by the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)




















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**InventoryEvent**](#function-inventoryevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Inventory**](classendstone_1_1Inventory.md) &gt; & inventory) <br> |
|  const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Inventory**](classendstone_1_1Inventory.md) &gt; & | [**getInventory**](#function-getinventory) () const<br> |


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






















































## Detailed Description


Represents a player related inventory event. 


    
## Public Functions Documentation




### function InventoryEvent 

```C++
inline explicit endstone::InventoryEvent::InventoryEvent (
    const NotNull < Inventory > & inventory
) 
```




<hr>



### function getInventory 

```C++
inline const NotNull < Inventory > & endstone::InventoryEvent::getInventory () const
```



Gets the primary [**Inventory**](classendstone_1_1Inventory.md) involved in this transaction.




**Returns:**

The primary inventory. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/inventory/inventory_event.h`

