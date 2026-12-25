#!/usr/bin/env python3
"""Generate objdiff.json for the Wild 9 main executable.

Every function belongs to the "main" category and to either "game" or "sdk"
(the Sony library code linked after the game, see layout.SDK_START). Functions
listed in config/handwritten_functions.txt were assembly in the original: the
units that hold them are assembly too (src/<unit>.s) and also belong to
"handwritten".

The functions are the `glabel`s of asm/800.s, so a file left under its old
name after a rename (asm/nonmatchings/main/, src/functions/) is an error, not
a unit.

A translation unit whose function files are retired (an INCLUDE_UNIT line in
src/main.c) is one entry, `main/<unit>`, in place of its functions': its
base is the unit object, its target the assembly of its functions in ROM
order (build/objdiff/target/units/), so every function still counts once.
It is complete when the link takes it (`--linked-units`, the Makefile's UNITS).
A unit with no function (LIBSPU S_M) has no entry.
"""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path
from typing import NotRequired, TypedDict

from layout import function_address, is_sdk_function
from units import retired_units, unit_functions

ROOT = Path(__file__).resolve().parents[1]
MAIN_ASM = ROOT / "asm" / "800.s"
MAIN_C = ROOT / "src" / "main.c"
ASM_DIR = ROOT / "asm" / "nonmatchings" / "main"
SRC_DIR = ROOT / "src" / "functions"
HANDWRITTEN_LIST = ROOT / "config" / "handwritten_functions.txt"
OUTPUT = ROOT / "objdiff.json"
TARGET_DIR = "build/objdiff/target"
BASE_DIR = "build/functions"
UNIT_DIR = "build/units"


GLABEL_RE = re.compile(r"^glabel ([A-Za-z_][A-Za-z0-9_]*)\s*$", re.MULTILINE)


class Metadata(TypedDict, total=False):
    complete: bool
    progress_categories: list[str]
    source_path: str


class Unit(TypedDict):
    name: str
    target_path: str
    base_path: NotRequired[str]
    metadata: Metadata


def read_handwritten() -> set[str]:
    names: set[str] = set()
    for line in HANDWRITTEN_LIST.read_text(encoding="utf-8").splitlines():
        name = line.split("#", 1)[0].strip()
        if name:
            names.add(name)
    return names


def main() -> int:
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "--linked-units",
        nargs="*",
        default=[],
        help="the units make relink links (UNITS in the Makefile)",
    )
    args = ap.parse_args()
    complete_units = set(args.linked_units)

    if not MAIN_ASM.is_file():
        raise SystemExit(f"No {MAIN_ASM}. Run 'make split' first.")
    names = GLABEL_RE.findall(MAIN_ASM.read_text(encoding="utf-8"))
    asm_files = sorted(
        (ASM_DIR / f"{name}.s" for name in names),
        key=lambda p: function_address(p.stem),
    )
    known = set(names)
    stale = sorted(
        str(path.relative_to(ROOT))
        for path in [*ASM_DIR.glob("*.s"), *SRC_DIR.glob("*.c")]
        if path.stem not in known
    )
    missing = [str(path.relative_to(ROOT)) for path in asm_files if not path.is_file()]
    if stale or missing:
        raise SystemExit(
            "Files out of step with asm/800.s (run 'make split-functions'; "
            "a renamed function's file keeps its old name?): "
            + ", ".join(stale + missing)
        )

    handwritten = read_handwritten()
    unknown = sorted(handwritten - known)
    if unknown:
        raise SystemExit(
            f"{HANDWRITTEN_LIST.name} lists unknown functions: {', '.join(unknown)}"
        )

    units: list[Unit] = []

    # The retired units, keyed by their first function.
    unit_at: dict[str, tuple[str, list[str]]] = {}
    in_unit: set[str] = set()
    for unit_name in retired_units(MAIN_C):
        base = ROOT / UNIT_DIR / f"{unit_name}.o"
        if not base.is_file():
            raise SystemExit(f"No {base}. Run 'make objdiff-base' first.")
        functions = unit_functions(base)
        if not functions:
            continue
        assembly = (ROOT / "src" / f"{unit_name}.s").is_file()
        clash = sorted(
            name
            for name in functions
            if (name in handwritten) != assembly
            or name not in known
            or (SRC_DIR / f"{name}.c").is_file()
        )
        if clash:
            raise SystemExit(
                f"{unit_name}: functions unknown, with a function file, or handwritten in C (or the reverse): "
                + ", ".join(clash)
            )
        unit_at[functions[0]] = (unit_name, functions)
        in_unit.update(functions)

    for asm_path in asm_files:
        name = asm_path.stem
        if name in unit_at:
            unit_name, functions = unit_at[name]
            region = "sdk" if is_sdk_function(name) else "game"
            unit_metadata: Metadata = {
                "progress_categories": ["main", region],
                "source_path": f"src/{unit_name}.{'s' if name in handwritten else 'c'}",
            }
            if name in handwritten:
                unit_metadata["progress_categories"].append("handwritten")
            if unit_name in complete_units:
                unit_metadata["complete"] = True
            units.append(
                {
                    "name": f"main/{unit_name}",
                    "target_path": f"{TARGET_DIR}/units/{unit_name}.o",
                    "base_path": f"{UNIT_DIR}/{unit_name}.o",
                    "metadata": unit_metadata,
                }
            )
        if name in in_unit:
            continue
        source_path = SRC_DIR / f"{name}.c"
        region = "sdk" if is_sdk_function(name) else "game"

        metadata: Metadata = {
            "progress_categories": ["main", region],
        }

        unit: Unit = {
            "name": f"main/{name}",
            "target_path": f"{TARGET_DIR}/{name}.o",
            "metadata": metadata,
        }

        if name in handwritten:
            # Its source is an assembly unit: outside one it counts as unmatched.
            if source_path.is_file():
                raise SystemExit(
                    f"{name} is listed as hand-written but has {source_path}"
                )
            metadata["progress_categories"].append("handwritten")
        elif source_path.is_file():
            unit["base_path"] = f"{BASE_DIR}/{name}.o"
            metadata["source_path"] = f"src/functions/{name}.c"

        units.append(unit)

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

    with_source = (
        sum("source_path" in unit["metadata"] for unit in units)
        - len(unit_at)
        + len(in_unit - handwritten)
    )

    print(f"Wrote {OUTPUT}")
    print(f"Functions in target: {len(asm_files)}")
    print(
        f"Functions with C base: {with_source} ({len(in_unit)} in {len(unit_at)} units)"
    )
    print(f"Hand-written assembly: {len(handwritten)}")
    print(f"Assembly-only functions: {len(asm_files) - with_source - len(handwritten)}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
