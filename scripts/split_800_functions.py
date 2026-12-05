#!/usr/bin/env python3
"""Split asm/800.s into one file per function under asm/nonmatchings/main/.

An address taken inside a function (`%hi(func_80024450 + 0xC)`) is an
alternative entry point: it gets an `alabel` named after its address in the
function's file, so the object that defines the function defines it too.

splat writes the address a `lui`/`ori` pair builds as a number
(`(0x80081258 >> 16)`, only the hand-written functions do that). With the
data labels (`--data`) and the bss symbols (`--symbols`), such a pair
becomes `%hi(sym)`/`%lo(sym)` (`sym + offset` inside an object), so the
linker moves it. `%hi` assumes a sign extended low half: the pair is only
right while the low half stays below 0x8000, which scripts/gen_link_script.py
asserts.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

GLABEL_RE = re.compile(r"^glabel ([A-Za-z_][A-Za-z0-9_]*)\s*$")
ADDR_RE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ")
INNER_REF_RE = re.compile(r"%(?:hi|lo)\((func_([0-9A-F]{8})) \+ 0x([0-9A-F]+)\)")
LUI_RE = re.compile(r"^(.*\blui\s+(\$\w+),\s*)\((0x[0-9A-F]+) >> 16\)(.*)$")
ORI_RE = re.compile(
    r"^(.*\bori\s+(\$\w+),\s*(\$\w+),\s*)\((0x[0-9A-F]+) & 0xFFFF\)(.*)$"
)
DLABEL_RE = re.compile(r"^dlabel ([A-Za-z_][A-Za-z0-9_]*)\s*$")
DATA_ADDR_RE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ")
ASSIGN_RE = re.compile(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
# Only addresses of the executable's segments are symbols.
LOW_ADDRESS = 0x80010000
HIGH_ADDRESS = 0x80090000


def data_objects(data: list[Path], symbols: list[Path]) -> list[tuple[int, str]]:
    """Return (address, name) of every data label and bss symbol, sorted."""
    objects: dict[int, str] = {}
    for path in data:
        label: str | None = None
        for line in path.read_text().splitlines():
            if m := DLABEL_RE.match(line):
                label = m.group(1)
            elif label is not None and (m := DATA_ADDR_RE.match(line)):
                objects.setdefault(int(m.group(1), 16), label)
                label = None
    for path in symbols:
        for line in path.read_text().splitlines():
            if m := ASSIGN_RE.match(line):
                objects.setdefault(int(m.group(2), 16), m.group(1))
    return sorted(objects.items())


def symbolize(address: int, objects: list[tuple[int, str]]) -> str | None:
    """Return `name` or `name + 0xN` for the object holding an address."""
    if not LOW_ADDRESS <= address < HIGH_ADDRESS:
        return None
    best: tuple[int, str] | None = None
    for start, name in objects:
        if start > address:
            break
        best = (start, name)
    if best is None:
        return None
    start, name = best
    return name if start == address else f"{name} + 0x{address - start:X}"


def relocate_pairs(body: list[str], objects: list[tuple[int, str]]) -> int:
    """Rewrite each numeric `lui`/`ori` address pair of a body in place."""
    count = 0
    for i in range(len(body) - 1):
        lui = LUI_RE.match(body[i].rstrip("\n"))
        if lui is None:
            continue
        for j in range(i + 1, len(body)):
            ori = ORI_RE.match(body[j].rstrip("\n"))
            if ori is not None and ori.group(3) == lui.group(2):
                break
        else:
            continue
        if ori.group(4) != lui.group(3):
            continue
        symbol = symbolize(int(lui.group(3), 16), objects)
        if symbol is None:
            continue
        body[i] = f"{lui.group(1)}%hi({symbol}){lui.group(4)}\n"
        body[j] = f"{ori.group(1)}%lo({symbol}){ori.group(5)}\n"
        count += 1
    return count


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


def split(
    src: Path, out_dir: Path, objects: list[tuple[int, str]] | None = None
) -> int:
    if not src.is_file():
        print(f"error: {src} does not exist", file=sys.stderr)
        return 1

    out_dir.mkdir(parents=True, exist_ok=True)
    lines = src.read_text().splitlines(keepends=True)
    entries = inner_entries(lines)
    placed: set[int] = set()

    i = 0
    count = 0
    pairs = 0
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

        if objects:
            pairs += relocate_pairs(body, objects)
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
        f"{len(placed)} inner entry points, {pairs} lui/ori address pairs"
    )
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("src", type=Path, help="path to asm/800.s")
    ap.add_argument("out_dir", type=Path, help="output directory")
    ap.add_argument("--data", type=Path, nargs="*", default=[], help="asm/data/*.s")
    ap.add_argument(
        "--symbols", type=Path, nargs="*", default=[], help="undefined_syms_auto.txt"
    )
    args = ap.parse_args()
    objects = data_objects(args.data, args.symbols)
    return split(args.src, args.out_dir, objects)


if __name__ == "__main__":
    raise SystemExit(main())
