

# Class endstone::CraftingRecipe



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**CraftingRecipe**](classendstone_1_1CraftingRecipe.md)



[More...](#detailed-description)

* `#include <endstone/inventory/crafting_recipe.h>`



Inherits the following classes: [endstone::Recipe](classendstone_1_1Recipe.md)


Inherited by the following classes: [endstone::ShapedRecipe](classendstone_1_1ShapedRecipe.md),  [endstone::ShapelessRecipe](classendstone_1_1ShapelessRecipe.md)








































































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
|  RecipeId | [**getId**](#function-getid) () const<br> |
| virtual [**ItemStack**](classendstone_1_1ItemStack.md) | [**getResult**](#function-getresult) () override const<br> |
| virtual bool | [**isInstanceOf**](#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |


## Public Functions inherited from endstone::Recipe

See [endstone::Recipe](classendstone_1_1Recipe.md)

| Type | Name |
| ---: | :--- |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](classendstone_1_1Recipe.md#function-getclassinfo) () override const<br> |
| virtual [**ItemStack**](classendstone_1_1ItemStack.md) | [**getResult**](classendstone_1_1Recipe.md#function-getresult) () const = 0<br>_Get the result of this recipe._  |
| virtual bool | [**isInstanceOf**](classendstone_1_1Recipe.md#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |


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




































































## Protected Functions

| Type | Name |
| ---: | :--- |
|   | [**CraftingRecipe**](#function-craftingrecipe) (RecipeId id, [**ItemStack**](classendstone_1_1ItemStack.md) result) <br> |












## Detailed Description


Represents a shaped or shapeless crafting recipe. 


    
## Public Functions Documentation




### function getClassInfo 

```C++
inline virtual ClassInfo endstone::CraftingRecipe::getClassInfo () override const
```



Implements [*endstone::Object::getClassInfo*](classendstone_1_1Object.md#function-getclassinfo)


<hr>



### function getId 

```C++
inline RecipeId endstone::CraftingRecipe::getId () const
```



Get the identifier of this recipe.




**Returns:**

the identifier of this recipe 





        

<hr>



### function getResult 

```C++
inline virtual ItemStack endstone::CraftingRecipe::getResult () override const
```



Get the result of this recipe.




**Returns:**

The result stack 





        
Implements [*endstone::Recipe::getResult*](classendstone_1_1Recipe.md#function-getresult)


<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::CraftingRecipe::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::Object::isInstanceOf*](classendstone_1_1Object.md#function-isinstanceof)


<hr>
## Protected Functions Documentation




### function CraftingRecipe 

```C++
inline endstone::CraftingRecipe::CraftingRecipe (
    RecipeId id,
    ItemStack result
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/crafting_recipe.h`

