

# Class endstone::Object



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Object**](classendstone_1_1Object.md)



[More...](#detailed-description)

* `#include <endstone/object.h>`



Inherits the following classes: std::enable_shared_from_this< Object >


Inherited by the following classes: [endstone::Command](classendstone_1_1Command.md),  [endstone::ItemMeta](classendstone_1_1ItemMeta.md),  [endstone::Level](classendstone_1_1Level.md),  [endstone::MapView](classendstone_1_1MapView.md),  [endstone::Permissible](classendstone_1_1Permissible.md),  [endstone::Permission](classendstone_1_1Permission.md),  [endstone::PermissionAttachment](classendstone_1_1PermissionAttachment.md),  [endstone::Plugin](classendstone_1_1Plugin.md),  [endstone::Recipe](classendstone_1_1Recipe.md),  [endstone::RecipeChoice](classendstone_1_1RecipeChoice.md),  [endstone::Scoreboard](classendstone_1_1Scoreboard.md)
































## Public Functions

| Type | Name |
| ---: | :--- |
|  T \* | [**as**](#function-as-12) () <br> |
|  const T \* | [**as**](#function-as-22) () const<br> |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () const = 0<br> |
|  bool | [**is**](#function-is) () const<br> |
| virtual bool | [**isInstanceOf**](#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) const = 0<br> |
| virtual  | [**~Object**](#function-object) () = default<br> |




























## Detailed Description


Base class of types whose instances are shared through std::shared\_ptr.


All endstone types that support runtime type narrowing (e.g., [**Permissible**](classendstone_1_1Permissible.md), [**ItemMeta**](classendstone_1_1ItemMeta.md)) inherit from [**Object**](classendstone_1_1Object.md). Subclasses implement getClassInfo() and isInstanceOf(), and the type hierarchy is registered with entt::meta at startup. 


    
## Public Functions Documentation




### function as [1/2]

```C++
template<typename T>
inline T * endstone::Object::as () 
```



Attempts to cast this object to the given type T.


Returns nullptr if this object is not an instance of T (or a subclass of T).




**Template parameters:**


* `T` Target type to cast to (must derive from [**Object**](classendstone_1_1Object.md)) 



**Returns:**

Pointer to this as T, or nullptr if the cast is invalid 





        

<hr>



### function as [2/2]

```C++
template<typename T>
inline const T * endstone::Object::as () const
```



Attempts to cast this object to the given type T.


Returns nullptr if this object is not an instance of T (or a subclass of T).




**Template parameters:**


* `T` Target type to cast to (must derive from [**Object**](classendstone_1_1Object.md)) 



**Returns:**

Pointer to this as T, or nullptr if the cast is invalid    





        

<hr>



### function getClassInfo 

```C++
virtual ClassInfo endstone::Object::getClassInfo () const = 0
```




<hr>



### function is 

```C++
template<typename T>
inline bool endstone::Object::is () const
```



Checks if this object is an instance of the given type T (or a subclass of T).




**Template parameters:**


* `T` Type to check against (must derive from [**Object**](classendstone_1_1Object.md)) 



**Returns:**

`true` if this object is an instance of T 





        

<hr>



### function isInstanceOf 

```C++
virtual bool endstone::Object::isInstanceOf (
    ClassInfo target
) const = 0
```




<hr>



### function ~Object 

```C++
virtual endstone::Object::~Object () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/object.h`

