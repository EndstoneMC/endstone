

# Class endstone::Enchantment



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Enchantment**](classendstone_1_1Enchantment.md)








Inherits the following classes: [endstone::Registry::Type](classendstone_1_1Registry_1_1Type.md)
















## Public Types inherited from endstone::Registry::Type

See [endstone::Registry::Type](classendstone_1_1Registry_1_1Type.md)

| Type | Name |
| ---: | :--- |
| typedef [**Identifier**](classendstone_1_1Identifier.md)&lt; T &gt; | [**Id**](classendstone_1_1Registry_1_1Type.md#typedef-id)  <br> |










## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  const auto | [**AquaAffinity**](#variable-aquaaffinity)   = `EnchantmentId::minecraft("aqua\_affinity")`<br>_Increases the speed at which a player may mine underwater._  |
|  const auto | [**BaneOfArthropods**](#variable-baneofarthropods)   = `EnchantmentId::minecraft("bane\_of\_arthropods")`<br>_Increases damage against arthropod targets._  |
|  const auto | [**BlastProtection**](#variable-blastprotection)   = `EnchantmentId::minecraft("blast\_protection")`<br>_Provides protection against explosive damage._  |
|  const auto | [**Breach**](#variable-breach)   = `EnchantmentId::minecraft("breach")`<br>_Reduces armor effectiveness against maces._  |
|  const auto | [**Channeling**](#variable-channeling)   = `EnchantmentId::minecraft("channeling")`<br>_Strikes lightning when a mob is hit with a trident if conditions are stormy._  |
|  const auto | [**CurseOfBinding**](#variable-curseofbinding)   = `EnchantmentId::minecraft("binding")`<br>[_**Item**_](classendstone_1_1Item.md) _cannot be removed._ |
|  const auto | [**CurseOfVanishing**](#variable-curseofvanishing)   = `EnchantmentId::minecraft("vanishing")`<br>[_**Item**_](classendstone_1_1Item.md) _disappears instead of dropping._ |
|  const auto | [**Density**](#variable-density)   = `EnchantmentId::minecraft("density")`<br>_Increases fall damage of maces._  |
|  const auto | [**DepthStrider**](#variable-depthstrider)   = `EnchantmentId::minecraft("depth\_strider")`<br>_Increases walking speed while in water._  |
|  const auto | [**Efficiency**](#variable-efficiency)   = `EnchantmentId::minecraft("efficiency")`<br>_Increases the rate at which you mine/dig._  |
|  const auto | [**FeatherFalling**](#variable-featherfalling)   = `EnchantmentId::minecraft("feather\_falling")`<br>_Provides protection against fall damage._  |
|  const auto | [**FireAspect**](#variable-fireaspect)   = `EnchantmentId::minecraft("fire\_aspect")`<br>_When attacking a target, has a chance to set them on fire._  |
|  const auto | [**FireProtection**](#variable-fireprotection)   = `EnchantmentId::minecraft("fire\_protection")`<br>_Provides protection against fire damage._  |
|  const auto | [**Flame**](#variable-flame)   = `EnchantmentId::minecraft("flame")`<br>_Sets entities on fire when hit by arrows shot from a bow._  |
|  const auto | [**Fortune**](#variable-fortune)   = `EnchantmentId::minecraft("fortune")`<br>_Provides a chance of gaining extra loot when destroying blocks._  |
|  const auto | [**FrostWalker**](#variable-frostwalker)   = `EnchantmentId::minecraft("frost\_walker")`<br>_Freezes any still water adjacent to ice / frost which player is walking on._  |
|  const auto | [**Impaling**](#variable-impaling)   = `EnchantmentId::minecraft("impaling")`<br>_Deals more damage to mobs that live in the ocean._  |
|  const auto | [**Infinity**](#variable-infinity)   = `EnchantmentId::minecraft("infinity")`<br>_Provides infinite arrows when shooting a bow._  |
|  const auto | [**Knockback**](#variable-knockback)   = `EnchantmentId::minecraft("knockback")`<br>_All damage to other targets will knock them back when hit._  |
|  const auto | [**Looting**](#variable-looting)   = `EnchantmentId::minecraft("looting")`<br>_Provides a chance of gaining extra loot when killing monsters._  |
|  const auto | [**Loyalty**](#variable-loyalty)   = `EnchantmentId::minecraft("loyalty")`<br>_Causes a thrown trident to return to the player who threw it._  |
|  const auto | [**LuckOfTheSea**](#variable-luckofthesea)   = `EnchantmentId::minecraft("luck\_of\_the\_sea")`<br>_Decreases odds of catching worthless junk._  |
|  const auto | [**Lunge**](#variable-lunge)   = `EnchantmentId::minecraft("lunge")`<br>_Applied to spears, causes jab attacks to propel the wielder forward horizontally._  |
|  const auto | [**Lure**](#variable-lure)   = `EnchantmentId::minecraft("lure")`<br>_Increases rate of fish biting your hook._  |
|  const auto | [**Mending**](#variable-mending)   = `EnchantmentId::minecraft("mending")`<br>_Allows mending the item using experience orbs._  |
|  const auto | [**Multishot**](#variable-multishot)   = `EnchantmentId::minecraft("multishot")`<br>_Shoot multiple arrows from crossbows._  |
|  const auto | [**Piercing**](#variable-piercing)   = `EnchantmentId::minecraft("piercing")`<br>_Crossbow projectiles pierce entities._  |
|  const auto | [**Power**](#variable-power)   = `EnchantmentId::minecraft("power")`<br>_Provides extra damage when shooting arrows from bows._  |
|  const auto | [**ProjectileProtection**](#variable-projectileprotection)   = `EnchantmentId::minecraft("projectile\_protection")`<br>_Provides protection against projectile damage._  |
|  const auto | [**Protection**](#variable-protection)   = `EnchantmentId::minecraft("protection")`<br>_Provides protection against environmental damage._  |
|  const auto | [**Punch**](#variable-punch)   = `EnchantmentId::minecraft("punch")`<br>_Provides a knockback when an entity is hit by an arrow from a bow._  |
|  const auto | [**QuickCharge**](#variable-quickcharge)   = `EnchantmentId::minecraft("quick\_charge")`<br>_Charges crossbows quickly._  |
|  const auto | [**Respiration**](#variable-respiration)   = `EnchantmentId::minecraft("respiration")`<br>_Decreases the rate of air loss whilst underwater._  |
|  const auto | [**Riptide**](#variable-riptide)   = `EnchantmentId::minecraft("riptide")`<br>_When it is rainy, launches the player in the direction their trident is thrown._  |
|  const auto | [**Sharpness**](#variable-sharpness)   = `EnchantmentId::minecraft("sharpness")`<br>_Increases damage against all targets._  |
|  const auto | [**SilkTouch**](#variable-silktouch)   = `EnchantmentId::minecraft("silk\_touch")`<br>_Allows blocks to drop themselves instead of fragments (for example, stone instead of cobblestone)._  |
|  const auto | [**Smite**](#variable-smite)   = `EnchantmentId::minecraft("smite")`<br>_Increases damage against undead targets._  |
|  const auto | [**SoulSpeed**](#variable-soulspeed)   = `EnchantmentId::minecraft("soul\_speed")`<br>_Walk quicker on soul blocks._  |
|  const auto | [**SwiftSneak**](#variable-swiftsneak)   = `EnchantmentId::minecraft("swift\_sneak")`<br>_Walk quicker while sneaking._  |
|  const auto | [**Thorns**](#variable-thorns)   = `EnchantmentId::minecraft("thorns")`<br>_Damages the attacker._  |
|  const auto | [**Unbreaking**](#variable-unbreaking)   = `EnchantmentId::minecraft("unbreaking")`<br>_Decreases the rate at which a tool looses durability._  |
|  const auto | [**WindBurst**](#variable-windburst)   = `EnchantmentId::minecraft("wind\_burst")`<br>_Emits wind burst upon hitting enemy._  |




























## Public Functions

| Type | Name |
| ---: | :--- |
| virtual bool | [**canEnchantItem**](#function-canenchantitem) (const [**ItemStack**](classendstone_1_1ItemStack.md) & item) const = 0<br>_Checks if this_ [_**Enchantment**_](classendstone_1_1Enchantment.md) _may be applied to the given_[_**ItemStack**_](classendstone_1_1ItemStack.md) _._ |
| virtual bool | [**conflictsWith**](#function-conflictswith) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Enchantment**](classendstone_1_1Enchantment.md) &gt; & other) const = 0<br>_Check if this enchantment conflicts with another enchantment._  |
| virtual int | [**getMaxLevel**](#function-getmaxlevel) () const = 0<br>_Gets the maximum level that this_ [_**Enchantment**_](classendstone_1_1Enchantment.md) _may become._ |
| virtual int | [**getStartLevel**](#function-getstartlevel) () const = 0<br>_Gets the level that this_ [_**Enchantment**_](classendstone_1_1Enchantment.md) _should start at (also known as minimum level)._ |


## Public Functions inherited from endstone::Registry::Type

See [endstone::Registry::Type](classendstone_1_1Registry_1_1Type.md)

| Type | Name |
| ---: | :--- |
| virtual Id | [**getId**](classendstone_1_1Registry_1_1Type.md#function-getid) () const = 0<br>_Return the identifier of this object._  |
| virtual std::string | [**getTranslationKey**](classendstone_1_1Registry_1_1Type.md#function-gettranslationkey) () const = 0<br>_Get the translation key, suitable for use in a translation component._  |
|   | [**operator Id**](classendstone_1_1Registry_1_1Type.md#function-operator-id) () const<br> |
|  bool | [**operator!=**](classendstone_1_1Registry_1_1Type.md#function-operator) (const Id & other) const<br> |
|  bool | [**operator!=**](classendstone_1_1Registry_1_1Type.md#function-operator_1) (const T & other) const<br> |
|  bool | [**operator==**](classendstone_1_1Registry_1_1Type.md#function-operator_2) (const Id & other) const<br> |
|  bool | [**operator==**](classendstone_1_1Registry_1_1Type.md#function-operator_3) (const T & other) const<br> |
| virtual  | [**~Type**](classendstone_1_1Registry_1_1Type.md#function-type) () = default<br> |




## Public Static Functions inherited from endstone::Registry::Type

See [endstone::Registry::Type](classendstone_1_1Registry_1_1Type.md)

| Type | Name |
| ---: | :--- |
|  [**Nullable**](classendstone_1_1Nullable.md)&lt; T &gt; | [**get**](classendstone_1_1Registry_1_1Type.md#function-get) (Id id) <br>_Look up a registry entry by identifier._  |


















































## Public Static Attributes Documentation




### variable AquaAffinity 

_Increases the speed at which a player may mine underwater._ 
```C++
const auto endstone::Enchantment::AquaAffinity;
```




<hr>



### variable BaneOfArthropods 

_Increases damage against arthropod targets._ 
```C++
const auto endstone::Enchantment::BaneOfArthropods;
```




<hr>



### variable BlastProtection 

_Provides protection against explosive damage._ 
```C++
const auto endstone::Enchantment::BlastProtection;
```




<hr>



### variable Breach 

_Reduces armor effectiveness against maces._ 
```C++
const auto endstone::Enchantment::Breach;
```




<hr>



### variable Channeling 

_Strikes lightning when a mob is hit with a trident if conditions are stormy._ 
```C++
const auto endstone::Enchantment::Channeling;
```




<hr>



### variable CurseOfBinding 

[_**Item**_](classendstone_1_1Item.md) _cannot be removed._
```C++
const auto endstone::Enchantment::CurseOfBinding;
```




<hr>



### variable CurseOfVanishing 

[_**Item**_](classendstone_1_1Item.md) _disappears instead of dropping._
```C++
const auto endstone::Enchantment::CurseOfVanishing;
```




<hr>



### variable Density 

_Increases fall damage of maces._ 
```C++
const auto endstone::Enchantment::Density;
```




<hr>



### variable DepthStrider 

_Increases walking speed while in water._ 
```C++
const auto endstone::Enchantment::DepthStrider;
```




<hr>



### variable Efficiency 

_Increases the rate at which you mine/dig._ 
```C++
const auto endstone::Enchantment::Efficiency;
```




<hr>



### variable FeatherFalling 

_Provides protection against fall damage._ 
```C++
const auto endstone::Enchantment::FeatherFalling;
```




<hr>



### variable FireAspect 

_When attacking a target, has a chance to set them on fire._ 
```C++
const auto endstone::Enchantment::FireAspect;
```




<hr>



### variable FireProtection 

_Provides protection against fire damage._ 
```C++
const auto endstone::Enchantment::FireProtection;
```




<hr>



### variable Flame 

_Sets entities on fire when hit by arrows shot from a bow._ 
```C++
const auto endstone::Enchantment::Flame;
```




<hr>



### variable Fortune 

_Provides a chance of gaining extra loot when destroying blocks._ 
```C++
const auto endstone::Enchantment::Fortune;
```




<hr>



### variable FrostWalker 

_Freezes any still water adjacent to ice / frost which player is walking on._ 
```C++
const auto endstone::Enchantment::FrostWalker;
```




<hr>



### variable Impaling 

_Deals more damage to mobs that live in the ocean._ 
```C++
const auto endstone::Enchantment::Impaling;
```




<hr>



### variable Infinity 

_Provides infinite arrows when shooting a bow._ 
```C++
const auto endstone::Enchantment::Infinity;
```




<hr>



### variable Knockback 

_All damage to other targets will knock them back when hit._ 
```C++
const auto endstone::Enchantment::Knockback;
```




<hr>



### variable Looting 

_Provides a chance of gaining extra loot when killing monsters._ 
```C++
const auto endstone::Enchantment::Looting;
```




<hr>



### variable Loyalty 

_Causes a thrown trident to return to the player who threw it._ 
```C++
const auto endstone::Enchantment::Loyalty;
```




<hr>



### variable LuckOfTheSea 

_Decreases odds of catching worthless junk._ 
```C++
const auto endstone::Enchantment::LuckOfTheSea;
```




<hr>



### variable Lunge 

_Applied to spears, causes jab attacks to propel the wielder forward horizontally._ 
```C++
const auto endstone::Enchantment::Lunge;
```




<hr>



### variable Lure 

_Increases rate of fish biting your hook._ 
```C++
const auto endstone::Enchantment::Lure;
```




<hr>



### variable Mending 

_Allows mending the item using experience orbs._ 
```C++
const auto endstone::Enchantment::Mending;
```




<hr>



### variable Multishot 

_Shoot multiple arrows from crossbows._ 
```C++
const auto endstone::Enchantment::Multishot;
```




<hr>



### variable Piercing 

_Crossbow projectiles pierce entities._ 
```C++
const auto endstone::Enchantment::Piercing;
```




<hr>



### variable Power 

_Provides extra damage when shooting arrows from bows._ 
```C++
const auto endstone::Enchantment::Power;
```




<hr>



### variable ProjectileProtection 

_Provides protection against projectile damage._ 
```C++
const auto endstone::Enchantment::ProjectileProtection;
```




<hr>



### variable Protection 

_Provides protection against environmental damage._ 
```C++
const auto endstone::Enchantment::Protection;
```




<hr>



### variable Punch 

_Provides a knockback when an entity is hit by an arrow from a bow._ 
```C++
const auto endstone::Enchantment::Punch;
```




<hr>



### variable QuickCharge 

_Charges crossbows quickly._ 
```C++
const auto endstone::Enchantment::QuickCharge;
```




<hr>



### variable Respiration 

_Decreases the rate of air loss whilst underwater._ 
```C++
const auto endstone::Enchantment::Respiration;
```




<hr>



### variable Riptide 

_When it is rainy, launches the player in the direction their trident is thrown._ 
```C++
const auto endstone::Enchantment::Riptide;
```




<hr>



### variable Sharpness 

_Increases damage against all targets._ 
```C++
const auto endstone::Enchantment::Sharpness;
```




<hr>



### variable SilkTouch 

_Allows blocks to drop themselves instead of fragments (for example, stone instead of cobblestone)._ 
```C++
const auto endstone::Enchantment::SilkTouch;
```




<hr>



### variable Smite 

_Increases damage against undead targets._ 
```C++
const auto endstone::Enchantment::Smite;
```




<hr>



### variable SoulSpeed 

_Walk quicker on soul blocks._ 
```C++
const auto endstone::Enchantment::SoulSpeed;
```




<hr>



### variable SwiftSneak 

_Walk quicker while sneaking._ 
```C++
const auto endstone::Enchantment::SwiftSneak;
```




<hr>



### variable Thorns 

_Damages the attacker._ 
```C++
const auto endstone::Enchantment::Thorns;
```




<hr>



### variable Unbreaking 

_Decreases the rate at which a tool looses durability._ 
```C++
const auto endstone::Enchantment::Unbreaking;
```




<hr>



### variable WindBurst 

_Emits wind burst upon hitting enemy._ 
```C++
const auto endstone::Enchantment::WindBurst;
```




<hr>
## Public Functions Documentation




### function canEnchantItem 

_Checks if this_ [_**Enchantment**_](classendstone_1_1Enchantment.md) _may be applied to the given_[_**ItemStack**_](classendstone_1_1ItemStack.md) _._
```C++
virtual bool endstone::Enchantment::canEnchantItem (
    const ItemStack & item
) const = 0
```



This does not check if it conflicts with any enchantments already applied to the item.




**Parameters:**


* `item` [**Item**](classendstone_1_1Item.md) to test 



**Returns:**

True if the enchantment may be applied, otherwise False 





        

<hr>



### function conflictsWith 

_Check if this enchantment conflicts with another enchantment._ 
```C++
virtual bool endstone::Enchantment::conflictsWith (
    const NotNull < Enchantment > & other
) const = 0
```





**Parameters:**


* `other` The enchantment to check against 



**Returns:**

True if there is a conflict. 





        

<hr>



### function getMaxLevel 

_Gets the maximum level that this_ [_**Enchantment**_](classendstone_1_1Enchantment.md) _may become._
```C++
virtual int endstone::Enchantment::getMaxLevel () const = 0
```





**Returns:**

Maximum level of the [**Enchantment**](classendstone_1_1Enchantment.md) 





        

<hr>



### function getStartLevel 

_Gets the level that this_ [_**Enchantment**_](classendstone_1_1Enchantment.md) _should start at (also known as minimum level)._
```C++
virtual int endstone::Enchantment::getStartLevel () const = 0
```





**Returns:**

Starting level of the [**Enchantment**](classendstone_1_1Enchantment.md) 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/enchantments/enchantment.h`

