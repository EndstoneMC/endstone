

# Class endstone::Level



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Level**](classendstone_1_1Level.md)



_Represents a level, which may contain actors, chunks and blocks._ 

* `#include <endstone/level/level.h>`



Inherits the following classes: [endstone::Object](classendstone_1_1Object.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual std::vector&lt; NotNull&lt; [**Actor**](classendstone_1_1Actor.md) &gt; &gt; | [**getActors**](#function-getactors) () const = 0<br>_Get a list of all actors in this level._  |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
| virtual Nullable&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; | [**getDimension**](#function-getdimension) (std::string name) const = 0<br>_Gets the dimension with the given name._  |
| virtual std::vector&lt; NotNull&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; &gt; | [**getDimensions**](#function-getdimensions) () const = 0<br>_Gets a list of all dimensions within this level._  |
| virtual std::string | [**getName**](#function-getname) () const = 0<br>_Gets the unique name of this level._  |
| virtual std::int64\_t | [**getSeed**](#function-getseed) () const = 0<br>_Gets the Seed for this level._  |
| virtual int | [**getTime**](#function-gettime) () const = 0<br>_Gets the relative in-game time of this level._  |
| virtual bool | [**isInstanceOf**](#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |
| virtual void | [**setTime**](#function-settime) (int time) = 0<br>_Sets the relative in-game time on the server._  |
| virtual  | [**~Level**](#function-level) () = default<br> |


## Public Functions inherited from endstone::Object

See [endstone::Object](classendstone_1_1Object.md)

| Type | Name |
| ---: | :--- |
|  T \* | [**as**](classendstone_1_1Object.md#function-as-12) () <br> |
|  const T \* | [**as**](classendstone_1_1Object.md#function-as-22) () const<br> |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](classendstone_1_1Object.md#function-getclassinfo) () const = 0<br> |
|  bool | [**is**](classendstone_1_1Object.md#function-is) () const<br> |
| virtual bool | [**isInstanceOf**](classendstone_1_1Object.md#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) const = 0<br> |
| virtual  | [**~Object**](classendstone_1_1Object.md#function-object) () = default<br> |






















































## Public Functions Documentation




### function getActors 

_Get a list of all actors in this level._ 
```C++
virtual std::vector< NotNull< Actor > > endstone::Level::getActors () const = 0
```





**Returns:**

A List of all actors currently residing in this level 





        

<hr>



### function getClassInfo 

```C++
inline virtual ClassInfo endstone::Level::getClassInfo () override const
```



Implements [*endstone::Object::getClassInfo*](classendstone_1_1Object.md#function-getclassinfo)


<hr>



### function getDimension 

_Gets the dimension with the given name._ 
```C++
virtual Nullable< Dimension > endstone::Level::getDimension (
    std::string name
) const = 0
```





**Parameters:**


* `name` the name of the dimension to retrieve. For example, "overworld", "nether" or "the\_end".



**Returns:**

The [**Dimension**](classendstone_1_1Dimension.md) with the given name, or an empty handle if none exists 





        

<hr>



### function getDimensions 

_Gets a list of all dimensions within this level._ 
```C++
virtual std::vector< NotNull< Dimension > > endstone::Level::getDimensions () const = 0
```





**Returns:**

a list of dimensions 





        

<hr>



### function getName 

_Gets the unique name of this level._ 
```C++
virtual std::string endstone::Level::getName () const = 0
```





**Returns:**

Name of this level 





        

<hr>



### function getSeed 

_Gets the Seed for this level._ 
```C++
virtual std::int64_t endstone::Level::getSeed () const = 0
```





**Returns:**

This level's Seed 





        

<hr>



### function getTime 

_Gets the relative in-game time of this level._ 
```C++
virtual int endstone::Level::getTime () const = 0
```





**Returns:**

The current relative time 





        

<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::Level::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::Object::isInstanceOf*](classendstone_1_1Object.md#function-isinstanceof)


<hr>



### function setTime 

_Sets the relative in-game time on the server._ 
```C++
virtual void endstone::Level::setTime (
    int time
) = 0
```





**Parameters:**


* `time` The new relative time to set the in-game time to 




        

<hr>



### function ~Level 

```C++
virtual endstone::Level::~Level () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/level/level.h`

