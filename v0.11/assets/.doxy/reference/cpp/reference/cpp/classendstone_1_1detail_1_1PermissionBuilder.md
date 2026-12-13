

# Class endstone::detail::PermissionBuilder



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**detail**](namespaceendstone_1_1detail.md) **>** [**PermissionBuilder**](classendstone_1_1detail_1_1PermissionBuilder.md)










































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**PermissionBuilder**](#function-permissionbuilder) (std::string name) <br> |
|  [**Permission**](classendstone_1_1Permission.md) | [**build**](#function-build) ([**PermissionDefault**](namespaceendstone.md#enum-permissiondefault) fallback=Permission::DefaultPermission) const<br> |
|  PermissionBuilder & | [**children**](#function-children) (const std::string & name, bool value) <br> |
|  PermissionBuilder & | [**default\_**](#function-default_) ([**PermissionDefault**](namespaceendstone.md#enum-permissiondefault) default\_value) <br> |
|  PermissionBuilder & | [**description**](#function-description) (std::string description) <br> |




























## Public Functions Documentation




### function PermissionBuilder 

```C++
inline explicit endstone::detail::PermissionBuilder::PermissionBuilder (
    std::string name
) 
```




<hr>



### function build 

```C++
inline Permission endstone::detail::PermissionBuilder::build (
    PermissionDefault fallback=Permission::DefaultPermission
) const
```




<hr>



### function children 

```C++
inline PermissionBuilder & endstone::detail::PermissionBuilder::children (
    const std::string & name,
    bool value
) 
```




<hr>



### function default\_ 

```C++
inline PermissionBuilder & endstone::detail::PermissionBuilder::default_ (
    PermissionDefault default_value
) 
```




<hr>



### function description 

```C++
inline PermissionBuilder & endstone::detail::PermissionBuilder::description (
    std::string description
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/plugin/plugin.h`

