---
paths:
  - "include/endstone/**"
  - "src/endstone/python/**"
---

# API docs

## Wording, both languages

- Take wording for an ambiguous or missing doc from the matching Paper Javadoc (https://jd.papermc.io/paper/; the version is part of the URL, and an old one serves stale wording) and from `src/endstone/core/`, adapted to Bedrock. Class names map one to one (`org.bukkit.block.Block` to `endstone::Block`, `org.bukkit.entity.Player` to `endstone::Player`), and so do method names (`getRelative`, `addScoreboardTag`).
- Document only limits and behaviour the code has. Add `@throws` only after reading the throw in `src/endstone/core/`, and document `@throws std::runtime_error` on server-thread-only mutators such as `Player::kick`.
- Translate Bukkit terms as `rules/api.md` maps them. In docs also `MapCursorCollection` becomes `std::vector<MapCursor>`, and `org.bukkit.*`, "Bukkit", "Java", `Region` and the Java `(Type)` suffix on method references go. `Player`, `Block`, `BlockState`, `Inventory`, `ItemMeta`, `ItemFactory`, `Scoreboard`, `Objective`, `Permission` and `Chunk` are real Endstone types; flag them only when the wording around them is Bukkit-specific.
- Write `nullptr` for a null pointer, and `std::nullopt`, "empty" or "no value" for a value type such as `std::string`, which cannot be null.
- Keep a terse, correct doc as it is.

## Doxygen in `include/endstone`

- Every new public method and class gets a doc. Write `/** ... */` blocks, starting with `@brief` and a first sentence ending in a period, which the reference shows as the summary; `mkdocs.yml` publishes through `mkdoxy` with no `JAVADOC_AUTOBRIEF`.
- Use only `@brief`, `@param`, `@tparam`, `@return`, `@note`, `@see`, `@throws` and `@deprecated`.
- Separate paragraphs with a blank ` *` line; leave the Bukkit-style `<p>` tags already in old code.
- Match `@param` names to the signature by editing the tag: parameter names are API surface, so a rename goes to the user.
- When a signature changes, add or drop `@param` and `@return`, including a return type changing to or from `void`. When behaviour changes, update the description so its first sentence ("Returns X", "Sets Y", "Checks whether ...") still states the postcondition.
- Give `@return` only to a function that returns a value; turn stray `@return` text on a `void` setter into a `@param` line or delete it. A setter returning a success flag gets an `@return` that says what the value means.
- In `@return`, describe what the value can be: a pointer may be null, a reference never is, and a `std::unique_ptr<Objective>` is an owner, not "a reference". "`@return The dimension.`" beats "`@return Dimension the dimension this block is in.`"
- Cross-references: a documented name with an uppercase letter auto-links when written bare, and a code span stops the link; an all-lowercase name needs `@ref`. A method needs `()` or a scope (`getType()`, `Block::setType()`, `Block#setType`), dropped only inside its own class; members are `Class::member_`; related pointers go in `@see Block::getType(), ItemFactory`.
- When the visible text must differ from the symbol, use `@link X text @endlink` or `@ref page "text"`. Convert leftover JavaDoc: `{@link Foo}` becomes `Foo`, `{@code x}` becomes `` `x` ``.
- Put literals, ids, keywords and values in backticks or `@c` (`` `minecraft:stone` ``, `@c true`, `` `endstone.broadcast.user` ``), and prefix `%` to stop an unwanted link, as in `%Material`.
- Document an inline definition on the declaration above it. Leave `include/endstone/detail.h` undocumented: it is utility code, not API.
- A new method's doc is a one-sentence summary ending in a period, optional detail, a `@param` per parameter, and `@return` unless `void`. A new class's doc is the summary plus, when useful, its invariants, lifetime and who owns instances.

## Docstrings in `src/endstone/python`

- Port the wording from the matching `include/endstone/` doc, adjusting for `snake_case` names and Python idioms (`True`, `False`, `None`, `RuntimeError` for `std::runtime_error`). The binding decides what is exposed; the header decides the wording.
- Give every `.def*()` and `py::class_` a docstring. A trivial no-argument method keeps a one-line docstring.
- Describe a property as a value in one paragraph: a read/write property says "Gets or sets ...", a trivial getter stays one line such as `"X-coordinate of this block."`, and the docstring leaves the property name out.
- Write a docstring longer than one line in Google style (`Args:`, `Returns:`, `Raises:`, the style mkdocstrings renders), mapping `@param` to `Args:`, `@return` to `Returns:` and `@throws` to `Raises:` with the exception the binding raises (`RuntimeError` for `std::runtime_error`).
- Write a multi-line docstring as a raw string `R"doc(...)doc"`, indented uniformly with spaces only, since pybind11 strips the common indent and warns on tabs. Pair every `R"doc(` with its `)doc"`: an unterminated one swallows the next `.def` and still compiles.
- Leave the raw indent in overloaded `.def()` docstrings: pybind11 joins overloads verbatim, so `help()` shows a 4-space indent, while the `.pyi` stub that IDEs and mkdocstrings read renders each overload correctly.
- Docstring prose is Markdown: single backticks around types, methods, parameters, ids, `True`/`None` and dotted paths, none around plain English, no RST double backticks, no Sphinx roles and no `` [`Foo`][] `` links; signature annotations link by themselves through `signature_crossrefs`. Fenced ` ```py ` blocks are for multi-line `Examples:` only.
- When the C++ doc has a note or example, add a `Note:` or `Example:` section; when a C++ enum member has a comment, give its `.value(NAME, X, "doc")` a docstring. Leave types to the signature annotations, and leave `__init__`, `__str__`, `__repr__`, `__hash__`, `__eq__` and `_`-prefixed internals undocumented.
- Write each docstring by reading the C++ and Python sides: choosing which methods get full docstrings takes judgment.

## Checks after a docs change

- Grep `include/endstone/` for Java leftovers and read each hit: `grep -rn "\bnull\b\|may be null\|return null\b\|, null otherwise" include/endstone/` and `grep -rn "\bMaterial\b\|MapCursorCollection\|org\.bukkit\|\bWorld\b" include/endstone/`.
- Find bindings with no docstring with `grep -rEn '\.def[^"]*\)(\s*;|\s*$)' src/endstone/python/`. An unmatched raw string fails to compile in `_python`: ask the user whether to build it now or defer it, then read one result in `help()`, such as `python -c "from endstone.block import Block; help(Block.get_relative)"`.
