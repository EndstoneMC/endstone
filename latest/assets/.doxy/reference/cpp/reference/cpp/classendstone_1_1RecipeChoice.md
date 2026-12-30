

# Class endstone::RecipeChoice



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**RecipeChoice**](classendstone_1_1RecipeChoice.md)



[More...](#detailed-description)

* `#include <endstone/inventory/recipe_choice.h>`



Inherits the following classes: [endstone::Object](classendstone_1_1Object.md)


Inherited by the following classes: [endstone::RecipeChoice::ExactChoice](classendstone_1_1RecipeChoice_1_1ExactChoice.md),  [endstone::RecipeChoice::ItemTypeChoice](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md),  [endstone::RecipeChoice::PredicateChoice](classendstone_1_1RecipeChoice_1_1PredicateChoice.md)










## Classes

| Type | Name |
| ---: | :--- |
| class | [**ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md) <br> |
| class | [**ItemTypeChoice**](classendstone_1_1RecipeChoice_1_1ItemTypeChoice.md) <br> |
| class | [**PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md) <br> |










































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
| virtual bool | [**isInstanceOf**](#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |
| virtual bool | [**test**](#function-test) (const [**ItemStack**](classendstone_1_1ItemStack.md) & item) const = 0<br> |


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


Represents a potential item match within a recipe.


All choices within a recipe must be satisfied for it to be craftable. 


    
## Public Functions Documentation




### function getClassInfo 

```C++
inline virtual ClassInfo endstone::RecipeChoice::getClassInfo () override const
```



Implements [*endstone::Object::getClassInfo*](classendstone_1_1Object.md#function-getclassinfo)


<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::RecipeChoice::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::Object::isInstanceOf*](classendstone_1_1Object.md#function-isinstanceof)


<hr>



### function test 

```C++
virtual bool endstone::RecipeChoice::test (
    const ItemStack & item
) const = 0
```



Checks whether an item satisfies this choice, ignoring its name and lore.


A choice read from one of the server's cooking recipes accepts a stack with enchantments or an item lock; every other choice rejects it.




**Parameters:**


* `item` the item to check 



**Returns:**

true if the item satisfies this choice 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/recipe_choice.h`

