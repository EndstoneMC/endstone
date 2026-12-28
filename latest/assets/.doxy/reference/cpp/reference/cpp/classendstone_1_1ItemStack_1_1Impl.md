

# Class endstone::ItemStack::Impl



[**ClassList**](annotated.md) **>** [**Impl**](classendstone_1_1ItemStack_1_1Impl.md)










































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual std::unique\_ptr&lt; Impl &gt; | [**clone**](#function-clone) () const = 0<br> |
| virtual int | [**getAmount**](#function-getamount) () const = 0<br> |
| virtual int | [**getData**](#function-getdata) () const = 0<br> |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**ItemMeta**](classendstone_1_1ItemMeta.md) &gt; | [**getItemMeta**](#function-getitemmeta) () const = 0<br> |
| virtual int | [**getMaxStackSize**](#function-getmaxstacksize) () const = 0<br> |
| virtual [**CompoundTag**](classendstone_1_1CompoundTag.md) | [**getNbt**](#function-getnbt) () const = 0<br> |
| virtual std::string | [**getTranslationKey**](#function-gettranslationkey) () const = 0<br> |
| virtual const [**ItemType**](classendstone_1_1ItemType.md) & | [**getType**](#function-gettype) () const = 0<br> |
| virtual bool | [**hasItemMeta**](#function-hasitemmeta) () const = 0<br> |
| virtual bool | [**isSimilar**](#function-issimilar) (const Impl & other) const = 0<br> |
| virtual bool | [**matchesItem**](#function-matchesitem) (const std::vector&lt; [**ItemStack**](classendstone_1_1ItemStack.md#function-itemstack-14) &gt; & items) const = 0<br> |
| virtual bool | [**matchesItemType**](#function-matchesitemtype) (const std::vector&lt; [**ItemTypeId**](namespaceendstone.md#typedef-itemtypeid) &gt; & item\_types) const = 0<br> |
| virtual void | [**setAmount**](#function-setamount) (int amount) = 0<br> |
| virtual void | [**setData**](#function-setdata) (int data) = 0<br> |
| virtual bool | [**setItemMeta**](#function-setitemmeta) (const [**Nullable**](classendstone_1_1Nullable.md)&lt; [**ItemMeta**](classendstone_1_1ItemMeta.md) &gt; & meta) = 0<br> |
| virtual void | [**setNbt**](#function-setnbt) (const [**CompoundTag**](classendstone_1_1CompoundTag.md) & nbt) = 0<br> |
| virtual void | [**setType**](#function-settype) ([**ItemTypeId**](namespaceendstone.md#typedef-itemtypeid) type) = 0<br> |
| virtual  | [**~Impl**](#function-impl) () = default<br> |




























## Public Functions Documentation




### function clone 

```C++
virtual std::unique_ptr< Impl > Impl::clone () const = 0
```




<hr>



### function getAmount 

```C++
virtual int Impl::getAmount () const = 0
```




<hr>



### function getData 

```C++
virtual int Impl::getData () const = 0
```




<hr>



### function getItemMeta 

```C++
virtual Nullable < ItemMeta > Impl::getItemMeta () const = 0
```




<hr>



### function getMaxStackSize 

```C++
virtual int Impl::getMaxStackSize () const = 0
```




<hr>



### function getNbt 

```C++
virtual CompoundTag Impl::getNbt () const = 0
```




<hr>



### function getTranslationKey 

```C++
virtual std::string Impl::getTranslationKey () const = 0
```




<hr>



### function getType 

```C++
virtual const ItemType & Impl::getType () const = 0
```




<hr>



### function hasItemMeta 

```C++
virtual bool Impl::hasItemMeta () const = 0
```




<hr>



### function isSimilar 

```C++
virtual bool Impl::isSimilar (
    const Impl & other
) const = 0
```




<hr>



### function matchesItem 

```C++
virtual bool Impl::matchesItem (
    const std::vector< ItemStack > & items
) const = 0
```




<hr>



### function matchesItemType 

```C++
virtual bool Impl::matchesItemType (
    const std::vector< ItemTypeId > & item_types
) const = 0
```




<hr>



### function setAmount 

```C++
virtual void Impl::setAmount (
    int amount
) = 0
```




<hr>



### function setData 

```C++
virtual void Impl::setData (
    int data
) = 0
```




<hr>



### function setItemMeta 

```C++
virtual bool Impl::setItemMeta (
    const Nullable < ItemMeta > & meta
) = 0
```




<hr>



### function setNbt 

```C++
virtual void Impl::setNbt (
    const CompoundTag & nbt
) = 0
```




<hr>



### function setType 

```C++
virtual void Impl::setType (
    ItemTypeId type
) = 0
```




<hr>



### function ~Impl 

```C++
virtual Impl::~Impl () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/inventory/item_stack.h`

