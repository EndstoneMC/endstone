---
paths:
  - "include/endstone/**"
  - "src/endstone/**"
---

# Handles

## Signatures

- Hand out `Server`, `PluginManager`, `Scheduler`, `ServiceManager`, `ItemFactory`, `Language`, the ban lists, plugin loaders and loggers as plain references.
- Hand a plugin every other object it can keep as `NotNull<T>` or `Nullable<T>`, alone or in a container; a value type stays a value.
- Take a handle by value in a virtual plugin authors override and in a callback type plugin authors write out, and by `const &` in what plugins only call.
- Return `Nullable`, `std::optional` or `false` for normal absence, also where Paper says to check `hasX()` before `getX()` throws.
- A getter Paper marks `@NotNull` stays `NotNull` and throws when it has no object to return.

## Holding and converting

- Hold an API object plugins get as handles in a `NotNull`, `Nullable` or `WeakReference`; keep a `std::shared_ptr` only where a handle cannot fit, such as a pybind11 caster member.
- In a child its parent owns, hold the parent as a plain reference or a `WeakReference`; a `NotNull` there forms a cycle.
- Compare a handle directly with a handle, a raw pointer or `nullptr`, with no `&*h` or `get().get()`.
- Turn a `Nullable` into a `NotNull` with `value()`, which throws when empty, or with `NotNull(x)` right after testing `x`; where the empty case needs its own message, as in a getter over a `WeakReference`, `checkState` it first.
- Building a `NotNull` from a null `std::shared_ptr` checks nothing, so keep Paper's null-argument check as `checkArgument(x != nullptr, "X cannot be null")`.
- Reach an API object's BDS object by casting it to its `endstone::core` class, as Paper casts to `CraftEntity`.
- Narrow a handle with `as<U>()` and test the result; keep `cast<U>()` for a type known by construction.
- Derive `Object` where a reference or `this` must turn back into a handle, or where the type is narrowed with `is<U>()`/`as<U>()`, and only once a `std::shared_ptr` owns every instance.
