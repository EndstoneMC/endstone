

# Class endstone::RecipeChoice::PredicateChoice



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**RecipeChoice**](classendstone_1_1RecipeChoice.md) **>** [**PredicateChoice**](classendstone_1_1RecipeChoice_1_1PredicateChoice.md)



[More...](#detailed-description)

* `#include <endstone/inventory/recipe_choice.h>`



Inherits the following classes: [endstone::RecipeChoice](classendstone_1_1RecipeChoice.md)










































































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual [**ClassInfo**](classendstone_1_1ClassInfo.md) | [**getClassInfo**](#function-getclassinfo) () override const<br> |
| virtual bool | [**isInstanceOf**](#function-isinstanceof) ([**ClassInfo**](classendstone_1_1ClassInfo.md) target) override const<br> |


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


Represents a choice that will be valid only if an item matches the predicate of a server recipe, such as a Molang expression. 


    
## Public Functions Documentation




### function getClassInfo 

```C++
inline virtual ClassInfo endstone::RecipeChoice::PredicateChoice::getClassInfo () override const
```



Implements [*endstone::Object::getClassInfo*](classendstone_1_1Object.md#function-getclassinfo)


<hr>



### function isInstanceOf 

```C++
inline virtual bool endstone::RecipeChoice::PredicateChoice::isInstanceOf (
    ClassInfo target
) override const
```



Implements [*endstone::Object::isInstanceOf*](classendstone_1_1Object.md#function-isinstanceof)


<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/recipe_choice.h`

