

# Class endstone::ClassInfo



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ClassInfo**](classendstone_1_1ClassInfo.md)



[More...](#detailed-description)

* `#include <endstone/object.h>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ClassInfo**](#function-classinfo) (const std::type\_info & info) noexcept<br> |
|  const std::type\_info & | [**info**](#function-info) () noexcept const<br> |
|  const char \* | [**name**](#function-name) () noexcept const<br> |
|  bool | [**operator==**](#function-operator) (const ClassInfo & other) noexcept const<br> |




























## Detailed Description


A type identity that stays comparable across shared library boundaries.


libc++ compares `std::type_info` by address, and a type named from more than one shared library has one typeinfo per module once those modules are built with hidden visibility, as endstone and its plugins are. Comparing the mangled name instead lets a type named in a plugin match the same type named in the runtime. 


    
## Public Functions Documentation




### function ClassInfo 

```C++
inline endstone::ClassInfo::ClassInfo (
    const std::type_info & info
) noexcept
```




<hr>



### function info 

```C++
inline const std::type_info & endstone::ClassInfo::info () noexcept const
```



The underlying `std::type_info`. 


        

<hr>



### function name 

```C++
inline const char * endstone::ClassInfo::name () noexcept const
```



The mangled name of the type. 


        

<hr>



### function operator== 

```C++
inline bool endstone::ClassInfo::operator== (
    const ClassInfo & other
) noexcept const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/object.h`

