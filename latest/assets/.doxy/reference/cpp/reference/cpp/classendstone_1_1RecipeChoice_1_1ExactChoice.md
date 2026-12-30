

# Class endstone::RecipeChoice::ExactChoice



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**RecipeChoice**](classendstone_1_1RecipeChoice.md) **>** [**ExactChoice**](classendstone_1_1RecipeChoice_1_1ExactChoice.md)



[More...](#detailed-description)

* `#include <endstone/inventory/recipe_choice.h>`



Inherits the following classes: [endstone::RecipeChoice](classendstone_1_1RecipeChoice.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ExactChoice**](#function-exactchoice) (std::vector&lt; [**ItemStack**](classendstone_1_1ItemStack.md) &gt; choices) <br> |
|  std::vector&lt; [**ItemStack**](classendstone_1_1ItemStack.md) &gt; | [**getChoices**](#function-getchoices) () const<br> |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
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


Represents a choice that will be valid only if one of the stacks is matched by item type and data.


The NBT of these stacks is ignored. 


    
## Public Functions Documentation




### function ExactChoice 

```C++
inline explicit endstone::RecipeChoice::ExactChoice::ExactChoice (
    std::vector< ItemStack > choices
) 
```



Creates a choice of exact items.




**Parameters:**


* `choices` the items to match against 



**Exception:**


* `std::invalid_argument` if there are no items or one of them is air 




        

<hr>



### function getChoices 

```C++
inline std::vector< ItemStack > endstone::RecipeChoice::ExactChoice::getChoices () const
```



Gets the items which satisfy this choice.




**Returns:**

the items 





        

<hr>



### function getClassInfo 

```C++
inline virtual ClassInfo endstone::RecipeChoice::ExactChoice::getClassInfo () override const
```



Implements [*endstone::Object::getClassInfo*](classendstone_1_1Object.md#function-getclassinfo)


<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::RecipeChoice::ExactChoice::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::Object::isInstanceOf*](classendstone_1_1Object.md#function-isinstanceof)


<hr>



### function test 

```C++
inline virtual bool endstone::RecipeChoice::ExactChoice::test (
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

