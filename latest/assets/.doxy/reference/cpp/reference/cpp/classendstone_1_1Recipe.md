

# Class endstone::Recipe



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**Recipe**](classendstone_1_1Recipe.md)



_Represents some type of crafting recipe._ 

* `#include <endstone/inventory/recipe.h>`



Inherits the following classes: [endstone::Object](classendstone_1_1Object.md)


Inherited by the following classes: [endstone::CookingRecipe](classendstone_1_1CookingRecipe.md),  [endstone::CraftingRecipe](classendstone_1_1CraftingRecipe.md)




















































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
| virtual [**ItemStack**](classendstone_1_1ItemStack.md) | [**getResult**](#function-getresult) () const = 0<br>_Get the result of this recipe._  |
| virtual bool | [**isInstanceOf**](#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |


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




### function getClassInfo 

```C++
inline virtual ClassInfo endstone::Recipe::getClassInfo () override const
```



Implements [*endstone::Object::getClassInfo*](classendstone_1_1Object.md#function-getclassinfo)


<hr>



### function getResult 

_Get the result of this recipe._ 
```C++
virtual ItemStack endstone::Recipe::getResult () const = 0
```





**Returns:**

The result stack 





        

<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::Recipe::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::Object::isInstanceOf*](classendstone_1_1Object.md#function-isinstanceof)


<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/recipe.h`

