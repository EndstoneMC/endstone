

# Class endstone::Registry

**template &lt;typename T&gt;**



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Registry**](classendstone_1_1Registry.md)



_Abstract registry interface for objects with identifiers._ [More...](#detailed-description)

* `#include <endstone/registry.h>`



Inherits the following classes: [endstone::IRegistry](classendstone_1_1IRegistry.md)












## Classes

| Type | Name |
| ---: | :--- |
| class | [**Type**](classendstone_1_1Registry_1_1Type.md) <br>_CRTP base for registry-backed types identified by an_ [_**Identifier**_](classendstone_1_1Identifier.md) _._ |










































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual void | [**forEach**](#function-foreach) (std::function&lt; bool(const T &)&gt; func) const = 0<br>_Apply a function to each stored element._  |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; T &gt; | [**get**](#function-get) ([**Identifier**](classendstone_1_1Identifier.md)&lt; T &gt; id) noexcept const = 0<br>_Get the object by its identifier._  |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; T &gt; | [**getOrThrow**](#function-getorthrow) ([**Identifier**](classendstone_1_1Identifier.md)&lt; T &gt; id) const<br>_Get the object by its identifier or throw if missing._  |


## Public Functions inherited from endstone::IRegistry

See [endstone::IRegistry](classendstone_1_1IRegistry.md)

| Type | Name |
| ---: | :--- |
| virtual  | [**~IRegistry**](classendstone_1_1IRegistry.md#function-iregistry) () = default<br> |






















































## Detailed Description


Provides lookup by identifier (nullable or exception-throwing) and iteration.




**Template parameters:**


* `T` Must implement getId(). 




    
## Public Functions Documentation




### function forEach 

_Apply a function to each stored element._ 
```C++
virtual void endstone::Registry::forEach (
    std::function< bool(const T &)> func
) const = 0
```



Iterates over all stored elements and applies the provided function to them. The iteration continues until the function returns false or all elements have been processed.




**Parameters:**


* `func` A callable object taking a const reference to an element and returning a boolean. Returning false stops the iteration. 




        

<hr>



### function get 

_Get the object by its identifier._ 
```C++
virtual Nullable < T > endstone::Registry::get (
    Identifier < T > id
) noexcept const = 0
```





**Parameters:**


* `id` [**Identifier**](classendstone_1_1Identifier.md) to look up. 



**Returns:**

The object, or an empty handle if it does not exist. 





        

<hr>



### function getOrThrow 

_Get the object by its identifier or throw if missing._ 
```C++
inline virtual NotNull < T > endstone::Registry::getOrThrow (
    Identifier < T > id
) const
```





**Parameters:**


* `id` identifier of the object to retrieve. 



**Returns:**

The object with the given identifier. 




**Exception:**


* `std::out_of_range` if no object with the given identifier exists. 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/registry.h`

