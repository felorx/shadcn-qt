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
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
WIDGETS = ROOT / "packages" / "python" / "shadcn_qt" / "widgets"
PAGE = ROOT / "apps" / "docs" / "components" / "reference.md"

HEADER = """\
# Component reference

Every public widget registers a component id, may expose Qt Designer
properties, and documents its variant vocabulary below. This page is generated
from the widget sources by `tools/generate_component_reference.py`; run that
script after changing a widget's properties.

Property columns show the Python property name; in Qt Designer the same value
appears with the same spelling.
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


def collect() -> list[dict]:
    public = _public_names()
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
                }
            )
    return sorted(entries, key=lambda entry: entry["class"].casefold())


def render(entries: list[dict]) -> str:
    lines = [HEADER, f"## All widgets ({len(entries)})", ""]
    lines.append("| Widget | Module | Component id | Properties | Variants |")
    lines.append("|---|---|---|---|---|")
    for entry in entries:
        properties = ", ".join(f"`{name}`" for name in entry["properties"]) or "—"
        variants = entry["variants"] or "—"
        lines.append(
            f"| `{entry['class']}` | `{entry['module']}` | "
            f"`{entry['component'] or '—'}` | {properties} | {variants} |"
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

    page = render(collect())
    if args.check:
        current = PAGE.read_text(encoding="utf-8") if PAGE.exists() else ""
        if current != page:
            sys.stderr.write(
                "apps/docs/components/reference.md is out of date; "
                "run tools/generate_component_reference.py\n"
            )
            return 1
        return 0
    PAGE.write_text(page, encoding="utf-8")
    print(f"wrote {PAGE.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
