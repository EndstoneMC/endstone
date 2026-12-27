

# Class endstone::Dimension



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Dimension**](classendstone_1_1Dimension.md)



_Represents a dimension within a_ [_**Level**_](classendstone_1_1Level.md) _._

* `#include <endstone/level/dimension.h>`

















## Public Types

| Type | Name |
| ---: | :--- |
| enum  | [**Type**](#enum-type)  <br>_Represents various dimension types._  |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  const auto | [**Nether**](#variable-nether)   = `DimensionId::minecraft("nether")`<br>_The nether dimension._  |
|  const auto | [**Overworld**](#variable-overworld)   = `DimensionId::minecraft("overworld")`<br>_The overworld dimension._  |
|  const auto | [**TheEnd**](#variable-theend)   = `DimensionId::minecraft("the\_end")`<br>_The end dimension._  |














## Public Functions

| Type | Name |
| ---: | :--- |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Item**](classendstone_1_1Item.md) &gt; | [**dropItem**](#function-dropitem) ([**Location**](classendstone_1_1Location.md) location, const [**ItemStack**](classendstone_1_1ItemStack.md) & item) = 0<br>_Drops an item at the specified_ [_**Location**_](classendstone_1_1Location.md) _._ |
| virtual std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; &gt; | [**getActors**](#function-getactors) () const = 0<br>_Get a list of all actors in this dimension._  |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; | [**getBlockAt**](#function-getblockat-12) (int x, int y, int z) const = 0<br>_Gets the_ [_**Block**_](classendstone_1_1Block.md) _at the given coordinates._ |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; | [**getBlockAt**](#function-getblockat-22) ([**Location**](classendstone_1_1Location.md) location) const = 0<br>_Gets the_ [_**Block**_](classendstone_1_1Block.md) _at the given_[_**Location**_](classendstone_1_1Location.md) _._ |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; | [**getHighestBlockAt**](#function-gethighestblockat-12) (int x, int z) const = 0<br>_Gets the highest non-empty (impassable) block at the given coordinates._  |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; | [**getHighestBlockAt**](#function-gethighestblockat-22) ([**Location**](classendstone_1_1Location.md) location) const = 0<br>_Gets the highest non-empty (impassable) block at the given_ [_**Location**_](classendstone_1_1Location.md) _._ |
| virtual int | [**getHighestBlockYAt**](#function-gethighestblockyat) (int x, int z) const = 0<br>_Gets the highest non-empty (impassable) coordinate at the given coordinates._  |
| virtual DimensionId | [**getId**](#function-getid) () const = 0<br>_Gets the identifier of this dimension._  |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Level**](classendstone_1_1Level.md) &gt; | [**getLevel**](#function-getlevel) () const = 0<br>_Gets the level to which this dimension belongs._  |
| virtual std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Chunk**](classendstone_1_1Chunk.md) &gt; &gt; | [**getLoadedChunks**](#function-getloadedchunks) () = 0<br>_Gets a list of all loaded Chunks._  |
| virtual std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Mob**](classendstone_1_1Mob.md) &gt; &gt; | [**getMobs**](#function-getmobs) () const = 0<br> |
| virtual std::string | [**getName**](#function-getname) () const = 0<br>_Gets the name of this dimension._  |
| virtual std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Player**](classendstone_1_1Player.md) &gt; &gt; | [**getPlayers**](#function-getplayers) () const = 0<br> |
| virtual [**Type**](classendstone_1_1Dimension.md#enum-type) | [**getType**](#function-gettype) () const = 0<br>_Gets the type of this dimension._  |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; | [**spawnActor**](#function-spawnactor) ([**Location**](classendstone_1_1Location.md) location, [**Identifier**](classendstone_1_1Identifier.md)&lt; [**ActorType**](classendstone_1_1ActorType.md) &gt; type) = 0<br>_Creates an actor at the given_ [_**Location**_](classendstone_1_1Location.md) _._ |
| virtual  | [**~Dimension**](#function-dimension) () = default<br> |




























## Public Types Documentation




### enum Type 

_Represents various dimension types._ 
```C++
enum endstone::Dimension::Type {
    Overworld = 0,
    Nether = 1,
    TheEnd = 2,
    Custom = 999
};
```





**Deprecated**

Use [**getId()**](classendstone_1_1Dimension.md#function-getid) instead. Will be removed in 0.13.0. 




        

<hr>
## Public Static Attributes Documentation




### variable Nether 

_The nether dimension._ 
```C++
const auto endstone::Dimension::Nether;
```




<hr>



### variable Overworld 

_The overworld dimension._ 
```C++
const auto endstone::Dimension::Overworld;
```




<hr>



### variable TheEnd 

_The end dimension._ 
```C++
const auto endstone::Dimension::TheEnd;
```




<hr>
## Public Functions Documentation




### function dropItem 

_Drops an item at the specified_ [_**Location**_](classendstone_1_1Location.md) _._
```C++
virtual NotNull < Item > endstone::Dimension::dropItem (
    Location location,
    const ItemStack & item
) = 0
```





**Parameters:**


* `location` [**Location**](classendstone_1_1Location.md) to drop the item 
* `item` [**ItemStack**](classendstone_1_1ItemStack.md) to drop



**Returns:**

[**Item**](classendstone_1_1Item.md) entity created as a result of this method 





        

<hr>



### function getActors 

_Get a list of all actors in this dimension._ 
```C++
virtual std::vector< NotNull < Actor > > endstone::Dimension::getActors () const = 0
```





**Returns:**

A List of all actors currently residing in this dimension 





        

<hr>



### function getBlockAt [1/2]

_Gets the_ [_**Block**_](classendstone_1_1Block.md) _at the given coordinates._
```C++
virtual NotNull < Block > endstone::Dimension::getBlockAt (
    int x,
    int y,
    int z
) const = 0
```





**Parameters:**


* `x` X-coordinate of the block 
* `y` Y-coordinate of the block 
* `z` Z-coordinate of the block 



**Returns:**

[**Block**](classendstone_1_1Block.md) at the given coordinates 





        

<hr>



### function getBlockAt [2/2]

_Gets the_ [_**Block**_](classendstone_1_1Block.md) _at the given_[_**Location**_](classendstone_1_1Location.md) _._
```C++
virtual NotNull < Block > endstone::Dimension::getBlockAt (
    Location location
) const = 0
```





**Parameters:**


* `location` [**Location**](classendstone_1_1Location.md) of the block 



**Returns:**

[**Block**](classendstone_1_1Block.md) at the given coordinates 





        

<hr>



### function getHighestBlockAt [1/2]

_Gets the highest non-empty (impassable) block at the given coordinates._ 
```C++
virtual NotNull < Block > endstone::Dimension::getHighestBlockAt (
    int x,
    int z
) const = 0
```





**Parameters:**


* `x` X-coordinate of the block 
* `z` Z-coordinate of the block 



**Returns:**

Highest non-empty block 





        

<hr>



### function getHighestBlockAt [2/2]

_Gets the highest non-empty (impassable) block at the given_ [_**Location**_](classendstone_1_1Location.md) _._
```C++
virtual NotNull < Block > endstone::Dimension::getHighestBlockAt (
    Location location
) const = 0
```





**Parameters:**


* `location` Coordinates to get the highest block 



**Returns:**

Highest non-empty block 





        

<hr>



### function getHighestBlockYAt 

_Gets the highest non-empty (impassable) coordinate at the given coordinates._ 
```C++
virtual int endstone::Dimension::getHighestBlockYAt (
    int x,
    int z
) const = 0
```





**Parameters:**


* `x` X-coordinate of the blocks 
* `z` Z-coordinate of the blocks 



**Returns:**

Y-coordinate of the highest non-empty block 





        

<hr>



### function getId 

_Gets the identifier of this dimension._ 
```C++
virtual DimensionId endstone::Dimension::getId () const = 0
```





**Returns:**

[**Identifier**](classendstone_1_1Identifier.md) of this dimension 





        

<hr>



### function getLevel 

_Gets the level to which this dimension belongs._ 
```C++
virtual NotNull < Level > endstone::Dimension::getLevel () const = 0
```





**Returns:**

[**Level**](classendstone_1_1Level.md) containing this dimension. 





        

<hr>



### function getLoadedChunks 

_Gets a list of all loaded Chunks._ 
```C++
virtual std::vector< NotNull < Chunk > > endstone::Dimension::getLoadedChunks () = 0
```





**Returns:**

All loaded chunks 





        

<hr>



### function getMobs 

```C++
virtual std::vector< NotNull < Mob > > endstone::Dimension::getMobs () const = 0
```



Get a list of all mobs in this dimension.




**Returns:**

A list of all mobs currently residing in this dimension 





        

<hr>



### function getName 

_Gets the name of this dimension._ 
```C++
virtual std::string endstone::Dimension::getName () const = 0
```





**Returns:**

Name of this dimension 





        

<hr>



### function getPlayers 

```C++
virtual std::vector< NotNull < Player > > endstone::Dimension::getPlayers () const = 0
```



Get a list of all players in this dimension.




**Returns:**

A list of all players currently residing in this dimension 





        

<hr>



### function getType 

_Gets the type of this dimension._ 
```C++
virtual Type endstone::Dimension::getType () const = 0
```





**Deprecated**

Use [**getId()**](classendstone_1_1Dimension.md#function-getid) instead. Will be removed in 0.13.0.






**Returns:**

[**Type**](classendstone_1_1Dimension.md#enum-type) of this dimension 





        

<hr>



### function spawnActor 

_Creates an actor at the given_ [_**Location**_](classendstone_1_1Location.md) _._
```C++
virtual Nullable < Actor > endstone::Dimension::spawnActor (
    Location location,
    Identifier < ActorType > type
) = 0
```





**Parameters:**


* `location` The location to spawn the actor 
* `type` The actor to spawn 



**Returns:**

Resulting [**Actor**](classendstone_1_1Actor.md) of this method, or an empty handle if it could not be spawned 





        

<hr>



### function ~Dimension 

```C++
virtual endstone::Dimension::~Dimension () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/level/dimension.h`

