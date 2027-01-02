#!/usr/bin/env python3
# /// script
# requires-python = ">=3.11"
# dependencies = [
#     "ruff",
# ]
# ///

"""Regenerate endstone/**/__init__.pyi and the lazy.attach maps from a built _python extension.

Run automatically by the build; see src/endstone/python/CMakeLists.txt.
"""

import argparse
import ast
import collections.abc
import enum
import importlib
import importlib.util
import re
import shutil
import subprocess
import sys
import types
import typing
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent

# The extension renders as the public package; pybind11 knows it as endstone._python.
MODULE = "endstone._python"
PACKAGE = "endstone"

# Rewritten before imports are registered, so the stubs never import these.
ALIASES = {
    "collections.abc.Sequence": "list",
    "typing.SupportsFloat": "float",
    "typing.SupportsInt": "int",
}
ALIAS_RE = re.compile("|".join(re.escape(name) + r"\b" for name in ALIASES))
PYTHON_RE = re.compile(re.escape(MODULE) + r"\b")


def load_engine(path: Path) -> types.ModuleType:
    spec = importlib.util.spec_from_file_location("_endstone_stubgen", path)
    if spec is None or spec.loader is None:
        raise SystemExit(f"cannot load the stubgen engine from {path}")
    engine = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = engine
    spec.loader.exec_module(engine)
    return engine


def stage(extension: Path, work_dir: Path) -> Path:
    """Build a minimal import root holding an empty package and the fresh extension.

    Deliberately excludes the committed sources and .pyi (they would otherwise be
    an input to their own generation) and libendstone_runtime.so (the runtime
    segfaults outside a BDS process).
    """
    root = work_dir / PACKAGE
    if work_dir.exists():
        shutil.rmtree(work_dir)
    root.mkdir(parents=True)
    (root / "__init__.py").touch()
    shutil.copyfile(extension, root / extension.name)
    return work_dir


def run_source(path: Path, names: list, namespace: dict) -> dict:
    """Define the named top-level classes, functions and assignments of a hand-written module."""
    tree = ast.parse(path.read_text(encoding="utf-8"))

    def defined(node: ast.stmt) -> list:
        if isinstance(node, (ast.ClassDef, ast.FunctionDef)):
            return [node.name]
        if isinstance(node, ast.Assign):
            return [t.id for t in node.targets if isinstance(t, ast.Name)]
        return []

    tree.body = [node for node in tree.body if set(defined(node)) & set(names)]
    for node in ast.walk(tree):
        if isinstance(node, (ast.ClassDef, ast.FunctionDef)) and (doc := ast.get_docstring(node)) is not None:
            node.body[0].value.value = doc
    exec(compile(tree, str(path), "exec"), namespace)
    return namespace


def public_name(name: str) -> str:
    return PACKAGE + name[len(MODULE) :] if name == MODULE or name.startswith(MODULE + ".") else name


def functions_of(value: object) -> list:
    """The objects that carry the __module__ of a class member."""
    if type(value).__name__ in ("instancemethod", "staticmethod", "classmethod"):
        return [value.__func__]
    if isinstance(value, property) or type(value).__name__ == "pybind11_static_property":
        return [f for f in (value.fget, value.fset) if f is not None]
    return [value]


def publish_names(namespace: object, seen: set) -> None:
    """Point __module__ of the classes and functions of the extension at the public names."""
    for value in list(vars(namespace).values()):
        for obj in functions_of(value):
            if isinstance(obj, type):
                if id(obj) not in seen and obj.__module__.startswith(MODULE):
                    seen.add(id(obj))
                    obj.__module__ = public_name(obj.__module__)
                    publish_names(obj, seen)
            elif str(getattr(obj, "__module__", None)).startswith(MODULE):
                try:
                    obj.__module__ = public_name(obj.__module__)
                except (AttributeError, TypeError):
                    pass


def collect_modules(module: types.ModuleType, found: dict) -> dict:
    """Map the public name of the extension module and its submodules to the modules."""
    found[public_name(module.__name__)] = module
    for value in vars(module).values():
        if isinstance(value, types.ModuleType) and value.__name__.startswith(MODULE + "."):
            collect_modules(value, found)
    return found


def make_stubgen(engine: types.ModuleType, modules: dict):
    class StubGen(engine.StubGen):
        """nanobind's generator, presenting the extension in the style of the committed stubs."""

        def simplify_types(self, s: str) -> str:
            s = ALIAS_RE.sub(lambda m: ALIASES[m.group(0)], s)
            s = PYTHON_RE.sub(PACKAGE, s)
            return self.relative_names(super().simplify_types(self.import_public_names(s)))

        def __init__(self, *args, **kwargs):
            super().__init__(*args, **kwargs)
            self.scope: list = []

        def put_type(self, tp, name):
            self.scope.append(tp.__qualname__)
            try:
                super().put_type(tp, name)
            finally:
                self.scope.pop()

        def import_public_names(self, s: str) -> str:
            """Import a type of another endstone module by its bare name."""

            def replace(m: re.Match) -> str:
                parts = m.group(0).split(".")
                for i in range(len(parts) - 1, 0, -1):
                    module = ".".join(parts[:i])
                    if module not in modules:
                        continue
                    rest = parts[i:]
                    if module == self.module.__name__:
                        return m.group(0)
                    return ".".join([self.bind(module, rest[0]), *rest[1:]])
                return m.group(0)

            return re.sub(rf"(?<![\w.]){PACKAGE}(?:\.[^\d\W]\w*)+", replace, s)

        def relative_names(self, s: str) -> str:
            """Name a nested class from inside its enclosing class."""
            for scope in reversed(self.scope):
                s = re.sub(rf"(?<![\w.]){re.escape(scope)}\.(?=[^\d\W])", "", s)
            return s

        def bind(self, module, member=None, name=None, export=False):
            # The standard library is spelled out in full, as `typing.overload`
            if member is not None and module in ("typing", "typing_extensions", "collections.abc") and name is None:
                super().bind(module)
                return f"{module}.{member}"
            # A submodule of the stubbed package is a relative import of its own name
            if (
                member is None
                and name is not None
                and module in modules
                and self.module.__name__ == module.rpartition(".")[0]
            ):
                return super().bind(".", name, name)
            return super().bind(module, member, name, False)

        def type_str(self, tp):
            if typing.get_origin(tp) in (typing.Union, types.UnionType):
                return " | ".join(self.type_str(arg) for arg in typing.get_args(tp))
            return super().type_str(tp)

        def signature_str(self, s):
            result = super().signature_str(s)
            if s.return_annotation is s.empty:
                result += f" -> {self.bind('typing', 'Any')}"
            return result

        def put_nb_static_property(self, name, prop, parent=None):
            value = getattr(parent, name)
            text = self.expr_str(value if type(value) in (str, int, float, bool) else str(value), abbrev=False)
            self.write_ln(f"{name} = {text}")
            if prop.__doc__ and self.include_docstrings:
                self.put_docstr(prop.__doc__)
                self.write("\n")

        def put_value(self, value, name, parent=None, abbrev=True):
            if name == "__hash__" and value is None:
                return
            if (
                value is None
                or type(value) in (str, int, float, bool)
                or (isinstance(value, enum.Enum) and not isinstance(parent, enum.EnumType))
            ):
                self.write_ln(f"{name} = {self.expr_str(value, abbrev=False)}")
                doc = vars(value).get("__doc__") if isinstance(value, enum.Enum) else None
                if doc and self.include_docstrings:
                    self.put_docstr(doc)
                    self.write("\n")
            else:
                super().put_value(value, name, parent, abbrev)

    return StubGen


def exported_names(tree: ast.Module) -> list:
    """What the stub defines for its users: public definitions and relative imports."""
    names = set()
    for node in tree.body:
        if isinstance(node, (ast.FunctionDef, ast.ClassDef)):
            names.add(node.name)
        elif isinstance(node, ast.Assign):
            names.update(t.id for t in node.targets if isinstance(t, ast.Name))
        elif isinstance(node, ast.ImportFrom) and node.level > 0:
            names.update(alias.asname or alias.name for alias in node.names)
    return sorted(n for n in names if not n.startswith("_") or n.startswith("__"))


def compact(stub: str) -> str:
    """Drop the blank lines between plain assignments and between a class docstring and the definition after it."""
    drop = set()
    for node in ast.walk(ast.parse(stub)):
        body = getattr(node, "body", None)
        if not isinstance(body, list):
            continue
        for a, b in zip(body, body[1:]):
            if isinstance(a, (ast.Assign, ast.AnnAssign)) and isinstance(b, (ast.Assign, ast.AnnAssign)):
                drop.update(range(a.end_lineno + 1, b.lineno))
            elif isinstance(node, ast.ClassDef) and a is body[0] and is_docstring(a):
                if isinstance(b, (ast.FunctionDef, ast.ClassDef)):
                    drop.update(range(a.end_lineno + 1, min([b.lineno, *(d.lineno for d in b.decorator_list)])))
    kept = "".join(line for number, line in enumerate(stub.splitlines(keepends=True), 1) if number not in drop)
    return re.sub(r"(class [^\n]*:)\n +pass\n", r"\1 ...\n", kept)


def is_docstring(node: ast.stmt) -> bool:
    return isinstance(node, ast.Expr) and isinstance(node.value, ast.Constant) and isinstance(node.value.value, str)


def add_all(stub: str, names: list) -> str:
    """Insert __all__ after the imports."""
    tree = ast.parse(stub)
    imports = (ast.Import, ast.ImportFrom)
    first = next((n for n in tree.body if not isinstance(n, imports) and not is_docstring(n)), None)
    items = "".join(f'    "{name}",\n' for name in names)
    block = f"__all__ = [\n{items}]\n\n"
    if first is None:
        return stub.rstrip() + "\n\n" + block
    lines = stub.splitlines(keepends=True)
    start = first.lineno - 1
    return "".join(lines[:start]) + block + "".join(lines[start:])


def bound_names(tree: ast.Module) -> set:
    """Names the module body binds itself; these must stay out of the attach map."""
    names = set()
    for node in tree.body:
        if isinstance(node, (ast.Import, ast.ImportFrom)):
            names.update(alias.asname or alias.name.split(".")[0] for alias in node.names)
        elif isinstance(node, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)):
            names.add(node.name)
        elif isinstance(node, ast.Assign):
            names.update(t.id for t in node.targets if isinstance(t, ast.Name))
    return names


def write_if_changed(path: Path, data: bytes) -> bool:
    if path.exists() and path.read_bytes() == data:
        return False
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    return True


def rewrite_attach(path: Path, key: str, names: list) -> None:
    """Replace submod_attrs[key] in a lazy.attach call, leaving the rest of the file alone."""
    raw = path.read_bytes()
    tree = ast.parse(raw)
    node = None
    for call in ast.walk(tree):
        if not (isinstance(call, ast.Call) and getattr(call.func, "attr", None) == "attach"):
            continue
        for kw in call.keywords:
            if kw.arg != "submod_attrs" or not isinstance(kw.value, ast.Dict):
                continue
            for k, v in zip(kw.value.keys, kw.value.values):
                if isinstance(k, ast.Constant) and k.value == key and isinstance(v, ast.List):
                    node = v
    if node is None:
        raise SystemExit(f"{path}: no lazy.attach(submod_attrs={{{key!r}: [...]}}) to update")

    names = sorted(set(names) - bound_names(tree))
    # col_offset is a byte offset into the line.
    offsets = [0]
    for line in raw.splitlines(keepends=True):
        offsets.append(offsets[-1] + len(line))
    start = offsets[node.lineno - 1] + node.col_offset
    end = offsets[node.end_lineno - 1] + node.end_col_offset
    # No trailing comma, so ruff format keeps short lists on one line.
    body = ", ".join(f'"{name}"' for name in names)
    write_if_changed(path, raw[:start] + f"[{body}]".encode() + raw[end:])


def run_ruff(source_dir: Path, args: list) -> None:
    cmd = [sys.executable, "-m", "ruff", *args]
    result = subprocess.run(cmd, cwd=source_dir, capture_output=True, text=True)
    if result.returncode != 0:
        sys.stderr.write(result.stdout + result.stderr)
        raise SystemExit(f"{' '.join(cmd)} failed with exit code {result.returncode}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--extension", type=Path, required=True, help="the built _python extension module")
    parser.add_argument("--engine", type=Path, default=REPO_ROOT / "src/endstone/python/stubgen.py")
    parser.add_argument("--pattern-file", type=Path, default=REPO_ROOT / "src/endstone/python/stubgen.pat")
    parser.add_argument("--source-dir", type=Path, default=REPO_ROOT)
    parser.add_argument("--work-dir", type=Path, default=REPO_ROOT / "build/stubgen")
    opt = parser.parse_args()

    engine = load_engine(opt.engine)
    patterns = engine.load_pattern_file(str(opt.pattern_file))

    import_root = stage(opt.extension, opt.work_dir)
    sys.path = [str(import_root)] + [p for p in sys.path if Path(p or ".").resolve() != opt.source_dir.resolve()]

    extension = importlib.import_module(MODULE)

    modules = collect_modules(extension, {})
    # What the extension itself provides, before anything is grafted in.
    provided = {name: set(vars(module)) for name, module in modules.items()}

    seen: set = set()
    for module in modules.values():
        publish_names(module, seen)

    # Plugin is the hand-written subclass, presented flat: its own members first,
    # then everything it inherits from the binding it replaces.
    binding = modules["endstone.plugin"].Plugin
    plugin_namespace = {**vars(modules["endstone.plugin"]), "__name__": "endstone.plugin", "_Plugin": binding}
    plugin_source = run_source(opt.source_dir / "endstone/plugin/__init__.py", ["Plugin"], plugin_namespace)["Plugin"]
    members = {k: v for k, v in vars(plugin_source).items() if k not in ("__dict__", "__weakref__", "__doc__")}
    for key, value in vars(binding).items():
        members.setdefault(key, value)
    members["__init__"] = vars(binding)["__init__"]
    members["__doc__"] = binding.__doc__
    members["__module__"] = "endstone.plugin"
    modules["endstone.plugin"].Plugin = type("Plugin", (), members)
    event_namespace = {
        **vars(modules["endstone.event"]),
        "__name__": "endstone.event",
        "Callable": collections.abc.Callable,
        "Iterable": collections.abc.Iterable,
        "TypeVar": typing.TypeVar,
        "overload": typing.overload,
    }
    modules["endstone.event"].event_handler = run_source(
        opt.source_dir / "endstone/event/__init__.py", ["_F", "event_handler"], event_namespace
    )["event_handler"]
    # The overloads of event_handler name a TypeVar the stub does not define.
    typing.clear_overloads()

    for name, module in modules.items():
        module.__name__ = name

    stub_gen = make_stubgen(engine, modules)
    attach = {}
    for name, module in modules.items():
        sg = stub_gen(module, patterns=patterns)
        sg.put(module)
        stub = compact(sg.get())
        exports = exported_names(ast.parse(stub))
        directory = opt.source_dir.joinpath(*name.split("."))
        write_if_changed(directory / "__init__.pyi", add_all(stub, exports).encode())
        key = MODULE.rpartition(".")[2] if module is extension else name.rpartition(".")[2]
        attach[directory / "__init__.py"] = (key, [n for n in exports if n in provided[name]])

    unmatched = [p.query.pattern for p in patterns if not p.matches]
    if unmatched:
        raise SystemExit(f"{opt.pattern_file}: pattern(s) never matched, binding renamed?\n  " + "\n  ".join(unmatched))

    for path, (key, exported) in attach.items():
        rewrite_attach(path, key, exported)

    stubs = sorted(str(p.relative_to(opt.source_dir)) for p in (opt.source_dir / PACKAGE).rglob("__init__.pyi"))
    run_ruff(opt.source_dir, ["format", *stubs, *sorted(str(p.relative_to(opt.source_dir)) for p in attach)])
    run_ruff(opt.source_dir, ["check", "--select", "I,E,F", "--ignore", "E501", "--fix", *stubs])


if __name__ == "__main__":
    main()
