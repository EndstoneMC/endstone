

# Class endstone::Nullable

**template &lt;class T&gt;**



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Nullable**](classendstone_1_1Nullable.md)






















## Public Types

| Type | Name |
| ---: | :--- |
| typedef T | [**element\_type**](#typedef-element_type)  <br> |
| typedef std::shared\_ptr&lt; T &gt; | [**pointer\_type**](#typedef-pointer_type)  <br> |




















## Public Functions

| Type | Name |
| ---: | :--- |
|  constexpr | [**Nullable**](#function-nullable-18) () noexcept<br> |
|  constexpr | [**Nullable**](#function-nullable-28) (std::nullptr\_t) noexcept<br> |
|   | [**Nullable**](#function-nullable-38) (std::shared\_ptr&lt; T &gt; ptr) <br> |
|   | [**Nullable**](#function-nullable-48) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; T &gt; & other) <br> |
|   | [**Nullable**](#function-nullable-58) (U & obj) <br> |
|   | [**Nullable**](#function-nullable-68) (std::shared\_ptr&lt; U &gt; ptr) <br> |
|   | [**Nullable**](#function-nullable-78) (const Nullable&lt; U &gt; & other) <br> |
|   | [**Nullable**](#function-nullable-88) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; U &gt; & other) <br> |
|  Nullable&lt; U &gt; | [**as**](#function-as) () const<br> |
|  Nullable&lt; U &gt; | [**cast**](#function-cast) () const<br> |
|  const pointer\_type & | [**get**](#function-get) () noexcept const<br> |
|  bool | [**is**](#function-is) () const<br> |
|   | [**operator bool**](#function-operator-bool) () noexcept const<br> |
|  T & | [**operator\***](#function-operator) () const<br> |
|  T \* | [**operator-&gt;**](#function-operator-) () const<br> |
|  bool | [**operator==**](#function-operator_1) (std::nullptr\_t) noexcept const<br> |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; T &gt; | [**value**](#function-value) () const<br> |




























## Public Types Documentation




### typedef element\_type 

```C++
using endstone::Nullable< T >::element_type =  T;
```




<hr>



### typedef pointer\_type 

```C++
using endstone::Nullable< T >::pointer_type =  std::shared_ptr<T>;
```




<hr>
## Public Functions Documentation




### function Nullable [1/8]

```C++
constexpr endstone::Nullable::Nullable () noexcept
```




<hr>



### function Nullable [2/8]

```C++
inline constexpr endstone::Nullable::Nullable (
    std::nullptr_t
) noexcept
```




<hr>



### function Nullable [3/8]

```C++
inline endstone::Nullable::Nullable (
    std::shared_ptr< T > ptr
) 
```




<hr>



### function Nullable [4/8]

```C++
inline endstone::Nullable::Nullable (
    const NotNull < T > & other
) 
```




<hr>



### function Nullable [5/8]

```C++
template<class U>
inline endstone::Nullable::Nullable (
    U & obj
) 
```



Shares ownership of an [**Object**](classendstone_1_1Object.md) already owned by a std::shared\_ptr.




**Parameters:**


* `obj` The object to share 



**Exception:**


* `std::bad_weak_ptr` if no std::shared\_ptr owns obj 




        

<hr>



### function Nullable [6/8]

```C++
template<class U>
inline endstone::Nullable::Nullable (
    std::shared_ptr< U > ptr
) 
```



Covariant conversion from a shared\_ptr of a convertible type. 


        

<hr>



### function Nullable [7/8]

```C++
template<class U>
inline endstone::Nullable::Nullable (
    const Nullable< U > & other
) 
```



Covariant conversion from a [**Nullable**](classendstone_1_1Nullable.md) of a convertible type. 


        

<hr>



### function Nullable [8/8]

```C++
template<class U>
inline endstone::Nullable::Nullable (
    const NotNull < U > & other
) 
```



Covariant conversion from a [**NotNull**](classendstone_1_1NotNull.md) of a convertible type. 


        

<hr>



### function as 

```C++
template<class U>
inline Nullable< U > endstone::Nullable::as () const
```



Attempts to narrow the pointee to the given type U, keeping the shared ownership.


Returns a null [**Nullable**](classendstone_1_1Nullable.md) if this is null, or if the pointee is not an instance of U (or a subclass of U).




**Template parameters:**


* `U` Target type to narrow to (must derive from [**Object**](classendstone_1_1Object.md)) 



**Returns:**

A [**Nullable**](classendstone_1_1Nullable.md) holding this as U, or a null [**Nullable**](classendstone_1_1Nullable.md) if the narrowing is invalid 





        

<hr>



### function cast 

```C++
template<class U>
inline Nullable< U > endstone::Nullable::cast () const
```




<hr>



### function get 

```C++
inline const pointer_type & endstone::Nullable::get () noexcept const
```




<hr>



### function is 

```C++
template<class U>
inline bool endstone::Nullable::is () const
```



Checks if the pointee is an instance of the given type U (or a subclass of U).




**Template parameters:**


* `U` Type to check against (must derive from [**Object**](classendstone_1_1Object.md)) 



**Returns:**

`true` if a value is held and the pointee is an instance of U 





        

<hr>



### function operator bool 

```C++
inline explicit endstone::Nullable::operator bool () noexcept const
```




<hr>



### function operator\* 

```C++
inline T & endstone::Nullable::operator* () const
```




<hr>



### function operator-&gt; 

```C++
inline T * endstone::Nullable::operator-> () const
```




<hr>



### function operator== 

```C++
inline bool endstone::Nullable::operator== (
    std::nullptr_t
) noexcept const
```




<hr>



### function value 

```C++
inline NotNull < T > endstone::Nullable::value () const
```



Returns the contained value as a [**NotNull**](classendstone_1_1NotNull.md), throwing `std::runtime_error` if this is null. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/util/pointers.h`

