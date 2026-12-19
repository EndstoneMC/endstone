

# Class endstone::CommandMap



[**ClassList**](annotated.md) **>** [**endstone**](namespaceendstone.md) **>** [**CommandMap**](classendstone_1_1CommandMap.md)



_Represents a command map that manages all commands of the_ [_**Server**_](classendstone_1_1Server.md) _._

* `#include <endstone/command/command_map.h>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**CommandMap**](#function-commandmap-13) () = default<br> |
|   | [**CommandMap**](#function-commandmap-23) (const CommandMap &) = delete<br> |
|   | [**CommandMap**](#function-commandmap-33) (CommandMap &&) = default<br> |
| virtual void | [**clearCommands**](#function-clearcommands) () = 0<br> |
| virtual bool | [**dispatch**](#function-dispatch) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**CommandSender**](classendstone_1_1CommandSender.md) &gt; & sender, std::string command\_line) const = 0<br>_Looks for the requested command and executes it if found._  |
| virtual [**Nullable**](classendstone_1_1Nullable.md)&lt; [**Command**](classendstone_1_1Command.md) &gt; | [**getCommand**](#function-getcommand) (std::string name) const = 0<br> |
|  CommandMap & | [**operator=**](#function-operator) (const CommandMap &) = delete<br> |
|  CommandMap & | [**operator=**](#function-operator_1) (CommandMap &&) = default<br> |
| virtual bool | [**registerCommand**](#function-registercommand-12) (const [**NotNull**](classendstone_1_1NotNull.md)&lt; [**Command**](classendstone_1_1Command.md) &gt; & command) = 0<br> |
|  bool | [**registerCommand**](#function-registercommand-22) (Args &&... args) <br> |
| virtual  | [**~CommandMap**](#function-commandmap) () = default<br> |




























## Public Functions Documentation




### function CommandMap [1/3]

```C++
endstone::CommandMap::CommandMap () = default
```




<hr>



### function CommandMap [2/3]

```C++
endstone::CommandMap::CommandMap (
    const CommandMap &
) = delete
```




<hr>



### function CommandMap [3/3]

```C++
endstone::CommandMap::CommandMap (
    CommandMap &&
) = default
```




<hr>



### function clearCommands 

```C++
virtual void endstone::CommandMap::clearCommands () = 0
```



Clears all registered commands. 


        

<hr>



### function dispatch 

_Looks for the requested command and executes it if found._ 
```C++
virtual bool endstone::CommandMap::dispatch (
    const NotNull < CommandSender > & sender,
    std::string command_line
) const = 0
```





**Parameters:**


* `sender` The command's sender 
* `command_line` command + arguments. Example: "/test abc 123" 



**Returns:**

returns false if no target is found, true otherwise. 





        

<hr>



### function getCommand 

```C++
virtual Nullable < Command > endstone::CommandMap::getCommand (
    std::string name
) const = 0
```



Gets the command registered to the specified name




**Parameters:**


* `name` Name of the command to retrieve 



**Returns:**

[**Command**](classendstone_1_1Command.md) with the specified name, or an empty handle if a command with that label doesn't exist 





        

<hr>



### function operator= 

```C++
CommandMap & endstone::CommandMap::operator= (
    const CommandMap &
) = delete
```




<hr>



### function operator= 

```C++
CommandMap & endstone::CommandMap::operator= (
    CommandMap &&
) = default
```




<hr>



### function registerCommand [1/2]

```C++
virtual bool endstone::CommandMap::registerCommand (
    const NotNull < Command > & command
) = 0
```



Registers a command.




**Parameters:**


* `command` the command to register 



**Returns:**

true on success, false if a command with the same name is already registered 





        

<hr>



### function registerCommand [2/2]

```C++
template<class T, class... Args>
inline bool endstone::CommandMap::registerCommand (
    Args &&... args
) 
```



Constructs a command of the given type and registers it.




**Template parameters:**


* `T` the type of command to construct 



**Parameters:**


* `args` the arguments to construct the command with 



**Returns:**

true on success, false if a command with the same name is already registered 





        

<hr>



### function ~CommandMap 

```C++
virtual endstone::CommandMap::~CommandMap () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/endstone/command/command_map.h`

