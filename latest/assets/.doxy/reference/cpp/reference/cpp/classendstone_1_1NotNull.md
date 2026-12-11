

# Class endstone::NotNull

**template &lt;class T&gt;**



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**NotNull**](classendstone_1_1NotNull.md)






















## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::shared\_ptr&lt; T &gt; | [**pointer\_type**](#typedef-pointer_type)  <br> |




















## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**NotNull**](#function-notnull-15) () = delete<br> |
|   | [**NotNull**](#function-notnull-25) (std::shared\_ptr&lt; T &gt; ptr) <br> |
|   | [**NotNull**](#function-notnull-35) (U & obj) <br> |
|   | [**NotNull**](#function-notnull-45) (const NotNull & other) = default<br> |
|   | [**NotNull**](#function-notnull-55) (std::nullptr\_t) = delete<br> |
|  const pointer\_type & | [**get**](#function-get) () noexcept const<br> |
|  T & | [**operator\***](#function-operator) () noexcept const<br> |
|  NotNull & | [**operator++**](#function-operator_1) () = delete<br> |
|  NotNull | [**operator++**](#function-operator_2) (int) = delete<br> |
|  NotNull & | [**operator+=**](#function-operator_3) (std::ptrdiff\_t) = delete<br> |
|  NotNull & | [**operator--**](#function-operator-) () = delete<br> |
|  NotNull | [**operator--**](#function-operator-_1) (int) = delete<br> |
|  NotNull & | [**operator-=**](#function-operator-) (std::ptrdiff\_t) = delete<br> |
|  T \* | [**operator-&gt;**](#function-operator-_1) () noexcept const<br> |
|  NotNull & | [**operator=**](#function-operator_4) (const NotNull & other) = default<br> |
|  NotNull & | [**operator=**](#function-operator_5) (std::nullptr\_t) = delete<br> |
|  void | [**operator[]**](#function-operator_6) (std::ptrdiff\_t) const<br> |
|  void | [**swap**](#function-swap) (NotNull & other) noexcept<br> |




























## Public Types Documentation




### typedef pointer\_type 

```C++
using endstone::NotNull< T >::pointer_type =  std::shared_ptr<T>;
```




<hr>
## Public Functions Documentation




### function NotNull [1/5]

```C++
endstone::NotNull::NotNull () = delete
```




<hr>



### function NotNull [2/5]

```C++
inline endstone::NotNull::NotNull (
    std::shared_ptr< T > ptr
) 
```




<hr>



### function NotNull [3/5]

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



### function NotNull [4/5]

```C++
endstone::NotNull::NotNull (
    const NotNull & other
) = default
```




<hr>



### function NotNull [5/5]

```C++
endstone::NotNull::NotNull (
    std::nullptr_t
) = delete
```




<hr>



### function get 

```C++
inline const pointer_type & endstone::NotNull::get () noexcept const
```




<hr>



### function operator\* 

```C++
inline T & endstone::NotNull::operator* () noexcept const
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
inline T * endstone::NotNull::operator-> () noexcept const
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

