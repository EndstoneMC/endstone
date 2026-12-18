

# Class endstone::CrossbowMeta



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**CrossbowMeta**](classendstone_1_1CrossbowMeta.md)



_Represents the meta for a crossbow that can have a charged projectile._ 

* `#include <endstone/inventory/meta/crossbow_meta.h>`



Inherits the following classes: [endstone::ItemMeta](classendstone_1_1ItemMeta.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual std::optional&lt; [**ItemStack**](classendstone_1_1ItemStack.md) &gt; | [**getChargedProjectile**](#function-getchargedprojectile) () const = 0<br>_Returns the charged projectile, or std::nullopt if none._  |
| virtual bool | [**hasChargedProjectile**](#function-haschargedprojectile) () const = 0<br>_Returns whether the crossbow has a charged projectile._  |
| virtual void | [**setChargedProjectile**](#function-setchargedprojectile) (std::optional&lt; [**ItemStack**](classendstone_1_1ItemStack.md) &gt; projectile) = 0<br>_Sets the charged projectile. Pass std::nullopt to clear._  |


## Public Functions inherited from endstone::ItemMeta

See [endstone::ItemMeta](classendstone_1_1ItemMeta.md)

| Type | Name |
| ---: | :--- |
| virtual bool | [**addEnchant**](classendstone_1_1ItemMeta.md#function-addenchant) (EnchantmentId id, int level, bool force) = 0<br>_Adds the specified enchantment to this item meta._  |
| virtual NotNull&lt; [**ItemMeta**](classendstone_1_1ItemMeta.md) &gt; | [**clone**](classendstone_1_1ItemMeta.md#function-clone) () const = 0<br>_Creates a clone of the current metadata._  |
| virtual int | [**getDamage**](classendstone_1_1ItemMeta.md#function-getdamage) () const = 0<br>_Gets the damage._  |
| virtual std::string | [**getDisplayName**](classendstone_1_1ItemMeta.md#function-getdisplayname) () const = 0<br>_Gets the display name that is set._  |
| virtual int | [**getEnchantLevel**](classendstone_1_1ItemMeta.md#function-getenchantlevel) (EnchantmentId id) const = 0<br>_Checks for the level of the specified enchantment._  |
| virtual std::unordered\_map&lt; NotNull&lt; [**Enchantment**](classendstone_1_1Enchantment.md) &gt;, int &gt; | [**getEnchants**](classendstone_1_1ItemMeta.md#function-getenchants) () const = 0<br>_Returns a copy the enchantments in this_ [_**ItemMeta**_](classendstone_1_1ItemMeta.md) _._ |
| virtual const core::ItemMetaExtras & | [**getExtras**](classendstone_1_1ItemMeta.md#function-getextras) () const = 0<br> |
| virtual std::vector&lt; std::string &gt; | [**getLore**](classendstone_1_1ItemMeta.md#function-getlore) () const = 0<br>_Gets the lore that is set._  |
| virtual int | [**getRepairCost**](classendstone_1_1ItemMeta.md#function-getrepaircost) () const = 0<br>_Gets the repair penalty._  |
| virtual bool | [**hasConflictingEnchant**](classendstone_1_1ItemMeta.md#function-hasconflictingenchant) (EnchantmentId id) const = 0<br> |
| virtual bool | [**hasDamage**](classendstone_1_1ItemMeta.md#function-hasdamage) () const = 0<br>_Checks to see if this item has damage._  |
| virtual bool | [**hasDisplayName**](classendstone_1_1ItemMeta.md#function-hasdisplayname) () const = 0<br>_Checks for existence of a display name._  |
| virtual bool | [**hasEnchant**](classendstone_1_1ItemMeta.md#function-hasenchant) (EnchantmentId id) const = 0<br>_Checks for existence of the specified enchantment._  |
| virtual bool | [**hasEnchants**](classendstone_1_1ItemMeta.md#function-hasenchants) () const = 0<br>_Checks for the existence of any enchantments._  |
| virtual bool | [**hasLore**](classendstone_1_1ItemMeta.md#function-haslore) () const = 0<br>_Checks for existence of lore._  |
| virtual bool | [**hasRepairCost**](classendstone_1_1ItemMeta.md#function-hasrepaircost) () const = 0<br>_Checks to see if this has a repair penalty._  |
| virtual bool | [**isUnbreakable**](classendstone_1_1ItemMeta.md#function-isunbreakable) () const = 0<br>_Return if the unbreakable tag is true. An unbreakable item will not lose durability._  |
| virtual bool | [**removeEnchant**](classendstone_1_1ItemMeta.md#function-removeenchant) (EnchantmentId id) = 0<br>_Removes the specified enchantment from this item meta._  |
| virtual void | [**removeEnchants**](classendstone_1_1ItemMeta.md#function-removeenchants) () = 0<br>_Removes all enchantments from this item meta._  |
| virtual void | [**setDamage**](classendstone_1_1ItemMeta.md#function-setdamage) (int damage) = 0<br>_Sets the damage._  |
| virtual void | [**setDisplayName**](classendstone_1_1ItemMeta.md#function-setdisplayname) (std::optional&lt; std::string &gt; name) = 0<br>_Sets the display name._  |
| virtual void | [**setLore**](classendstone_1_1ItemMeta.md#function-setlore) (std::optional&lt; std::vector&lt; std::string &gt; &gt; lore) = 0<br>_Sets the lore for this item or removes lore when given_ `std::nullopt` _._ |
| virtual void | [**setRepairCost**](classendstone_1_1ItemMeta.md#function-setrepaircost) (int cost) = 0<br>_Sets the repair penalty._  |
| virtual void | [**setUnbreakable**](classendstone_1_1ItemMeta.md#function-setunbreakable) (bool unbreakable) = 0<br>_Sets the unbreakable tag. An unbreakable item will not lose durability._  |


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




### function getChargedProjectile 

_Returns the charged projectile, or std::nullopt if none._ 
```C++
virtual std::optional< ItemStack > endstone::CrossbowMeta::getChargedProjectile () const = 0
```





**Returns:**

the charged projectile 





        

<hr>



### function hasChargedProjectile 

_Returns whether the crossbow has a charged projectile._ 
```C++
virtual bool endstone::CrossbowMeta::hasChargedProjectile () const = 0
```





**Returns:**

whether a charged projectile is present 





        

<hr>



### function setChargedProjectile 

_Sets the charged projectile. Pass std::nullopt to clear._ 
```C++
virtual void endstone::CrossbowMeta::setChargedProjectile (
    std::optional< ItemStack > projectile
) = 0
```





**Parameters:**


* `projectile` the projectile to set, or std::nullopt to clear 



**Exception:**


* `std::invalid_argument` if the projectile is empty 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/meta/crossbow_meta.h`

