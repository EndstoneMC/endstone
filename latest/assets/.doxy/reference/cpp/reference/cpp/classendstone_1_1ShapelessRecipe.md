

# Class endstone::ShapelessRecipe



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md)



[More...](#detailed-description)

* `#include <endstone/inventory/shapeless_recipe.h>`



Inherits the following classes: [endstone::CraftingRecipe](classendstone_1_1CraftingRecipe.md)






























































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ShapelessRecipe**](#function-shapelessrecipe) (RecipeId id, [**ItemStack**](classendstone_1_1ItemStack.md) result) <br> |
|  [**ShapelessRecipe**](classendstone_1_1ShapelessRecipe.md#function-shapelessrecipe) & | [**addIngredient**](#function-addingredient) ([**NotNull**](classendstone_1_1NotNull.md)&lt; [**RecipeChoice**](classendstone_1_1RecipeChoice.md) &gt; ingredient) <br> |
|  std::vector&lt; [**NotNull**](classendstone_1_1NotNull.md)&lt; [**RecipeChoice**](classendstone_1_1RecipeChoice.md) &gt; &gt; | [**getChoiceList**](#function-getchoicelist) () const<br> |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
| virtual bool | [**isInstanceOf**](#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |


## Public Functions inherited from endstone::CraftingRecipe

See [endstone::CraftingRecipe](classendstone_1_1CraftingRecipe.md)

| Type | Name |
| ---: | :--- |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](classendstone_1_1CraftingRecipe.md#function-getclassinfo) () override const<br> |
|  RecipeId | [**getId**](classendstone_1_1CraftingRecipe.md#function-getid) () const<br> |
| virtual [**ItemStack**](classendstone_1_1ItemStack.md) | [**getResult**](classendstone_1_1CraftingRecipe.md#function-getresult) () override const<br> |
| virtual bool | [**isInstanceOf**](classendstone_1_1CraftingRecipe.md#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |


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




























































































## Protected Functions inherited from endstone::CraftingRecipe

See [endstone::CraftingRecipe](classendstone_1_1CraftingRecipe.md)

| Type | Name |
| ---: | :--- |
|   | [**CraftingRecipe**](classendstone_1_1CraftingRecipe.md#function-craftingrecipe) (RecipeId id, [**ItemStack**](classendstone_1_1ItemStack.md) result) <br> |














## Detailed Description


Represents a shapeless recipe, where the arrangement of the ingredients on the crafting grid does not matter. 


    
## Public Functions Documentation




### function ShapelessRecipe 

```C++
inline endstone::ShapelessRecipe::ShapelessRecipe (
    RecipeId id,
    ItemStack result
) 
```



Create a shapeless recipe to craft the specified [**ItemStack**](classendstone_1_1ItemStack.md). The constructor merely determines the result and type; to set the actual recipe, you'll need to call the appropriate methods.




**Parameters:**


* `id` the unique recipe identifier 
* `result` The item you want the recipe to create. 



**Exception:**


* `std::invalid_argument` if the result is an empty item (air) 




        

<hr>



### function addIngredient 

```C++
inline ShapelessRecipe & endstone::ShapelessRecipe::addIngredient (
    NotNull < RecipeChoice > ingredient
) 
```



Adds the specified ingredient.




**Parameters:**


* `ingredient` The ingredient to add. 



**Returns:**

The changed recipe, so you can chain calls. 




**Exception:**


* `std::invalid_argument` if the recipe already has 9 ingredients 




        

<hr>



### function getChoiceList 

```C++
inline std::vector< NotNull < RecipeChoice > > endstone::ShapelessRecipe::getChoiceList () const
```



Get the list of ingredient choices.




**Returns:**

the ingredient choices 





        

<hr>



### function getClassInfo 

```C++
inline virtual ClassInfo endstone::ShapelessRecipe::getClassInfo () override const
```



Implements [*endstone::CraftingRecipe::getClassInfo*](classendstone_1_1CraftingRecipe.md#function-getclassinfo)


<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::ShapelessRecipe::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::CraftingRecipe::isInstanceOf*](classendstone_1_1CraftingRecipe.md#function-isinstanceof)


<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/shapeless_recipe.h`

