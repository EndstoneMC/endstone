

# Class endstone::Mob



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Mob**](classendstone_1_1Mob.md)



_Represents a mobile entity (i.e. living entity), such as a monster or player._ 

* `#include <endstone/actor/mob.h>`



Inherits the following classes: [endstone::Actor](classendstone_1_1Actor.md)


Inherited by the following classes: [endstone::Player](classendstone_1_1Player.md)
















































































































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual bool | [**addEffect**](#function-addeffect) (const [**Effect**](classendstone_1_1Effect.md) & effect) = 0<br> |
| virtual bool | [**addEffects**](#function-addeffects) (const std::vector&lt; [**Effect**](classendstone_1_1Effect.md) &gt; & effects) = 0<br> |
| virtual bool | [**clearActiveEffects**](#function-clearactiveeffects) () = 0<br> |
| virtual std::vector&lt; [**Effect**](classendstone_1_1Effect.md) &gt; | [**getActiveEffects**](#function-getactiveeffects) () const = 0<br> |
| virtual std::optional&lt; [**Effect**](classendstone_1_1Effect.md) &gt; | [**getEffect**](#function-geteffect) (EffectId type) const = 0<br> |
| virtual int | [**getHealth**](#function-gethealth) () const = 0<br>_Gets the entity's health from 0 to its max possible value, where 0 is dead._  |
| virtual int | [**getMaxHealth**](#function-getmaxhealth) () const = 0<br>_Gets the maximum health this entity has._  |
| virtual bool | [**hasEffect**](#function-haseffect) (EffectId type) const = 0<br> |
| virtual bool | [**isGliding**](#function-isgliding) () const = 0<br>_Checks to see if an actor is gliding, such as using an Elytra._  |
| virtual bool | [**isSwimming**](#function-isswimming) () const = 0<br>_Checks to see if an actor is swimming._  |
| virtual void | [**removeEffect**](#function-removeeffect) (EffectId type) = 0<br> |
| virtual void | [**setHealth**](#function-sethealth) (int health) const = 0<br> |
| virtual void | [**setMaxHealth**](#function-setmaxhealth) (int health) const = 0<br>_Sets the maximum health this entity can have._  |


## Public Functions inherited from endstone::Actor

See [endstone::Actor](classendstone_1_1Actor.md)

| Type | Name |
| ---: | :--- |
| virtual bool | [**addScoreboardTag**](classendstone_1_1Actor.md#function-addscoreboardtag) (std::string tag) const = 0<br>_Adds a tag to this actor._  |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Dimension**](classendstone_1_1Dimension.md) &gt; | [**getDimension**](classendstone_1_1Actor.md#function-getdimension) () const = 0<br> |
| virtual std::int64\_t | [**getId**](classendstone_1_1Actor.md#function-getid) () const = 0<br>_Returns a unique id for this actor._  |
| virtual [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Level**](classendstone_1_1Level.md) &gt; | [**getLevel**](classendstone_1_1Actor.md#function-getlevel) () const = 0<br> |
| virtual [**Location**](classendstone_1_1Location.md) | [**getLocation**](classendstone_1_1Actor.md#function-getlocation) () const = 0<br> |
| virtual std::string | [**getNameTag**](classendstone_1_1Actor.md#function-getnametag) () const = 0<br>_Gets the current name tag of the actor._  |
| virtual std::uint64\_t | [**getRuntimeId**](classendstone_1_1Actor.md#function-getruntimeid) () const = 0<br> |
| virtual std::string | [**getScoreTag**](classendstone_1_1Actor.md#function-getscoretag) () const = 0<br>_Gets the current score tag of the actor._  |
| virtual std::vector&lt; std::string &gt; | [**getScoreboardTags**](classendstone_1_1Actor.md#function-getscoreboardtags) () const = 0<br>_Returns a list of scoreboard tags for this actor._  |
| virtual const [**ActorType**](classendstone_1_1ActorType.md) & | [**getType**](classendstone_1_1Actor.md#function-gettype) () const = 0<br>_Get the type of the actor._  |
| virtual [**Vector**](classendstone_1_1Vector.md) | [**getVelocity**](classendstone_1_1Actor.md#function-getvelocity) () const = 0<br> |
| virtual bool | [**isDead**](classendstone_1_1Actor.md#function-isdead) () const = 0<br>_Returns true if this actor has been marked for removal._  |
| virtual bool | [**isInLava**](classendstone_1_1Actor.md#function-isinlava) () const = 0<br> |
| virtual bool | [**isInWater**](classendstone_1_1Actor.md#function-isinwater) () const = 0<br> |
| virtual bool | [**isNameTagAlwaysVisible**](classendstone_1_1Actor.md#function-isnametagalwaysvisible) () const = 0<br>_Checks if the actor's name tag is always visible._  |
| virtual bool | [**isNameTagVisible**](classendstone_1_1Actor.md#function-isnametagvisible) () const = 0<br>_Checks if the actor's name tag is currently visible._  |
| virtual bool | [**isOnGround**](classendstone_1_1Actor.md#function-isonground) () const = 0<br> |
| virtual bool | [**isValid**](classendstone_1_1Actor.md#function-isvalid) () const = 0<br> |
| virtual void | [**remove**](classendstone_1_1Actor.md#function-remove) () = 0<br> |
| virtual bool | [**removeScoreboardTag**](classendstone_1_1Actor.md#function-removescoreboardtag) (std::string tag) const = 0<br>_Removes a given tag from this actor._  |
| virtual void | [**setNameTag**](classendstone_1_1Actor.md#function-setnametag) (std::string name) = 0<br>_Sets the name tag for the actor._  |
| virtual void | [**setNameTagAlwaysVisible**](classendstone_1_1Actor.md#function-setnametagalwaysvisible) (bool visible) = 0<br>_Sets whether the actor's name tag should always be visible._  |
| virtual void | [**setNameTagVisible**](classendstone_1_1Actor.md#function-setnametagvisible) (bool visible) = 0<br>_Sets if the actor's name tag is visible or not._  |
| virtual void | [**setRotation**](classendstone_1_1Actor.md#function-setrotation) (float yaw, float pitch) = 0<br> |
| virtual void | [**setScoreTag**](classendstone_1_1Actor.md#function-setscoretag) (std::string score) = 0<br>_Sets the score tag for the actor._  |
| virtual bool | [**teleport**](classendstone_1_1Actor.md#function-teleport-12) (const [**Location**](classendstone_1_1Location.md) & location) = 0<br> |
| virtual bool | [**teleport**](classendstone_1_1Actor.md#function-teleport-22) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Actor**](classendstone_1_1Actor.md) &gt; & target) = 0<br> |


## Public Functions inherited from endstone::CommandSender

See [endstone::CommandSender](classendstone_1_1CommandSender.md)

| Type | Name |
| ---: | :--- |
| virtual std::string | [**getName**](classendstone_1_1CommandSender.md#function-getname) () const = 0<br>_Gets the name of this command sender._  |
| virtual [**Server**](classendstone_1_1Server.md) & | [**getServer**](classendstone_1_1CommandSender.md#function-getserver) () const = 0<br>_Returns the server instance that this command is running on._  |
| virtual void | [**sendErrorMessage**](classendstone_1_1CommandSender.md#function-senderrormessage-12) (const Message & message) const = 0<br>_Sends this sender a error message._  |
|  void | [**sendErrorMessage**](classendstone_1_1CommandSender.md#function-senderrormessage-22) (const std::format\_string&lt; Args... &gt; format, Args &&... args) const<br> |
| virtual void | [**sendMessage**](classendstone_1_1CommandSender.md#function-sendmessage-12) (const Message & message) const = 0<br>_Sends this sender a message._  |
|  void | [**sendMessage**](classendstone_1_1CommandSender.md#function-sendmessage-22) (const std::format\_string&lt; Args... &gt; format, Args &&... args) const<br> |


## Public Functions inherited from endstone::Permissible

See [endstone::Permissible](classendstone_1_1Permissible.md)

| Type | Name |
| ---: | :--- |
| virtual NotNull&lt; [**PermissionAttachment**](classendstone_1_1PermissionAttachment.md) &gt; | [**addAttachment**](classendstone_1_1Permissible.md#function-addattachment-12) (const NotNull&lt; [**Plugin**](classendstone_1_1Plugin.md) &gt; & plugin, const std::string & name, bool value) = 0<br>_Adds a new_ [_**PermissionAttachment**_](classendstone_1_1PermissionAttachment.md) _with a single permission by name and value._ |
| virtual NotNull&lt; [**PermissionAttachment**](classendstone_1_1PermissionAttachment.md) &gt; | [**addAttachment**](classendstone_1_1Permissible.md#function-addattachment-22) (const NotNull&lt; [**Plugin**](classendstone_1_1Plugin.md) &gt; & plugin) = 0<br>_Adds a new empty_ [_**PermissionAttachment**_](classendstone_1_1PermissionAttachment.md) _to this object._ |
| virtual std::unordered\_set&lt; NotNull&lt; [**PermissionAttachmentInfo**](classendstone_1_1PermissionAttachmentInfo.md) &gt; &gt; | [**getEffectivePermissions**](classendstone_1_1Permissible.md#function-geteffectivepermissions) () const = 0<br>_Gets a set containing all the permissions currently in effect by this object._  |
| virtual PermissionLevel | [**getPermissionLevel**](classendstone_1_1Permissible.md#function-getpermissionlevel) () const = 0<br>_Gets the permission level of this object._  |
| virtual bool | [**hasPermission**](classendstone_1_1Permissible.md#function-haspermission-12) (std::string name) const = 0<br>_Gets the value of the specified permission, if set. If a permission override is not set on this object, the default value of the permission will be returned._  |
| virtual bool | [**hasPermission**](classendstone_1_1Permissible.md#function-haspermission-22) (const NotNull&lt; [**Permission**](classendstone_1_1Permission.md) &gt; & perm) const = 0<br>_Gets the value of the specified permission, if set. If a permission override is not set on this object, the default value of the permission will be returned._  |
| virtual bool | [**isPermissionSet**](classendstone_1_1Permissible.md#function-ispermissionset-12) (std::string name) const = 0<br>_Checks if this object contains an override for the specified permission, by fully qualified name._  |
| virtual bool | [**isPermissionSet**](classendstone_1_1Permissible.md#function-ispermissionset-22) (const NotNull&lt; [**Permission**](classendstone_1_1Permission.md) &gt; & perm) const = 0<br>_Checks if this object contains an override for the specified_ [_**Permission**_](classendstone_1_1Permission.md) _._ |
| virtual void | [**recalculatePermissions**](classendstone_1_1Permissible.md#function-recalculatepermissions) () = 0<br>_Recalculates the permissions for this object, if the attachments have changed values. This should very rarely need to be called from a plugin._  |
| virtual void | [**removeAttachment**](classendstone_1_1Permissible.md#function-removeattachment) (const NotNull&lt; [**PermissionAttachment**](classendstone_1_1PermissionAttachment.md) &gt; & attachment) = 0<br>_Removes the given_ [_**PermissionAttachment**_](classendstone_1_1PermissionAttachment.md) _from this object._ |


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




### function addEffect 

```C++
virtual bool endstone::Mob::addEffect (
    const Effect & effect
) = 0
```



Adds the given [**Effect**](classendstone_1_1Effect.md) to this mob.




**Parameters:**


* `effect` [**Effect**](classendstone_1_1Effect.md) to be added 



**Returns:**

Whether the effect could be added 




**Exception:**


* `std::runtime_error` if called from a thread other than the server thread 




        

<hr>



### function addEffects 

```C++
virtual bool endstone::Mob::addEffects (
    const std::vector< Effect > & effects
) = 0
```



Attempts to add all of the given Effects to this mob.




**Parameters:**


* `effects` The effects to add 



**Returns:**

Whether all of the effects could be added 




**Exception:**


* `std::runtime_error` if called from a thread other than the server thread 



**See also:** [**addEffect()**](classendstone_1_1Mob.md#function-addeffect) 



        

<hr>



### function clearActiveEffects 

```C++
virtual bool endstone::Mob::clearActiveEffects () = 0
```



Removes all effects that are currently active on this mob.




**Returns:**

Whether any effect was removed 





        

<hr>



### function getActiveEffects 

```C++
virtual std::vector< Effect > endstone::Mob::getActiveEffects () const = 0
```



Returns all currently active Effects on this mob.




**Returns:**

A vector of Effects 





        

<hr>



### function getEffect 

```C++
virtual std::optional< Effect > endstone::Mob::getEffect (
    EffectId type
) const = 0
```



Returns the active [**Effect**](classendstone_1_1Effect.md) of the specified type.




**Parameters:**


* `type` The effect type to check 



**Returns:**

The active effect, or `std::nullopt` if not present 





        

<hr>



### function getHealth 

_Gets the entity's health from 0 to its max possible value, where 0 is dead._ 
```C++
virtual int endstone::Mob::getHealth () const = 0
```





**Returns:**

Health represented from 0 to max 





        

<hr>



### function getMaxHealth 

_Gets the maximum health this entity has._ 
```C++
virtual int endstone::Mob::getMaxHealth () const = 0
```





**Returns:**

Maximum health 





        

<hr>



### function hasEffect 

```C++
virtual bool endstone::Mob::hasEffect (
    EffectId type
) const = 0
```



Checks whether this mob has an effect of the given type.




**Parameters:**


* `type` The effect type to check 



**Returns:**

Whether the mob has the given effect active 





        

<hr>



### function isGliding 

_Checks to see if an actor is gliding, such as using an Elytra._ 
```C++
virtual bool endstone::Mob::isGliding () const = 0
```





**Returns:**

True if this actor is gliding. 





        

<hr>



### function isSwimming 

_Checks to see if an actor is swimming._ 
```C++
virtual bool endstone::Mob::isSwimming () const = 0
```





**Returns:**

True if this actor is swimming. 





        

<hr>



### function removeEffect 

```C++
virtual void endstone::Mob::removeEffect (
    EffectId type
) = 0
```



Removes any effects of the given type that are present on this mob.




**Parameters:**


* `type` The effect type to remove 




        

<hr>



### function setHealth 

```C++
virtual void endstone::Mob::setHealth (
    int health
) const = 0
```



Sets the entity's health from 0 to its possible value, where 0 is dead.




**Parameters:**


* `health` New health represented from 0 to max 




        

<hr>



### function setMaxHealth 

_Sets the maximum health this entity can have._ 
```C++
virtual void endstone::Mob::setMaxHealth (
    int health
) const = 0
```



If the health of the entity is above the value provided, it will be set to that value.




**Note:**

An entity with a health bar e.g., [**Player**](classendstone_1_1Player.md), EnderDragon, Wither, etc. will have their bar scaled accordingly.




**Parameters:**


* `health` amount of health to set the maximum to 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/actor/mob.h`

