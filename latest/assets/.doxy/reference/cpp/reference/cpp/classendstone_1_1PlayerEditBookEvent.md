

# Class endstone::PlayerEditBookEvent



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**PlayerEditBookEvent**](classendstone_1_1PlayerEditBookEvent.md)



_Called when a player edits or signs a book and quill item. If the event is cancelled, no changes are made to the_ [_**BookMeta**_](classendstone_1_1BookMeta.md) _._

* `#include <endstone/event/player/player_edit_book_event.h>`



Inherits the following classes: [endstone::Cancellable](classendstone_1_1Cancellable.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ENDSTONE\_EVENT**](#function-endstone_event) (PlayerEditBookEvent) <br> |
|   | [**PlayerEditBookEvent**](#function-playereditbookevent) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; & player, int slot, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BookMeta**](classendstone_1_1BookMeta.md) &gt; & previous\_book\_meta, const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BookMeta**](classendstone_1_1BookMeta.md) &gt; & new\_book\_meta, bool signing) <br> |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BookMeta**](classendstone_1_1BookMeta.md) &gt; | [**getNewBookMeta**](#function-getnewbookmeta) () const<br>_Gets the book meta that the player is attempting to add to the book._  |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BookMeta**](classendstone_1_1BookMeta.md) &gt; | [**getPreviousBookMeta**](#function-getpreviousbookmeta) () const<br>_Gets the book meta currently on the book._  |
|  int | [**getSlot**](#function-getslot) () const<br>_Gets the inventory slot number for the book item that triggered this event._  |
|  bool | [**isSigning**](#function-issigning) () const<br>_Gets whether the book is being signed._  |
|  void | [**setNewBookMeta**](#function-setnewbookmeta) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**BookMeta**](classendstone_1_1BookMeta.md) &gt; & new\_book\_meta) <br>_Sets the book meta that will actually be added to the book._  |
|  void | [**setSigning**](#function-setsigning) (bool signing) <br>_Sets whether the book is being signed._  |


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
endstone::PlayerEditBookEvent::ENDSTONE_EVENT (
    PlayerEditBookEvent
) 
```




<hr>



### function PlayerEditBookEvent 

```C++
inline endstone::PlayerEditBookEvent::PlayerEditBookEvent (
    const NotNull < Player > & player,
    int slot,
    const NotNull < BookMeta > & previous_book_meta,
    const NotNull < BookMeta > & new_book_meta,
    bool signing
) 
```




<hr>



### function getNewBookMeta 

_Gets the book meta that the player is attempting to add to the book._ 
```C++
inline NotNull < BookMeta > endstone::PlayerEditBookEvent::getNewBookMeta () const
```





**Note:**

This is a copy of the proposed new book meta. Use [**setNewBookMeta()**](classendstone_1_1PlayerEditBookEvent.md#function-setnewbookmeta) to change what will actually be added to the book.




**Returns:**

the book meta that the player is attempting to add 





        

<hr>



### function getPreviousBookMeta 

_Gets the book meta currently on the book._ 
```C++
inline NotNull < BookMeta > endstone::PlayerEditBookEvent::getPreviousBookMeta () const
```





**Note:**

This is a copy of the book meta. You cannot use this object to change the existing book meta.




**Returns:**

the book meta currently on the book 





        

<hr>



### function getSlot 

_Gets the inventory slot number for the book item that triggered this event._ 
```C++
inline int endstone::PlayerEditBookEvent::getSlot () const
```



This is a slot number in the player's inventory, where 0-8 is the hotbar.




**Returns:**

the inventory slot number that the book item occupies 





        

<hr>



### function isSigning 

_Gets whether the book is being signed._ 
```C++
inline bool endstone::PlayerEditBookEvent::isSigning () const
```



If a book is signed the item type changes from `minecraft:writable_book` to `minecraft:written_book`.




**Returns:**

true if the book is being signed 





        

<hr>



### function setNewBookMeta 

_Sets the book meta that will actually be added to the book._ 
```C++
inline void endstone::PlayerEditBookEvent::setNewBookMeta (
    const NotNull < BookMeta > & new_book_meta
) 
```





**Parameters:**


* `new_book_meta` new book meta 




        

<hr>



### function setSigning 

_Sets whether the book is being signed._ 
```C++
inline void endstone::PlayerEditBookEvent::setSigning (
    bool signing
) 
```



If a book is signed the item type changes from `minecraft:writable_book` to `minecraft:written_book`.




**Parameters:**


* `signing` whether the book is being signed 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/player/player_edit_book_event.h`

