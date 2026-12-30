

# Class endstone::Effect



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Effect**](classendstone_1_1Effect.md)



[More...](#detailed-description)

* `#include <endstone/potion/effect.h>`























## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  int | [**InfiniteDuration**](#variable-infiniteduration)   = `-1`<br> |














## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Effect**](#function-effect) (EffectId type, int duration, int amplifier, bool ambient=true, bool particles=true) <br> |
|  int | [**getAmplifier**](#function-getamplifier) () noexcept const<br> |
|  int | [**getDuration**](#function-getduration) () noexcept const<br> |
|  EffectId | [**getType**](#function-gettype) () const<br> |
|  bool | [**hasParticles**](#function-hasparticles) () noexcept const<br> |
|  bool | [**isAmbient**](#function-isambient) () noexcept const<br> |
|  bool | [**isInfinite**](#function-isinfinite) () noexcept const<br> |
|  bool | [**operator==**](#function-operator) (const [**Effect**](classendstone_1_1Effect.md#function-effect) & other) noexcept const<br> |




























## Detailed Description


Represents an effect that can be added to a [**Mob**](classendstone_1_1Mob.md). 


    
## Public Static Attributes Documentation




### variable InfiniteDuration 

```C++
int endstone::Effect::InfiniteDuration;
```



A constant denoting infinite effect duration. 


        

<hr>
## Public Functions Documentation




### function Effect 

```C++
inline endstone::Effect::Effect (
    EffectId type,
    int duration,
    int amplifier,
    bool ambient=true,
    bool particles=true
) 
```



Creates an effect.




**Parameters:**


* `type` [**Effect**](classendstone_1_1Effect.md) type 
* `duration` Measured in ticks, see [**Effect::getDuration()**](classendstone_1_1Effect.md#function-getduration) 
* `amplifier` The amplifier for the effect, see [**Effect::getAmplifier()**](classendstone_1_1Effect.md#function-getamplifier) 
* `ambient` The ambient status, see [**Effect::isAmbient()**](classendstone_1_1Effect.md#function-isambient) 
* `particles` The particle status, see [**Effect::hasParticles()**](classendstone_1_1Effect.md#function-hasparticles) 




        

<hr>



### function getAmplifier 

```C++
inline int endstone::Effect::getAmplifier () noexcept const
```



Gets the amplifier of this effect.


A higher amplifier means the effect happens more often over its duration and in some cases has more effect on its target.




**Returns:**

The amplifier 





        

<hr>



### function getDuration 

```C++
inline int endstone::Effect::getDuration () noexcept const
```



Returns the duration (in ticks) that this effect will run for when applied to a [**Mob**](classendstone_1_1Mob.md).




**Returns:**

The duration of the effect, or [**Effect::InfiniteDuration**](classendstone_1_1Effect.md#variable-infiniteduration) if this effect is infinite 





        

<hr>



### function getType 

```C++
inline EffectId endstone::Effect::getType () const
```



Gets the type of this effect.




**Returns:**

The type 





        

<hr>



### function hasParticles 

```C++
inline bool endstone::Effect::hasParticles () noexcept const
```



Checks whether this effect has particles.




**Returns:**

Whether this effect has particles 





        

<hr>



### function isAmbient 

```C++
inline bool endstone::Effect::isAmbient () noexcept const
```



Checks whether this effect produces more, translucent, particles.




**Returns:**

Whether this effect is ambient 





        

<hr>



### function isInfinite 

```C++
inline bool endstone::Effect::isInfinite () noexcept const
```



Checks whether this effect has an infinite duration.


Effects with an infinite duration never expire unless manually removed.




**Returns:**

Whether this effect is infinite 





        

<hr>



### function operator== 

```C++
bool endstone::Effect::operator== (
    const Effect & other
) noexcept const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/potion/effect.h`

