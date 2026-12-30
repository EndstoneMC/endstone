

# Class endstone::RecipeChoice::ItemTypeChoice



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**RecipeChoice**](classendstone_1_1RecipeChoice.md) **>** [**ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md)



[More...](#detailed-description)

* `#include <endstone/inventory/recipe_choice.h>`



Inherits the following classes: [endstone::RecipeChoice](classendstone_1_1RecipeChoice.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ItemTypeChoice**](#function-itemtypechoice) (std::vector&lt; [**ItemTypeId**](namespaceendstone.md#typedef-itemtypeid) &gt; item\_types) <br> |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
|  std::vector&lt; [**ItemTypeId**](namespaceendstone.md#typedef-itemtypeid) &gt; | [**getItemTypes**](#function-getitemtypes) () const<br> |
| virtual bool | [**isInstanceOf**](#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |
| virtual bool | [**test**](#function-test) (const [**ItemStack**](classendstone_1_1ItemStack.md) & item) override const<br> |


## Public Functions inherited from endstone::RecipeChoice

See [endstone::RecipeChoice](classendstone_1_1RecipeChoice.md)

| Type | Name |
| ---: | :--- |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](classendstone_1_1RecipeChoice.md#function-getclassinfo) () override const<br> |
| virtual bool | [**isInstanceOf**](classendstone_1_1RecipeChoice.md#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |
| virtual bool | [**test**](classendstone_1_1RecipeChoice.md#function-test) (const [**ItemStack**](classendstone_1_1ItemStack.md) & item) const = 0<br> |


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
















































































## Detailed Description


Represents a choice that will be valid if the item type matches any of the item types in the set. 


    
## Public Functions Documentation




### function ItemTypeChoice 

```C++
inline explicit endstone::RecipeChoice::ItemTypeChoice::ItemTypeChoice (
    std::vector< ItemTypeId > item_types
) 
```



Creates a choice of item types.




**Parameters:**


* `item_types` the item types to match 



**Exception:**


* `std::invalid_argument` if there are no item types or one of them is air 




        

<hr>



### function getClassInfo 

```C++
inline virtual ClassInfo endstone::RecipeChoice::ItemTypeChoice::getClassInfo () override const
```



Implements [*endstone::Object::getClassInfo*](classendstone_1_1Object.md#function-getclassinfo)


<hr>



### function getItemTypes 

```C++
inline std::vector< ItemTypeId > endstone::RecipeChoice::ItemTypeChoice::getItemTypes () const
```



Gets the item types which satisfy this choice.




**Returns:**

the item types 





        

<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::RecipeChoice::ItemTypeChoice::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::Object::isInstanceOf*](classendstone_1_1Object.md#function-isinstanceof)


<hr>



### function test 

```C++
inline virtual bool endstone::RecipeChoice::ItemTypeChoice::test (
    const ItemStack & item
) override const
```



Checks whether an item satisfies this choice, ignoring its name and lore.


A choice read from one of the server's cooking recipes accepts a stack with enchantments or an item lock; every other choice rejects it.




**Parameters:**


* `item` the item to check 



**Returns:**

true if the item satisfies this choice 





        
Implements [*endstone::RecipeChoice::test*](classendstone_1_1RecipeChoice.md#function-test)


<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/recipe_choice.h`

