#!/usr/bin/env python3
"""Generate objdiff.json for the Wild 9 main executable.

Each translation unit of config/link_order.txt that has functions is one
entry, `main/<unit>`: its base is the unit object, its target the assembly of
its functions in ROM order (build/objdiff/target/). Every entry belongs to the
"main" category and to "game" or "sdk", by the unit's directory; the assembly
units also belong to "handwritten", and hold exactly the functions of
config/handwritten_functions.txt.

The functions are the `glabel`s of asm/800.s: the units must define each one
once.
"""

from __future__ import annotations

import json
import re
from typing import TypedDict

from layout import ROOT
from units import link_order, unit_functions

MAIN_ASM = ROOT / "asm" / "800.s"
LINK_ORDER = ROOT / "config" / "link_order.txt"
HANDWRITTEN_LIST = ROOT / "config" / "handwritten_functions.txt"
OUTPUT = ROOT / "objdiff.json"
TARGET_DIR = "build/objdiff/target"
UNIT_DIR = "build/units"

GLABEL_RE = re.compile(r"^glabel ([A-Za-z_][A-Za-z0-9_]*)\s*$", re.MULTILINE)


class Metadata(TypedDict):
    complete: bool
    progress_categories: list[str]
    source_path: str


class Unit(TypedDict):
    name: str
    target_path: str
    base_path: str
    metadata: Metadata


def read_handwritten() -> set[str]:
    names: set[str] = set()
    for line in HANDWRITTEN_LIST.read_text(encoding="utf-8").splitlines():
        name = line.split("#", 1)[0].strip()
        if name:
            names.add(name)
    return names


def main() -> int:
    if not MAIN_ASM.is_file():
        raise SystemExit(f"No {MAIN_ASM}. Run 'make split' first.")
    names = GLABEL_RE.findall(MAIN_ASM.read_text(encoding="utf-8"))
    handwritten = read_handwritten()

    units: list[Unit] = []
    defined: list[str] = []
    assembly: set[str] = set()
    for unit_name in link_order(LINK_ORDER):
        base = ROOT / UNIT_DIR / f"{unit_name}.o"
        if not base.is_file():
            raise SystemExit(f"No {base}. Run 'make objdiff-config'.")
        functions = unit_functions(base)
        if not functions:
            continue
        defined += functions
        categories = ["main", unit_name.split("/", 1)[0]]
        suffix = "c"
        if (ROOT / "src" / f"{unit_name}.s").is_file():
            suffix = "s"
            categories.append("handwritten")
            assembly.update(functions)
        units.append(
            {
                "name": f"main/{unit_name}",
                "target_path": f"{TARGET_DIR}/{unit_name}.o",
                "base_path": f"{UNIT_DIR}/{unit_name}.o",
                "metadata": {
                    "complete": True,
                    "progress_categories": categories,
                    "source_path": f"src/{unit_name}.{suffix}",
                },
            }
        )

    if sorted(defined) != sorted(names):
        wrong = {n for n in defined if defined.count(n) > 1} | (
            set(defined) ^ set(names)
        )
        raise SystemExit(
            "The units must define each function of asm/800.s once: "
            + ", ".join(sorted(wrong))
        )
    if assembly != handwritten:
        raise SystemExit(
            f"The assembly units and {HANDWRITTEN_LIST.name} do not hold the same "
            "functions: " + ", ".join(sorted(assembly ^ handwritten))
        )

    config = {
        "$schema": (
            "https://raw.githubusercontent.com/encounter/objdiff/"
            "main/config.schema.json"
        ),
        "custom_make": "make",
        "build_target": False,
        "build_base": True,
        "watch_patterns": [
            "*.c",
            "*.h",
            "*.s",
            "*.inc",
            "*.py",
            "Makefile",
        ],
        "ignore_patterns": ["build/**/*"],
        "units": units,
        "progress_categories": [
            {"id": "main", "name": "Wild 9 NTSC-U"},
            {"id": "game", "name": "Game code"},
            {"id": "sdk", "name": "Sony library"},
            {"id": "handwritten", "name": "Hand-written assembly"},
        ],
    }

    OUTPUT.write_text(
        json.dumps(config, indent=2) + "\n",
        encoding="utf-8",
    )

    print(f"Wrote {OUTPUT}: {len(names)} functions in {len(units)} units")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
