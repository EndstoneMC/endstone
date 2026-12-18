

# Class endstone::HandlerList



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**HandlerList**](classendstone_1_1HandlerList.md)



_A list of event handlers. Should be instantiated on a per-event basis._ 

* `#include <endstone/event/handler_list.h>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**HandlerList**](#function-handlerlist) (std::string event) <br> |
|  void | [**bake**](#function-bake) () const<br> |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; const std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; &gt; &gt; | [**getRegisteredListeners**](#function-getregisteredlisteners) () const<br> |
|  bool | [**hasListeners**](#function-haslisteners) () const<br> |
|  void | [**registerAll**](#function-registerall) (const std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; &gt; & handlers) <br> |
|  bool | [**registerHandler**](#function-registerhandler) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; & handler) <br> |
|  std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; &gt; | [**unregister**](#function-unregister-12) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; & handler) <br> |
|  std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; &gt; | [**unregister**](#function-unregister-22) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Plugin**](classendstone_1_1Plugin.md) &gt; & plugin) <br> |




























## Public Functions Documentation




### function HandlerList 

```C++
inline explicit endstone::HandlerList::HandlerList (
    std::string event
) 
```



Create a new handler list and initialize using [**EventPriority**](namespaceendstone.md#enum-eventpriority).




**Parameters:**


* `event` the event this list handles 




        

<hr>



### function bake 

```C++
inline void endstone::HandlerList::bake () const
```



Bake the handler slots to the handler array - does nothing if not necessary 


        

<hr>



### function getRegisteredListeners 

```C++
inline NotNull < const std::vector< NotNull < EventHandler > > > endstone::HandlerList::getRegisteredListeners () const
```



Get the baked registered handlers associated with this handler list




**Returns:**

the array of registered handlers 





        

<hr>



### function hasListeners 

```C++
inline bool endstone::HandlerList::hasListeners () const
```



Check whether this handler list has any handlers




**Returns:**

whether this handler list has any handlers 





        

<hr>



### function registerAll 

```C++
inline void endstone::HandlerList::registerAll (
    const std::vector< NotNull < EventHandler > > & handlers
) 
```



Register a collection of new handlers in this handler list




**Parameters:**


* `handlers` handlers to register 




        

<hr>



### function registerHandler 

```C++
inline bool endstone::HandlerList::registerHandler (
    const NotNull < EventHandler > & handler
) 
```



Register a new handler in this handler list




**Parameters:**


* `handler` handler to register 



**Returns:**

whether the handler was registered, false if it handles a different event 





        

<hr>



### function unregister [1/2]

```C++
inline std::vector< NotNull < EventHandler > > endstone::HandlerList::unregister (
    const NotNull < EventHandler > & handler
) 
```



Remove a handler from a specific order slot




**Parameters:**


* `handler` handler to remove 



**Returns:**

the handlers this list no longer holds, for the caller to release once it holds no lock 





        

<hr>



### function unregister [2/2]

```C++
inline std::vector< NotNull < EventHandler > > endstone::HandlerList::unregister (
    const NotNull < Plugin > & plugin
) 
```



Remove a specific plugin's handlers from this handler list




**Parameters:**


* `plugin` plugin to remove 



**Returns:**

the handlers this list no longer holds, for the caller to release once it holds no lock 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/handler_list.h`

