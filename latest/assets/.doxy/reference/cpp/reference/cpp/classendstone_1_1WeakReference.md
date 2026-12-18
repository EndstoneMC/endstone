

# Class endstone::WeakReference

**template &lt;class T&gt;**



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**WeakReference**](classendstone_1_1WeakReference.md)



_Weak reference to an object, which does not prevent the object from being destroyed._ [More...](#detailed-description)

* `#include <endstone/util/pointers.h>`

















## Public Types

| Type | Name |
| ---: | :--- |
| typedef T | [**element\_type**](#typedef-element_type)  <br> |




















## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**WeakReference**](#function-weakreference-16) () = delete<br> |
|   | [**WeakReference**](#function-weakreference-26) (U & obj) <br> |
|   | [**WeakReference**](#function-weakreference-36) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; U &gt; & other) <br> |
|   | [**WeakReference**](#function-weakreference-46) (const [**Nullable**](classendstone_1_1Nullable.md)&lt; U &gt; & other) <br> |
|   | [**WeakReference**](#function-weakreference-56) (const WeakReference & other) = default<br> |
|   | [**WeakReference**](#function-weakreference-66) (std::nullptr\_t) = delete<br> |
|  bool | [**expired**](#function-expired) () noexcept const<br> |
|  [**Nullable**](classendstone_1_1Nullable.md)&lt; T &gt; | [**get**](#function-get) () noexcept const<br> |
|  WeakReference & | [**operator=**](#function-operator) (const WeakReference & other) = default<br> |
|  WeakReference & | [**operator=**](#function-operator_1) (std::nullptr\_t) = delete<br> |




























## Detailed Description


A [**WeakReference**](classendstone_1_1WeakReference.md) is never empty when it is created, and it does not share ownership of the object it refers to. 


    
## Public Types Documentation




### typedef element\_type 

```C++
using endstone::WeakReference< T >::element_type =  T;
```




<hr>
## Public Functions Documentation




### function WeakReference [1/6]

```C++
endstone::WeakReference::WeakReference () = delete
```




<hr>



### function WeakReference [2/6]

```C++
template<class U>
inline endstone::WeakReference::WeakReference (
    U & obj
) 
```



Refers to an [**Object**](classendstone_1_1Object.md) already owned by a std::shared\_ptr, without sharing its ownership.




**Parameters:**


* `obj` The object to refer to 



**Exception:**


* `std::bad_weak_ptr` if no std::shared\_ptr owns obj 




        

<hr>



### function WeakReference [3/6]

```C++
template<class U>
inline endstone::WeakReference::WeakReference (
    const NotNull < U > & other
) 
```



Refers to the object of a [**NotNull**](classendstone_1_1NotNull.md) of a convertible type. 


        

<hr>



### function WeakReference [4/6]

```C++
template<class U>
inline explicit endstone::WeakReference::WeakReference (
    const Nullable < U > & other
) 
```



Explicit conversion from a [**Nullable**](classendstone_1_1Nullable.md) the caller knows holds a value. 


        

<hr>



### function WeakReference [5/6]

```C++
endstone::WeakReference::WeakReference (
    const WeakReference & other
) = default
```




<hr>



### function WeakReference [6/6]

```C++
endstone::WeakReference::WeakReference (
    std::nullptr_t
) = delete
```




<hr>



### function expired 

```C++
inline bool endstone::WeakReference::expired () noexcept const
```



Tells whether the referent has been destroyed.




**Returns:**

true if [**get()**](classendstone_1_1WeakReference.md#function-get) returns an empty handle 





        

<hr>



### function get 

```C++
inline Nullable < T > endstone::WeakReference::get () noexcept const
```



Returns this reference object's referent. If this reference object has been cleared, this method returns an empty handle.




**Returns:**

The referent, or an empty handle if it has been destroyed 





        

<hr>



### function operator= 

```C++
WeakReference & endstone::WeakReference::operator= (
    const WeakReference & other
) = default
```




<hr>



### function operator= 

```C++
WeakReference & endstone::WeakReference::operator= (
    std::nullptr_t
) = delete
```




<hr>## Friends Documentation





### friend owner\_less 

```C++
template<class>
struct endstone::WeakReference::owner_less (
    std::owner_less
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/util/pointers.h`

