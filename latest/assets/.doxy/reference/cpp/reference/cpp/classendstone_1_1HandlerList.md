

# Class endstone::HandlerList



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**HandlerList**](classendstone_1_1HandlerList.md)



_A list of event handlers. Should be instantiated on a per-event basis._ 

* `#include <endstone/event/handler_list.h>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**HandlerList**](#function-handlerlist) (std::string event) <br> |
|  std::vector&lt; std::shared\_ptr&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; &gt; | [**getHandlers**](#function-gethandlers) () const<br> |
|  std::shared\_ptr&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; | [**registerHandler**](#function-registerhandler) (const std::shared\_ptr&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; & handler) <br> |
|  std::vector&lt; std::shared\_ptr&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; &gt; | [**unregister**](#function-unregister-12) (const [**EventHandler**](classendstone_1_1EventHandler.md) & handler) <br> |
|  std::vector&lt; std::shared\_ptr&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; &gt; | [**unregister**](#function-unregister-22) (const [**Plugin**](classendstone_1_1Plugin.md) & plugin) <br> |
























## Protected Functions

| Type | Name |
| ---: | :--- |
|  void | [**bake**](#function-bake) () const<br> |
|  void | [**dropBaked**](#function-dropbaked) (std::vector&lt; std::shared\_ptr&lt; [**EventHandler**](classendstone_1_1EventHandler.md) &gt; &gt; & removed) <br> |




## Public Functions Documentation




### function HandlerList 

```C++
inline explicit endstone::HandlerList::HandlerList (
    std::string event
) 
```




<hr>



### function getHandlers 

```C++
inline std::vector< std::shared_ptr< EventHandler > > endstone::HandlerList::getHandlers () const
```



Get the baked registered handlers associated with this handler list




**Returns:**

the array of registered handlers 





        

<hr>



### function registerHandler 

```C++
inline std::shared_ptr< EventHandler > endstone::HandlerList::registerHandler (
    const std::shared_ptr< EventHandler > & handler
) 
```



Register a new handler




**Parameters:**


* `handler` [**Event**](classendstone_1_1Event.md) handler to register 



**Returns:**

the registered handler, or nullptr if it handles a different event 





        

<hr>



### function unregister [1/2]

```C++
inline std::vector< std::shared_ptr< EventHandler > > endstone::HandlerList::unregister (
    const EventHandler & handler
) 
```



Remove a handler from a specific order slot




**Parameters:**


* `handler` [**Event**](classendstone_1_1Event.md) handler to remove 



**Returns:**

the handlers this list no longer holds, for the caller to release once it holds no lock 





        

<hr>



### function unregister [2/2]

```C++
inline std::vector< std::shared_ptr< EventHandler > > endstone::HandlerList::unregister (
    const Plugin & plugin
) 
```



Remove a specific plugin's handlers from this handler




**Parameters:**


* `plugin` [**Plugin**](classendstone_1_1Plugin.md) to remove 



**Returns:**

the handlers this list no longer holds, for the caller to release once it holds no lock 





        

<hr>
## Protected Functions Documentation




### function bake 

```C++
inline void endstone::HandlerList::bake () const
```




<hr>



### function dropBaked 

```C++
inline void endstone::HandlerList::dropBaked (
    std::vector< std::shared_ptr< EventHandler > > & removed
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/event/handler_list.h`

