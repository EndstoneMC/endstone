

# Class endstone::ShapedRecipe



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**ShapedRecipe**](classendstone_1_1ShapedRecipe.md)



[More...](#detailed-description)

* `#include <endstone/inventory/shaped_recipe.h>`



Inherits the following classes: [endstone::CraftingRecipe](classendstone_1_1CraftingRecipe.md)






























































































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ShapedRecipe**](#function-shapedrecipe) (RecipeId id, [**ItemStack**](classendstone_1_1ItemStack.md) result) <br> |
|  std::map&lt; char, [**Nullable**](classendstone_1_1Nullable.md)&lt; [**RecipeChoice**](classendstone_1_1RecipeChoice.md) &gt; &gt; | [**getChoiceMap**](#function-getchoicemap) () const<br> |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
|  std::vector&lt; std::string &gt; | [**getShape**](#function-getshape) () const<br> |
| virtual bool | [**isInstanceOf**](#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |
|  [**ShapedRecipe**](classendstone_1_1ShapedRecipe.md#function-shapedrecipe) & | [**setIngredient**](#function-setingredient) (char key, [**NotNull**](classendstone_1_1NotNull.md)&lt; [**RecipeChoice**](classendstone_1_1RecipeChoice.md) &gt; ingredient) <br> |
|  [**ShapedRecipe**](classendstone_1_1ShapedRecipe.md#function-shapedrecipe) & | [**shape**](#function-shape) (std::vector&lt; std::string &gt; rows) <br> |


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


Represents a shaped (ie normal) crafting recipe. 


    
## Public Functions Documentation




### function ShapedRecipe 

```C++
inline endstone::ShapedRecipe::ShapedRecipe (
    RecipeId id,
    ItemStack result
) 
```



Create a shaped recipe to craft the specified [**ItemStack**](classendstone_1_1ItemStack.md). The constructor merely determines the result and type; to set the actual recipe, you'll need to call the appropriate methods.




**Parameters:**


* `id` the unique recipe identifier 
* `result` The item you want the recipe to create. 



**Exception:**


* `std::invalid_argument` if the result is an empty item (air) 




        

<hr>



### function getChoiceMap 

```C++
inline std::map< char, Nullable < RecipeChoice > > endstone::ShapedRecipe::getChoiceMap () const
```



Get a copy of the choice map.




**Returns:**

The mapping of character to ingredients, null for a character with no ingredient set. 





        

<hr>



### function getClassInfo 

```C++
inline virtual ClassInfo endstone::ShapedRecipe::getClassInfo () override const
```



Implements [*endstone::CraftingRecipe::getClassInfo*](classendstone_1_1CraftingRecipe.md#function-getclassinfo)


<hr>



### function getShape 

```C++
inline std::vector< std::string > endstone::ShapedRecipe::getShape () const
```



Get the shape.




**Returns:**

The recipe's shape. 





        

<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::ShapedRecipe::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::CraftingRecipe::isInstanceOf*](classendstone_1_1CraftingRecipe.md#function-isinstanceof)


<hr>



### function setIngredient 

```C++
inline ShapedRecipe & endstone::ShapedRecipe::setIngredient (
    char key,
    NotNull < RecipeChoice > ingredient
) 
```



Sets the [**RecipeChoice**](classendstone_1_1RecipeChoice.md) that a character in the recipe shape refers to.


Note that before an ingredient can be set, the recipe's shape must be defined with [**shape()**](classendstone_1_1ShapedRecipe.md#function-shape).




**Parameters:**


* `key` The character that represents the ingredient in the shape. 
* `ingredient` The ingredient. 



**Returns:**

The changed recipe, so you can chain calls. 




**Exception:**


* `std::invalid_argument` if the key is a space character or does not appear in the shape 




        

<hr>



### function shape 

```C++
inline ShapedRecipe & endstone::ShapedRecipe::shape (
    std::vector< std::string > rows
) 
```



Set the shape of this recipe to the specified rows. Each character represents a different ingredient; excluding space characters, which must be empty, exactly what each character represents is set separately. The first row supplied corresponds with the upper most part of the recipe on the workbench.




**Parameters:**


* `rows` The rows of the recipe (up to 3 rows). 



**Returns:**

The changed recipe, so you can chain calls. 




**Exception:**


* `std::invalid_argument` if the rows are not 1 to 3 rows of 1 to 3 characters, all of the same length 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/shaped_recipe.h`

