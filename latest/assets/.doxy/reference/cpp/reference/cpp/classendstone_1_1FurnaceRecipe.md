

# Class endstone::FurnaceRecipe



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**FurnaceRecipe**](classendstone_1_1FurnaceRecipe.md)



[More...](#detailed-description)

* `#include <endstone/inventory/furnace_recipe.h>`



Inherits the following classes: [endstone::CookingRecipe](classendstone_1_1CookingRecipe.md)






























































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**FurnaceRecipe**](#function-furnacerecipe) (RecipeId id, [**ItemStack**](classendstone_1_1ItemStack.md) result, [**NotNull**](classendstone_1_1NotNull.md)&lt; [**RecipeChoice**](classendstone_1_1RecipeChoice.md) &gt; input) <br> |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
| virtual bool | [**isInstanceOf**](#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |


## Public Functions inherited from endstone::CookingRecipe

See [endstone::CookingRecipe](classendstone_1_1CookingRecipe.md)

| Type | Name |
| ---: | :--- |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](classendstone_1_1CookingRecipe.md#function-getclassinfo) () override const<br> |
|  RecipeId | [**getId**](classendstone_1_1CookingRecipe.md#function-getid) () const<br> |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**RecipeChoice**](classendstone_1_1RecipeChoice.md) &gt; | [**getInputChoice**](classendstone_1_1CookingRecipe.md#function-getinputchoice) () const<br> |
| virtual [**ItemStack**](classendstone_1_1ItemStack.md) | [**getResult**](classendstone_1_1CookingRecipe.md#function-getresult) () override const<br> |
| virtual bool | [**isInstanceOf**](classendstone_1_1CookingRecipe.md#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |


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




























































































## Protected Functions inherited from endstone::CookingRecipe

See [endstone::CookingRecipe](classendstone_1_1CookingRecipe.md)

| Type | Name |
| ---: | :--- |
|   | [**CookingRecipe**](classendstone_1_1CookingRecipe.md#function-cookingrecipe) (RecipeId id, [**ItemStack**](classendstone_1_1ItemStack.md) result, [**NotNull**](classendstone_1_1NotNull.md)&lt; [**RecipeChoice**](classendstone_1_1RecipeChoice.md) &gt; input) <br> |














## Detailed Description


Represents a furnace recipe. 


    
## Public Functions Documentation




### function FurnaceRecipe 

```C++
inline endstone::FurnaceRecipe::FurnaceRecipe (
    RecipeId id,
    ItemStack result,
    NotNull < RecipeChoice > input
) 
```



Create a furnace recipe to cook the specified [**ItemStack**](classendstone_1_1ItemStack.md).




**Parameters:**


* `id` the unique recipe identifier 
* `result` The item you want the recipe to create. 
* `input` The input choice. 



**Exception:**


* `std::invalid_argument` if the result is an empty item (air) 




        

<hr>



### function getClassInfo 

```C++
inline virtual ClassInfo endstone::FurnaceRecipe::getClassInfo () override const
```



Implements [*endstone::CookingRecipe::getClassInfo*](classendstone_1_1CookingRecipe.md#function-getclassinfo)


<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::FurnaceRecipe::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::CookingRecipe::isInstanceOf*](classendstone_1_1CookingRecipe.md#function-isinstanceof)


<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/furnace_recipe.h`

