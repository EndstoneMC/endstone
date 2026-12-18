

# Class endstone::NotNull

**template &lt;class T&gt;**



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**NotNull**](classendstone_1_1NotNull.md)






















## Public Types

| Type | Name |
| ---: | :--- |
| typedef T | [**element\_type**](#typedef-element_type)  <br> |
| typedef std::shared\_ptr&lt; T &gt; | [**pointer\_type**](#typedef-pointer_type)  <br> |




















## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**NotNull**](#function-notnull-18) () = delete<br> |
|   | [**NotNull**](#function-notnull-28) (std::shared\_ptr&lt; T &gt; ptr) <br> |
|   | [**NotNull**](#function-notnull-38) (U & obj) <br> |
|   | [**NotNull**](#function-notnull-48) (const NotNull & other) = default<br> |
|   | [**NotNull**](#function-notnull-58) (std::shared\_ptr&lt; U &gt; ptr) <br> |
|   | [**NotNull**](#function-notnull-68) (const NotNull&lt; U &gt; & other) <br> |
|   | [**NotNull**](#function-notnull-78) (const [**Nullable**](classendstone_1_1Nullable.md)&lt; T &gt; & other) <br> |
|   | [**NotNull**](#function-notnull-88) (std::nullptr\_t) = delete<br> |
|  [**Nullable**](classendstone_1_1Nullable.md)&lt; U &gt; | [**as**](#function-as) () const<br> |
|  NotNull&lt; U &gt; | [**cast**](#function-cast) () const<br> |
|  const pointer\_type & | [**get**](#function-get) () noexcept const<br> |
|  bool | [**is**](#function-is) () const<br> |
|  T & | [**operator\***](#function-operator) () const<br> |
|  NotNull & | [**operator++**](#function-operator_1) () = delete<br> |
|  NotNull | [**operator++**](#function-operator_2) (int) = delete<br> |
|  NotNull & | [**operator+=**](#function-operator_3) (std::ptrdiff\_t) = delete<br> |
|  NotNull & | [**operator--**](#function-operator-) () = delete<br> |
|  NotNull | [**operator--**](#function-operator-_1) (int) = delete<br> |
|  NotNull & | [**operator-=**](#function-operator-) (std::ptrdiff\_t) = delete<br> |
|  T \* | [**operator-&gt;**](#function-operator-_1) () const<br> |
|  NotNull & | [**operator=**](#function-operator_4) (const NotNull & other) = default<br> |
|  NotNull & | [**operator=**](#function-operator_5) (std::nullptr\_t) = delete<br> |
|  bool | [**operator==**](#function-operator_6) (std::nullptr\_t) noexcept const<br> |
|  void | [**operator[]**](#function-operator_7) (std::ptrdiff\_t) const<br> |
|  void | [**swap**](#function-swap) (NotNull & other) noexcept<br> |




























## Public Types Documentation




### typedef element\_type 

```C++
using endstone::NotNull< T >::element_type =  T;
```




<hr>



### typedef pointer\_type 

```C++
using endstone::NotNull< T >::pointer_type =  std::shared_ptr<T>;
```




<hr>
## Public Functions Documentation




### function NotNull [1/8]

```C++
endstone::NotNull::NotNull () = delete
```




<hr>



### function NotNull [2/8]

```C++
inline endstone::NotNull::NotNull (
    std::shared_ptr< T > ptr
) 
```




<hr>



### function NotNull [3/8]

```C++
template<class U>
inline endstone::NotNull::NotNull (
    U & obj
) 
```



Shares ownership of an [**Object**](classendstone_1_1Object.md) already owned by a std::shared\_ptr.




**Parameters:**


* `obj` The object to share 



**Exception:**


* `std::bad_weak_ptr` if no std::shared\_ptr owns obj 




        

<hr>



### function NotNull [4/8]

```C++
endstone::NotNull::NotNull (
    const NotNull & other
) = default
```




<hr>



### function NotNull [5/8]

```C++
template<class U>
inline endstone::NotNull::NotNull (
    std::shared_ptr< U > ptr
) 
```



Covariant conversion from a shared\_ptr of a convertible type. 


        

<hr>



### function NotNull [6/8]

```C++
template<class U>
inline endstone::NotNull::NotNull (
    const NotNull< U > & other
) 
```



Covariant conversion from a [**NotNull**](classendstone_1_1NotNull.md) of a convertible type. 


        

<hr>



### function NotNull [7/8]

```C++
explicit endstone::NotNull::NotNull (
    const Nullable < T > & other
) 
```



Explicit conversion from a [**Nullable**](classendstone_1_1Nullable.md) the caller knows holds a value. 


        

<hr>



### function NotNull [8/8]

```C++
endstone::NotNull::NotNull (
    std::nullptr_t
) = delete
```




<hr>



### function as 

```C++
template<class U>
inline Nullable < U > endstone::NotNull::as () const
```



Attempts to narrow the pointee to the given type U, keeping the shared ownership.


Returns a null [**Nullable**](classendstone_1_1Nullable.md) if the pointee is not an instance of U (or a subclass of U).




**Template parameters:**


* `U` Target type to narrow to (must derive from [**Object**](classendstone_1_1Object.md)) 



**Returns:**

A [**Nullable**](classendstone_1_1Nullable.md) holding this as U, or a null [**Nullable**](classendstone_1_1Nullable.md) if the narrowing is invalid 





        

<hr>



### function cast 

```C++
template<class U>
inline NotNull< U > endstone::NotNull::cast () const
```




<hr>



### function get 

```C++
inline const pointer_type & endstone::NotNull::get () noexcept const
```




<hr>



### function is 

```C++
template<class U>
inline bool endstone::NotNull::is () const
```



Checks if the pointee is an instance of the given type U (or a subclass of U).




**Template parameters:**


* `U` Type to check against (must derive from [**Object**](classendstone_1_1Object.md)) 



**Returns:**

`true` if the pointee is an instance of U 





        

<hr>



### function operator\* 

```C++
inline T & endstone::NotNull::operator* () const
```




<hr>



### function operator++ 

```C++
NotNull & endstone::NotNull::operator++ () = delete
```




<hr>



### function operator++ 

```C++
NotNull endstone::NotNull::operator++ (
    int
) = delete
```




<hr>



### function operator+= 

```C++
NotNull & endstone::NotNull::operator+= (
    std::ptrdiff_t
) = delete
```




<hr>



### function operator-- 

```C++
NotNull & endstone::NotNull::operator-- () = delete
```




<hr>



### function operator-- 

```C++
NotNull endstone::NotNull::operator-- (
    int
) = delete
```




<hr>



### function operator-= 

```C++
NotNull & endstone::NotNull::operator-= (
    std::ptrdiff_t
) = delete
```




<hr>



### function operator-&gt; 

```C++
inline T * endstone::NotNull::operator-> () const
```




<hr>



### function operator= 

```C++
NotNull & endstone::NotNull::operator= (
    const NotNull & other
) = default
```




<hr>



### function operator= 

```C++
NotNull & endstone::NotNull::operator= (
    std::nullptr_t
) = delete
```




<hr>



### function operator== 

```C++
inline bool endstone::NotNull::operator== (
    std::nullptr_t
) noexcept const
```




<hr>



### function operator[] 

```C++
void endstone::NotNull::operator[] (
    std::ptrdiff_t
) const
```




<hr>



### function swap 

```C++
inline void endstone::NotNull::swap (
    NotNull & other
) noexcept
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/util/pointers.h`

