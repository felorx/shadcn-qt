"""Generate the component reference page from the widget sources.

The page lists every public widget with the component id it registers, the
Designer properties it exposes, and the variant vocabularies it accepts. It is
produced from the source AST so it needs no Qt binding, which keeps the drift
check in CI usable from a plain Python environment.

Usage::

    python tools/generate_component_reference.py            # rewrite the page
    python tools/generate_component_reference.py --check    # fail on drift
"""

from __future__ import annotations

import argparse
import ast
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
WIDGETS = ROOT / "packages" / "python" / "shadcn_qt" / "widgets"
PAGE = ROOT / "apps" / "docs" / "components" / "reference.md"
CPP_SRC = ROOT / "packages" / "cpp" / "shadcn_qt" / "src"

HEADER = """\
# Component reference

Every public widget registers a component id, may expose Qt Designer
properties, and documents its variant vocabulary below. This page is generated
from the widget sources by `tools/generate_component_reference.py`; run that
script after changing a widget's properties.

Property columns show the Python property name; in Qt Designer the same value
appears with the same spelling. The C++ column names the class that carries the
same component id in the CMake package, and the script fails when a Python
widget has no C++ counterpart or the other way round.
"""


def _call_name(node: ast.AST) -> str:
    if isinstance(node, ast.Call):
        function = node.func
        if isinstance(function, ast.Name):
            return function.id
        if isinstance(function, ast.Attribute):
            return function.attr
    return ""


def _component_id(klass: ast.ClassDef) -> str:
    for node in ast.walk(klass):
        if _call_name(node) == "initialize_component":
            if len(node.args) >= 2 and isinstance(node.args[1], ast.Constant):
                return str(node.args[1].value)
        if _call_name(node) == "setProperty":
            args = node.args
            if (
                len(args) >= 2
                and isinstance(args[0], ast.Constant)
                and args[0].value == "shadcn_qt_component"
                and isinstance(args[1], ast.Constant)
            ):
                return str(args[1].value)
    return ""


def _properties(klass: ast.ClassDef) -> list[str]:
    names = []
    for node in klass.body:
        if not isinstance(node, ast.Assign) or len(node.targets) != 1:
            continue
        target = node.targets[0]
        if not isinstance(target, ast.Name):
            continue
        if _call_name(node.value) == "qt_property":
            names.append(target.id)
    return names


def _vocabulary(klass: ast.ClassDef) -> str:
    for node in klass.body:
        if not isinstance(node, ast.Assign) or len(node.targets) != 1:
            continue
        target = node.targets[0]
        if not isinstance(target, ast.Name) or target.id != "VARIANTS":
            continue
        try:
            values = ast.literal_eval(node.value)
        except ValueError:
            continue
        return ", ".join(f"`{value}`" for value in values)
    return ""


def _docstring(klass: ast.ClassDef) -> str:
    text = ast.get_docstring(klass) or ""
    return text.strip().splitlines()[0] if text.strip() else ""


def _bases(klass: ast.ClassDef) -> list[str]:
    return [base.id for base in klass.bases if isinstance(base, ast.Name)]


def _resolve_id(klass: ast.ClassDef, classes: dict, depth: int = 0) -> str:
    component = _component_id(klass)
    if component or depth > 5:
        return component
    for base in _bases(klass):
        parent = classes.get(base)
        if parent is not None:
            component = _resolve_id(parent, classes, depth + 1)
            if component:
                return component
    return ""


def _resolve_properties(klass: ast.ClassDef, classes: dict, depth: int = 0) -> list[str]:
    names = _properties(klass)
    if depth > 5:
        return names
    for base in _bases(klass):
        parent = classes.get(base)
        if parent is not None:
            for name in _resolve_properties(parent, classes, depth + 1):
                if name not in names:
                    names.append(name)
    return names


def _public_names() -> set[str]:
    tree = ast.parse((WIDGETS / "__init__.py").read_text(encoding="utf-8"))
    names: set[str] = set()
    for node in tree.body:
        if isinstance(node, ast.Assign) and len(node.targets) == 1:
            target = node.targets[0]
            if isinstance(target, ast.Name) and target.id == "__all__":
                try:
                    names = set(ast.literal_eval(node.value))
                except ValueError:
                    names = set()
    return names


def _ctor_span(text: str, klass: str) -> str:
    """Return the constructor body of ``klass`` so nested helpers are ignored."""
    marker = text.find(f"{klass}::{klass}(")
    if marker < 0:
        return ""
    brace = text.find("{", marker)
    if brace < 0:
        return ""
    depth = 0
    for index in range(brace, len(text)):
        char = text[index]
        if char == "{":
            depth += 1
        elif char == "}":
            depth -= 1
            if depth == 0:
                return text[brace : index + 1]
    return text[brace:]


_CPP_STRING = re.compile(r'QStringLiteral\("([a-z0-9-]+)"\)')
_CPP_MARKERS = (
    "tagComponent(",
    "setComponentId(",
    'setProperty("shadcn_qt_component"',
)


def _cpp_ids(span: str) -> list[str]:
    """Ids passed to the tagging helpers, in the order they appear."""
    ids: list[str] = []
    for marker in _CPP_MARKERS:
        index = span.find(marker)
        while index >= 0:
            match = _CPP_STRING.search(span, index)
            if match is not None:
                ids.append(match.group(1))
            index = span.find(marker, index + len(marker))
    return ids


def _cpp_classes() -> dict[str, str]:
    """Map component id -> C++ class name, read from the widget constructors."""
    mapping: dict[str, str] = {}
    if not CPP_SRC.is_dir():
        return mapping
    for path in sorted(CPP_SRC.glob("Shadcn*.cpp")):
        text = path.read_text(encoding="utf-8")
        span = _ctor_span(text, path.stem)
        if not span:
            continue
        ids = _cpp_ids(span)
        if not ids:
            # A few widgets tag themselves inside a build() helper rather than
            # in the constructor, so fall back to the first tag in the file.
            ids = _cpp_ids(text)[:1]
        if not ids:
            continue
        # A subclass re-tags itself after the base constructor, so the last id
        # in the constructor is the specific one.
        mapping[ids[-1]] = path.stem
    return mapping


def collect() -> list[dict]:
    public = _public_names()
    cpp = _cpp_classes()
    entries = []
    for path in sorted(WIDGETS.glob("*.py")):
        tree = ast.parse(path.read_text(encoding="utf-8"))
        classes = {
            node.name: node for node in tree.body if isinstance(node, ast.ClassDef)
        }
        for klass in [node for node in tree.body if isinstance(node, ast.ClassDef)]:
            if klass.name not in public:
                continue
            entries.append(
                {
                    "module": path.stem,
                    "class": klass.name,
                    "component": _resolve_id(klass, classes),
                    "properties": _resolve_properties(klass, classes),
                    "variants": _vocabulary(klass),
                    "summary": _docstring(klass),
                    "cpp": cpp.get(_resolve_id(klass, classes), ""),
                }
            )
    return sorted(entries, key=lambda entry: entry["class"].casefold())


def render(entries: list[dict]) -> str:
    lines = [HEADER, f"## All widgets ({len(entries)})", ""]
    lines.append("| Widget | Module | Component id | C++ class | Properties | Variants |")
    lines.append("|---|---|---|---|---|---|")
    for entry in entries:
        properties = ", ".join(f"`{name}`" for name in entry["properties"]) or "—"
        variants = entry["variants"] or "—"
        cpp = f"`{entry['cpp']}`" if entry["cpp"] else "—"
        lines.append(
            f"| `{entry['class']}` | `{entry['module']}` | "
            f"`{entry['component'] or '—'}` | {cpp} | {properties} | {variants} |"
        )
    described = [entry for entry in entries if entry["summary"]]
    if described:
        lines.extend(["", "## What each widget is for", ""])
        for entry in described:
            lines.append(f"- `{entry['class']}` — {entry['summary']}")
    lines.append("")
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--check",
        action="store_true",
        help="fail when the committed page is out of date instead of writing it",
    )
    args = parser.parse_args()

    entries = collect()
    page = render(entries)
    cpp = _cpp_classes()
    missing_cpp = sorted(
        entry["class"] for entry in entries if entry["component"] and not entry["cpp"]
    )
    missing_python = sorted(
        name for component, name in cpp.items()
        if component not in {entry["component"] for entry in entries}
    )
    drift = []
    if missing_cpp:
        drift.append(
            "Python widgets without a C++ class: " + ", ".join(missing_cpp)
        )
    if missing_python:
        drift.append(
            "C++ widgets without a Python component: " + ", ".join(missing_python)
        )
    if args.check:
        for message in drift:
            sys.stderr.write(message + "\n")
        current = PAGE.read_text(encoding="utf-8") if PAGE.exists() else ""
        if current != page:
            sys.stderr.write(
                "apps/docs/components/reference.md is out of date; "
                "run tools/generate_component_reference.py\n"
            )
            return 1
        return 1 if drift else 0
    for message in drift:
        sys.stderr.write(message + "\n")
    PAGE.write_text(page, encoding="utf-8")
    print(f"wrote {PAGE.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
