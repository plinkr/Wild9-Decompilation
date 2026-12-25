"""Translation units: what an object defines and where src/main.c puts it.

A unit is `src/<unit>.c`, or `src/<unit>.s` if it was assembly. While it
includes its functions' files, src/main.c lists those files like any other;
once they are retired, one `INCLUDE_UNIT("<unit>");` line stands at the
place of its functions, and the unit object says which functions they are.

Run as `units.py functions OBJECT` to print the functions an object defines
in .text order, or `units.py retired MAIN_C` to print the units src/main.c
includes with INCLUDE_UNIT.

Shared by scripts/link_units.py and gen_link_script.py (make relink),
scripts/match_unit.py (make match-unit) and scripts/generate_objdiff_config.py.
"""

from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path
from typing import NamedTuple

READELF = "mipsel-linux-gnu-readelf"

MAIN_C_RE = re.compile(
    r"^(?:INCLUDE_ASM\(\"asm/nonmatchings/main\", ([A-Za-z_][A-Za-z0-9_]*)\);"
    r'|#include "functions/([A-Za-z_][A-Za-z0-9_]*)\.c"'
    r'|INCLUDE_UNIT\("([A-Za-z0-9_/]+)"\);)\s*$'
)
SECTION_RE = re.compile(
    r"^\s*\[\s*(\d+)\]\s+(\S+)\s+(\S+)\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]+)"
)
SYMBOL_RE = re.compile(
    r"^\s*\d+:\s+([0-9A-Fa-f]+)\s+(\d+)\s+(\S+)\s+(\S+)\s+\S+\s+(\S+)\s+(\S+)\s*$"
)


class Symbol(NamedTuple):
    name: str
    value: int
    size: int
    kind: str  # readelf type: FUNC, OBJECT, NOTYPE
    bind: str  # LOCAL, GLOBAL
    section: str


class Section(NamedTuple):
    name: str
    kind: str  # readelf type: PROGBITS, NOBITS, ...
    size: int


def sections(obj: Path) -> dict[str, Section]:
    """Return the sections of an object by name."""
    out = subprocess.check_output([READELF, "-WS", str(obj)], text=True)
    result: dict[str, Section] = {}
    for line in out.splitlines():
        if (m := SECTION_RE.match(line)) and m.group(1) != "0":
            result[m.group(2)] = Section(m.group(2), m.group(3), int(m.group(4), 16))
    return result


def symbols(obj: Path) -> list[Symbol]:
    """Return the named symbols an object defines (no section or file symbols)."""
    out = subprocess.check_output([READELF, "-WS", str(obj)], text=True)
    names: dict[str, str] = {}
    for line in out.splitlines():
        if (m := SECTION_RE.match(line)) and m.group(1) != "0":
            names[m.group(1)] = m.group(2)
    result: list[Symbol] = []
    out = subprocess.check_output([READELF, "-Ws", str(obj)], text=True)
    for line in out.splitlines():
        m = SYMBOL_RE.match(line)
        if m is None or m.group(5) not in names or m.group(3) in ("SECTION", "FILE"):
            continue
        result.append(
            Symbol(
                m.group(6),
                int(m.group(1), 16),
                int(m.group(2)),
                m.group(3),
                m.group(4),
                names[m.group(5)],
            )
        )
    return result


def unit_functions(obj: Path) -> list[str]:
    """Return the functions a unit object defines, in .text order."""
    # An inner entry point of an assembly unit (alabel) has no size.
    found = [
        s
        for s in symbols(obj)
        if s.kind == "FUNC" and s.section == ".text" and s.size
    ]
    return [s.name for s in sorted(found, key=lambda s: s.value)]


def main_c_entries(main_c: Path) -> list[tuple[str, str]]:
    """Return the (kind, name) entries of src/main.c in order: `c` for a
    function file, `asm` for INCLUDE_ASM, `unit` for INCLUDE_UNIT."""
    entries: list[tuple[str, str]] = []
    for line in main_c.read_text(encoding="utf-8").splitlines():
        if m := MAIN_C_RE.match(line):
            if m.group(1):
                entries.append(("asm", m.group(1)))
            elif m.group(2):
                entries.append(("c", m.group(2)))
            else:
                entries.append(("unit", m.group(3)))
    return entries


def retired_units(main_c: Path) -> list[str]:
    """Return the units src/main.c includes with INCLUDE_UNIT."""
    return [name for kind, name in main_c_entries(main_c) if kind == "unit"]


def main(argv: list[str]) -> int:
    if len(argv) == 3 and argv[1] == "functions":
        print("\n".join(unit_functions(Path(argv[2]))))
        return 0
    if len(argv) == 3 and argv[1] == "retired":
        print("\n".join(retired_units(Path(argv[2]))))
        return 0
    print(f"usage: {argv[0]} functions OBJECT | retired MAIN_C", file=sys.stderr)
    return 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
