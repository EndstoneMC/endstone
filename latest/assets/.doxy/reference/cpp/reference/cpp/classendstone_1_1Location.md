

# Class endstone::Location



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Location**](classendstone_1_1Location.md)



_Represents a 3-dimensional location in a dimension within a level._ 

* `#include <endstone/level/location.h>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Location**](#function-location) (const [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; & dimension, T x, T y, T z, const float pitch=0.0, const float yaw=0.0) <br> |
|  float | [**distance**](#function-distance) (const Location & other) const<br>_Get the distance between this location and another._  |
|  float | [**distanceSquared**](#function-distancesquared) (const Location & other) const<br>_Get the squared distance between this location and another._  |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Block**](classendstone_1_1Block.md) &gt; | [**getBlock**](#function-getblock) () const<br>_Gets the block at the represented location._  |
|  int | [**getBlockX**](#function-getblockx) () const<br>_Gets the floored value of the X component, indicating the block that this location is contained with._  |
|  int | [**getBlockY**](#function-getblocky) () const<br>_Gets the floored value of the Y component, indicating the block that this location is contained with._  |
|  int | [**getBlockZ**](#function-getblockz) () const<br>_Gets the floored value of the Z component, indicating the block that this location is contained with._  |
|  [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; | [**getDimension**](#function-getdimension) () const<br>_Gets the dimension that this location resides in._  |
|  [**Vector**](classendstone_1_1Vector.md) | [**getDirection**](#function-getdirection) () const<br>_Gets a unit-vector pointing in the direction that this_ [_**Location**_](classendstone_1_1Location.md) _is facing._ |
|  float | [**getPitch**](#function-getpitch) () const<br>_Gets the pitch of this location, measured in degrees._  |
|  float | [**getX**](#function-getx) () const<br>_Gets the x-coordinate of this location._  |
|  float | [**getY**](#function-gety) () const<br>_Gets the y-coordinate of this location._  |
|  float | [**getYaw**](#function-getyaw) () const<br>_Gets the yaw of this location, measured in degrees._  |
|  float | [**getZ**](#function-getz) () const<br>_Gets the z-coordinate of this location._  |
|  bool | [**isDimensionLoaded**](#function-isdimensionloaded) () const<br>_Checks if the dimension in this location is present and loaded._  |
|  float | [**length**](#function-length) () const<br>_Gets the magnitude of the location, defined as sqrt(x^2+y^2+z^2)._  |
|  float | [**lengthSquared**](#function-lengthsquared) () const<br>_Gets the magnitude of the location squared._  |
|   | [**operator Vector**](#function-operator-vector) () noexcept const<br> |
|  bool | [**operator!=**](#function-operator) (const Location & other) noexcept const<br> |
|  Location | [**operator\***](#function-operator_1) (T scalar) const<br> |
|  Location & | [**operator\*=**](#function-operator_2) (T scalar) <br> |
|  Location | [**operator+**](#function-operator_3) (const Location & other) const<br> |
|  Location | [**operator+**](#function-operator_4) (const [**Vector**](classendstone_1_1Vector.md) & other) const<br> |
|  Location & | [**operator+=**](#function-operator_5) (const Location & other) <br> |
|  Location & | [**operator+=**](#function-operator_6) (const [**Vector**](classendstone_1_1Vector.md) & other) <br> |
|  Location | [**operator-**](#function-operator-) (const Location & other) const<br> |
|  Location | [**operator-**](#function-operator-_1) (const [**Vector**](classendstone_1_1Vector.md) & other) const<br> |
|  Location & | [**operator-=**](#function-operator-_2) (const Location & other) <br> |
|  Location & | [**operator-=**](#function-operator-_3) (const [**Vector**](classendstone_1_1Vector.md) & other) <br> |
|  bool | [**operator==**](#function-operator_7) (const Location & other) noexcept const<br> |
|  void | [**setDimension**](#function-setdimension) (const [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; & dimension) <br>_Sets the dimension that this position resides in._  |
|  Location & | [**setDirection**](#function-setdirection) (const [**Vector**](classendstone_1_1Vector.md) & vector) <br>_Sets the yaw and pitch to point in the direction of the vector._  |
|  void | [**setPitch**](#function-setpitch) (float pitch) <br>_Sets the pitch of this location, measured in degrees._  |
|  void | [**setX**](#function-setx) (T x) <br>_Sets the x-coordinate of this location._  |
|  void | [**setY**](#function-sety) (T y) <br>_Sets the y-coordinate of this location._  |
|  void | [**setYaw**](#function-setyaw) (float yaw) <br>_Sets the yaw of this location, measured in degrees._  |
|  void | [**setZ**](#function-setz) (T z) <br>_Sets the z-coordinate of this location._  |
|  Location & | [**zero**](#function-zero) () <br>_Zero this vector's components. Not world-aware._  |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  float | [**normalizePitch**](#function-normalizepitch) (float pitch) <br>_Normalizes the given pitch angle to a value between_ `+/-90` _degrees._ |
|  float | [**normalizeYaw**](#function-normalizeyaw) (float yaw) <br>_Normalizes the given yaw angle to a value between_ `+/-180` _degrees._ |


























## Public Functions Documentation




### function Location 

```C++
template<std::convertible_to< float > T>
inline endstone::Location::Location (
    const Nullable < Dimension > & dimension,
    T x,
    T y,
    T z,
    const float pitch=0.0,
    const float yaw=0.0
) 
```




<hr>



### function distance 

_Get the distance between this location and another._ 
```C++
inline float endstone::Location::distance (
    const Location & other
) const
```





**Parameters:**


* `other` The other location 



**Returns:**

the distance 





        

<hr>



### function distanceSquared 

_Get the squared distance between this location and another._ 
```C++
inline float endstone::Location::distanceSquared (
    const Location & other
) const
```





**Parameters:**


* `other` The other location 



**Returns:**

the distance 





        

<hr>



### function getBlock 

_Gets the block at the represented location._ 
```C++
inline NotNull < Block > endstone::Location::getBlock () const
```





**Returns:**

[**Block**](classendstone_1_1Block.md) at the represented location 





        

<hr>



### function getBlockX 

_Gets the floored value of the X component, indicating the block that this location is contained with._ 
```C++
inline int endstone::Location::getBlockX () const
```





**Returns:**

block X 





        

<hr>



### function getBlockY 

_Gets the floored value of the Y component, indicating the block that this location is contained with._ 
```C++
inline int endstone::Location::getBlockY () const
```





**Returns:**

block Y 





        

<hr>



### function getBlockZ 

_Gets the floored value of the Z component, indicating the block that this location is contained with._ 
```C++
inline int endstone::Location::getBlockZ () const
```





**Returns:**

block Z 





        

<hr>



### function getDimension 

_Gets the dimension that this location resides in._ 
```C++
inline Nullable < Dimension > endstone::Location::getDimension () const
```





**Returns:**

[**Dimension**](classendstone_1_1Dimension.md) that contains this location, or an empty handle if it is not set 




**Exception:**


* `std::invalid_argument` when the dimension is unloaded 



**See also:** [**isDimensionLoaded()**](classendstone_1_1Location.md#function-isdimensionloaded) 



        

<hr>



### function getDirection 

_Gets a unit-vector pointing in the direction that this_ [_**Location**_](classendstone_1_1Location.md) _is facing._
```C++
inline Vector endstone::Location::getDirection () const
```





**Returns:**

a vector pointing the direction of this location's pitch and yaw 





        

<hr>



### function getPitch 

_Gets the pitch of this location, measured in degrees._ 
```C++
inline float endstone::Location::getPitch () const
```





**Returns:**

the incline's pitch 





        

<hr>



### function getX 

_Gets the x-coordinate of this location._ 
```C++
inline float endstone::Location::getX () const
```





**Returns:**

x-coordinate 





        

<hr>



### function getY 

_Gets the y-coordinate of this location._ 
```C++
inline float endstone::Location::getY () const
```





**Returns:**

y-coordinate 





        

<hr>



### function getYaw 

_Gets the yaw of this location, measured in degrees._ 
```C++
inline float endstone::Location::getYaw () const
```





**Returns:**

the rotation's yaw 





        

<hr>



### function getZ 

_Gets the z-coordinate of this location._ 
```C++
inline float endstone::Location::getZ () const
```





**Returns:**

z-coordinate 





        

<hr>



### function isDimensionLoaded 

_Checks if the dimension in this location is present and loaded._ 
```C++
inline bool endstone::Location::isDimensionLoaded () const
```





**Returns:**

true if is loaded, otherwise false 





        

<hr>



### function length 

_Gets the magnitude of the location, defined as sqrt(x^2+y^2+z^2)._ 
```C++
inline float endstone::Location::length () const
```



Not world-aware and orientation independent.




**Returns:**

the magnitude 





        

<hr>



### function lengthSquared 

_Gets the magnitude of the location squared._ 
```C++
inline float endstone::Location::lengthSquared () const
```



Not world-aware and orientation independent.




**Returns:**

the magnitude 





        

<hr>



### function operator Vector 

```C++
inline endstone::Location::operator Vector () noexcept const
```




<hr>



### function operator!= 

```C++
inline bool endstone::Location::operator!= (
    const Location & other
) noexcept const
```




<hr>



### function operator\* 

```C++
template<std::convertible_to< float > T>
inline Location endstone::Location::operator* (
    T scalar
) const
```




<hr>



### function operator\*= 

```C++
template<std::convertible_to< float > T>
inline Location & endstone::Location::operator*= (
    T scalar
) 
```




<hr>



### function operator+ 

```C++
inline Location endstone::Location::operator+ (
    const Location & other
) const
```




<hr>



### function operator+ 

```C++
inline Location endstone::Location::operator+ (
    const Vector & other
) const
```




<hr>



### function operator+= 

```C++
inline Location & endstone::Location::operator+= (
    const Location & other
) 
```




<hr>



### function operator+= 

```C++
inline Location & endstone::Location::operator+= (
    const Vector & other
) 
```




<hr>



### function operator- 

```C++
inline Location endstone::Location::operator- (
    const Location & other
) const
```




<hr>



### function operator- 

```C++
inline Location endstone::Location::operator- (
    const Vector & other
) const
```




<hr>



### function operator-= 

```C++
inline Location & endstone::Location::operator-= (
    const Location & other
) 
```




<hr>



### function operator-= 

```C++
inline Location & endstone::Location::operator-= (
    const Vector & other
) 
```




<hr>



### function operator== 

```C++
inline bool endstone::Location::operator== (
    const Location & other
) noexcept const
```




<hr>



### function setDimension 

_Sets the dimension that this position resides in._ 
```C++
inline void endstone::Location::setDimension (
    const Nullable < Dimension > & dimension
) 
```





**Parameters:**


* `dimension` New dimension that this position resides in 




        

<hr>



### function setDirection 

_Sets the yaw and pitch to point in the direction of the vector._ 
```C++
inline Location & endstone::Location::setDirection (
    const Vector & vector
) 
```





**Parameters:**


* `vector` the direction vector 



**Returns:**

the same location 





        

<hr>



### function setPitch 

_Sets the pitch of this location, measured in degrees._ 
```C++
inline void endstone::Location::setPitch (
    float pitch
) 
```




* A pitch of 0 represents level forward facing.
* A pitch of 90 represents downward facing, or negative y direction.
* A pitch of -90 represents upward facing, or positive y direction.




Increasing pitch values the equivalent of looking down.




**Parameters:**


* `pitch` new incline's pitch 




        

<hr>



### function setX 

_Sets the x-coordinate of this location._ 
```C++
template<std::convertible_to< float > T>
inline void endstone::Location::setX (
    T x
) 
```





**Parameters:**


* `x` X-coordinate 




        

<hr>



### function setY 

_Sets the y-coordinate of this location._ 
```C++
template<std::convertible_to< float > T>
inline void endstone::Location::setY (
    T y
) 
```





**Parameters:**


* `y` y-coordinate 




        

<hr>



### function setYaw 

_Sets the yaw of this location, measured in degrees._ 
```C++
inline void endstone::Location::setYaw (
    float yaw
) 
```




* A yaw of 0 or 360 represents the positive z direction.
* A yaw of 180 represents the negative z direction.
* A yaw of 90 represents the negative x direction.
* A yaw of 270 represents the positive x direction.




Increasing yaw values are the equivalent of turning to your right-facing, increasing the scale of the next respective axis, and decreasing the scale of the previous axis.




**Parameters:**


* `yaw` new rotation's yaw 




        

<hr>



### function setZ 

_Sets the z-coordinate of this location._ 
```C++
template<std::convertible_to< float > T>
inline void endstone::Location::setZ (
    T z
) 
```





**Parameters:**


* `z` z-coordinate 




        

<hr>



### function zero 

_Zero this vector's components. Not world-aware._ 
```C++
inline Location & endstone::Location::zero () 
```





**Returns:**

the same location 





        

<hr>
## Public Static Functions Documentation




### function normalizePitch 

_Normalizes the given pitch angle to a value between_ `+/-90` _degrees._
```C++
static inline float endstone::Location::normalizePitch (
    float pitch
) 
```





**Parameters:**


* `pitch` the pitch in degrees 



**Returns:**

the normalized pitch in degrees 





        

<hr>



### function normalizeYaw 

_Normalizes the given yaw angle to a value between_ `+/-180` _degrees._
```C++
static inline float endstone::Location::normalizeYaw (
    float yaw
) 
```





**Parameters:**


* `yaw` the yaw in degrees 



**Returns:**

the normalized yaw in degrees 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/level/location.h`

