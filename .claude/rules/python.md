---
paths:
  - "src/endstone/python/**"
  - "endstone/**"
---

# Python bindings and package

## Python code

- Keep files LF. On Windows a CRLF file makes ruff report every line, and `git status` then lists files whose `git diff --stat` shows no change.
- Install the wheel as a regular install, as `CLAUDE.md` does: an editable install leaves an in-tree `endstone/_python.pyd` that goes stale and shadows site-packages.

## Naming

- Name Python members `snake_case` and constants `UPPER_CASE`. Expose a no-argument getter/setter pair as a property, keeping the `is_` prefix for booleans; keep `get_`/`set_` methods only where the call takes arguments or acts. Properties and methods mirror the C++ getter's name.
- Give every `.def` explicit `snake_case` `py::arg("name")` names, with a trailing underscore for a Python keyword.

## Binding classes

- Give every new public class and property a binding in `src/endstone/python/*.cpp` that mirrors the C++ getter. Check the bound function is the right one: a method bound to its neighbour compiles.
- Bind a class with `py::class_<T, Bases...>(m, "Name", "doc")`; a type handed out as a handle takes the `py::smart_holder` holder.
- Bind a getter that returns one of the plain references in `rules/handles.md` with `py::return_value_policy::reference`.
- Bind a getter that returns a reference into its owner with `py::return_value_policy::reference_internal`.
- Pass a handle to a Python override by value, without `std::ref`: a `std::ref` argument is a borrow, valid only for the callback.
- Bind a method that takes or returns a handle directly: `type_caster.h` maps an empty `Nullable` to `None` and refuses `None` for a `NotNull`.
- Make a container a plugin edits in place, such as an event's block list, opaque with `ENDSTONE_PYTHON_MAKE_OPAQUE`, and bind it with the `bind_vector`, `bind_set` or `bind_map` of `endstone::python`, which stay safe when a loop changes the container.
- Pass a core object to Python as its bound public type: deduction from the core type picks the unbound type.
- Register a C++ base class before its subclasses, and every bound type before any signature that names it. A missing base makes `isinstance` disagree with the C++ hierarchy, a base registered after its derived class breaks `import endstone`, and a type named before registration makes stubgen fail on the raw C++ name. For mutually referencing classes, declare both `py::class_` objects before any `.def`.
- Give a new `Object` subclass its type identity: for an interface core implements, add `registerType<X>().base<Y>()` in `core/type.cpp`; for a header-only type, override `getClassInfo` and `isInstanceOf` inline. `poly.h` needs no entry, and `isinstance` fails for a type with neither.
- Bind every event with `bind_event<T, Base>(m, "Name", "doc")` in `event.cpp`, which adds `is_cancelled` and `cancel` when the event derives `ICancellable`.
- Add a new submodule in `endstone_python.cpp` with `def_submodule` and a one-line description.
- Bind a constant as `.def_property_readonly_static("NAME", [](const py::object &) { return X::Y; }, "doc")`.
- Bind an enum with `py::native_enum<T>(scope, "Name", "enum.Enum")`, ending with `.export_values().finalize()`:
  ```cpp
  py::native_enum<PlayerInteractEvent::Action>(player_interact_event, "Action", "enum.Enum")
      .value("LEFT_CLICK_BLOCK", PlayerInteractEvent::Action::LeftClickBlock)
      .value("RIGHT_CLICK_BLOCK", PlayerInteractEvent::Action::RightClickBlock)
      .export_values()
      .finalize();
  ```
- A registry type that compares equal to its id string hashes that string, because `__hash__` must agree with `__eq__`. Base both on the fully qualified `namespace:key` form, and parse a compared string as an `Identifier`.
- A custom `type_caster` throws the intended exception for an argument of the right type with a wrong value, and returns `false` only for a type mismatch, so overload resolution goes on.
- Bind a numeric default longer than 10 characters as `py::arg_v(name, value, "...")`, or the stub shows `...`.

## Trampolines and the GIL

- Derive every trampoline from `py::trampoline_self_life_support`.
- Name no trampoline override after a name bound as a property: `get_override` finds the property and recurses.
- Before binding a property on the native `Plugin`, check that no Python-side plugin metadata attribute (`commands`, `permissions`, ... in `endstone/plugin/__init__.py`) uses the name: a subclass's class attribute shadows the native property.
- In any trampoline or C++-originated call into Python that can run off the interpreter thread, take the GIL with `py::gil_scoped_acquire`.
- On disconnect, clear any `std::function` that holds a Python callable capturing its wrapper; the reference cycle is otherwise never collected.

## Stubs

- `ENDSTONE_GENERATE_STUBS` (ON by default) hangs the `endstone_stubs` target off `_python`, so every build that relinks the extension rewrites the `endstone/**/__init__.pyi` stubs and the `lazy_loader.attach` re-export lists in the package `__init__.py` files, and a generation failure fails the build.
- `scripts/stubgen.py` is the CMake driver (`--extension`, `--engine`, `--pattern-file`, `--source-dir`, `--work-dir`, supplied by CMake). It imports the extension from an empty staged `endstone` package, defines `Plugin` and `event_handler` from `plugin/__init__.py` and `event/__init__.py` with `ast`, grafts them into the extension as the flat `Plugin` and `event_handler`, runs the engine over each submodule under the public `endstone.<sub>` names, writes `__all__`, and rewrites the `lazy_loader.attach` lists. After a binding change, `git diff` shows only the addition.
- Commit the regenerated stubs with the change: `ci.yml` fails on a stale `.pyi` through `git diff --exit-code -- endstone/`. A stub showing an old docstring was generated against a stale `_python`.
- Pass `-DENDSTONE_GENERATE_STUBS=OFF` in every build tree but one per checkout: generation writes into the source tree, so two configured trees race.
- Put stub content with no pybind11 counterpart in `src/endstone/python/stubgen.pat`, in nanobind's pattern syntax (`\import`, `\from`, `\doc`). Patterns are `re.search`, so anchor each one; when a rename stops a pattern matching, the build fails and names it.
- Type a setter that accepts `None`, and a nullable return, as `X | None`.
- `src/endstone/python/stubgen.py` is nanobind's `stubgen.py` adapted to pybind11. Change the stub style in the driver, which subclasses `StubGen`, and change the engine only where pybind11 differs from nanobind. Verify a stubgen change by regenerating against the installed `_python` with `PYTHONSAFEPATH=1` and diffing against the tracked `.pyi`.
