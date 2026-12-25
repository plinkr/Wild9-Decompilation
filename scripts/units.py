"""Translation units: their link order and what an object defines.

A unit is `src/<unit>.c`, or `src/<unit>.s` if it was assembly.
config/link_order.txt lists them.

Run as `units.py functions OBJECT` to print the functions an object defines
in .text order.

Shared by scripts/link_units.py (make build), scripts/match_unit.py (make
match-unit) and scripts/generate_objdiff_config.py.
"""

from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path
from typing import NamedTuple

READELF = "mipsel-linux-gnu-readelf"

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
        s for s in symbols(obj) if s.kind == "FUNC" and s.section == ".text" and s.size
    ]
    return [s.name for s in sorted(found, key=lambda s: s.value)]


def link_order(path: Path) -> list[str]:
    """Return the units of config/link_order.txt."""
    lines = path.read_text(encoding="utf-8").splitlines()
    return [unit for line in lines if (unit := line.split("#", 1)[0].strip())]


def main(argv: list[str]) -> int:
    if len(argv) == 3 and argv[1] == "functions":
        print("\n".join(unit_functions(Path(argv[2]))))
        return 0
    print(f"usage: {argv[0]} functions OBJECT", file=sys.stderr)
    return 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
