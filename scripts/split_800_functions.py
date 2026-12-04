#!/usr/bin/env python3
"""Split asm/800.s into one file per function under asm/nonmatchings/main/.

An address taken inside a function (`%hi(func_80024450 + 0xC)`) is an
alternative entry point: it gets an `alabel` named after its address in the
function's file, so the object that defines the function defines it too.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

GLABEL_RE = re.compile(r"^glabel ([A-Za-z_][A-Za-z0-9_]*)\s*$")
ADDR_RE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ")
INNER_REF_RE = re.compile(r"%(?:hi|lo)\((func_([0-9A-F]{8})) \+ 0x([0-9A-F]+)\)")


def inner_entries(lines: list[str]) -> set[int]:
    """Return the addresses that 800.s takes inside a function from another
    function (a function's own references need no name)."""
    entries: set[int] = set()
    current: str | None = None
    for line in lines:
        if m := GLABEL_RE.match(line.rstrip()):
            current = m.group(1)
            continue
        for m in INNER_REF_RE.finditer(line):
            if m.group(1) != current:
                entries.add(int(m.group(2), 16) + int(m.group(3), 16))
    return entries


def split(src: Path, out_dir: Path) -> int:
    if not src.is_file():
        print(f"error: {src} does not exist", file=sys.stderr)
        return 1

    out_dir.mkdir(parents=True, exist_ok=True)
    lines = src.read_text().splitlines(keepends=True)
    entries = inner_entries(lines)
    placed: set[int] = set()

    i = 0
    count = 0
    while i < len(lines):
        m = GLABEL_RE.match(lines[i].rstrip())
        if not m:
            i += 1
            continue

        name = m.group(1)
        body: list[str] = []
        while i < len(lines):
            line = lines[i]
            addr = ADDR_RE.match(line)
            if addr and body:
                address = int(addr.group(1), 16)
                if address in entries:
                    body.append(f"alabel func_{address:08X}\n")
                    placed.add(address)
            body.append(line)
            i += 1
            if line.strip() == f"endlabel {name}":
                break

        (out_dir / f"{name}.s").write_text("".join(body))
        count += 1

    missing = entries - placed
    if missing:
        names = ", ".join(f"0x{address:08X}" for address in sorted(missing))
        print(
            f"error: inner entries outside any function body: {names}", file=sys.stderr
        )
        return 1

    print(
        f"split {src}: wrote {count} functions to {out_dir}, "
        f"{len(placed)} inner entry points"
    )
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("src", type=Path, help="path to asm/800.s")
    ap.add_argument("out_dir", type=Path, help="output directory")
    args = ap.parse_args()
    return split(args.src, args.out_dir)


if __name__ == "__main__":
    raise SystemExit(main())
