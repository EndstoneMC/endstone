

# Class endstone::CookingRecipe



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**CookingRecipe**](classendstone_1_1CookingRecipe.md)



[More...](#detailed-description)

* `#include <endstone/inventory/cooking_recipe.h>`



Inherits the following classes: [endstone::Recipe](classendstone_1_1Recipe.md)


Inherited by the following classes: [endstone::BlastingRecipe](classendstone_1_1BlastingRecipe.md),  [endstone::CampfireRecipe](classendstone_1_1CampfireRecipe.md),  [endstone::FurnaceRecipe](classendstone_1_1FurnaceRecipe.md),  [endstone::SmokingRecipe](classendstone_1_1SmokingRecipe.md)








































































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
|  RecipeId | [**getId**](#function-getid) () const<br> |
|  [**NotNull**](classendstone_1_1NotNull.md)&lt; [**RecipeChoice**](classendstone_1_1RecipeChoice.md) &gt; | [**getInputChoice**](#function-getinputchoice) () const<br> |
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
|   | [**CookingRecipe**](#function-cookingrecipe) (RecipeId id, [**ItemStack**](classendstone_1_1ItemStack.md) result, [**NotNull**](classendstone_1_1NotNull.md)&lt; [**RecipeChoice**](classendstone_1_1RecipeChoice.md) &gt; input) <br> |












## Detailed Description


Represents a cooking recipe. 


    
## Public Functions Documentation




### function getClassInfo 

```C++
inline virtual ClassInfo endstone::CookingRecipe::getClassInfo () override const
```



Implements [*endstone::Object::getClassInfo*](classendstone_1_1Object.md#function-getclassinfo)


<hr>



### function getId 

```C++
inline RecipeId endstone::CookingRecipe::getId () const
```



Get the identifier of this recipe.




**Returns:**

the identifier of this recipe 





        

<hr>



### function getInputChoice 

```C++
inline NotNull < RecipeChoice > endstone::CookingRecipe::getInputChoice () const
```



Get the input choice.




**Returns:**

the input choice 





        

<hr>



### function getResult 

```C++
inline virtual ItemStack endstone::CookingRecipe::getResult () override const
```



Get the result of this recipe.




**Returns:**

The result stack 





        
Implements [*endstone::Recipe::getResult*](classendstone_1_1Recipe.md#function-getresult)


<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::CookingRecipe::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::Object::isInstanceOf*](classendstone_1_1Object.md#function-isinstanceof)


<hr>
## Protected Functions Documentation




### function CookingRecipe 

```C++
inline endstone::CookingRecipe::CookingRecipe (
    RecipeId id,
    ItemStack result,
    NotNull < RecipeChoice > input
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/cooking_recipe.h`

