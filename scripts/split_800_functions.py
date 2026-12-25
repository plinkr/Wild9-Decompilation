#!/usr/bin/env python3
"""Split asm/800.s into one file per function under asm/nonmatchings/main/.

An entry point inside a function that a C function takes the address of
(`BlendKeyRotQuarter`, 0xC bytes into BlendKeyRotThreeQuarters) is a `type:label` symbol of
symbols/slus_004.25.txt: splat writes it as a local label in the body, and
it becomes a global `alabel` in the function's file, so the object that
defines the function defines it too and either can be renamed alone. splat
writes any other address inside a function as `function + 0xN`, which only
assembly can use.

splat writes the address a `lui`/`ori` pair builds as a number
(`(0x80081258 >> 16)`, only the hand-written functions do that). With the
data labels (`--data`) and the bss symbols (`--symbols`), such a pair
becomes `%hi(sym)`/`%lo(sym)` (`sym + offset` inside an object), so the
linker moves it. `%hi` assumes a sign extended low half: the pair is only
right while the low half stays below 0x8000, which scripts/link_units.py
asserts.

splat also gives a `D_` name to an address outside the executable
(`D_A000DF80`, in the kernel). No symbol defines it, so it is written back as
the number.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

from layout import assignments, data_labels

GLABEL_RE = re.compile(r"^glabel ([A-Za-z_][A-Za-z0-9_]*)\s*$")
ADDR_RE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ")
# A named label inside a body; splat's branch labels start with `.L`.
INNER_LABEL_RE = re.compile(r"^\s+([A-Za-z_][A-Za-z0-9_]*):\s*$")
OUTSIDE_RE = re.compile(r"%(hi|lo)\(D_([0-9A-F]{8})\)")
LUI_RE = re.compile(r"^(.*\blui\s+(\$\w+),\s*)\((0x[0-9A-F]+) >> 16\)(.*)$")
ORI_RE = re.compile(
    r"^(.*\bori\s+(\$\w+),\s*(\$\w+),\s*)\((0x[0-9A-F]+) & 0xFFFF\)(.*)$"
)
# Only addresses of the executable's segments are symbols.
LOW_ADDRESS = 0x80010000
HIGH_ADDRESS = 0x80090000


def data_objects(data: list[Path], symbols: list[Path]) -> list[tuple[int, str]]:
    """Return (address, name) of every data label and bss symbol, sorted."""
    objects: dict[int, str] = {}
    for name, address in data_labels(data).items():
        objects.setdefault(address, name)
    for name, address in assignments(symbols).items():
        objects.setdefault(address, name)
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


def number_outside(match: re.Match[str]) -> str:
    """Return `%hi(0xA000DF80)` for `%hi(D_A000DF80)`, an address outside the
    executable; any other operand as it is."""
    if LOW_ADDRESS <= int(match.group(2), 16) < HIGH_ADDRESS:
        return match.group(0)
    return f"%{match.group(1)}(0x{match.group(2)})"


def split(
    src: Path, out_dir: Path, objects: list[tuple[int, str]] | None = None
) -> int:
    if not src.is_file():
        print(f"error: {src} does not exist", file=sys.stderr)
        return 1

    lines = src.read_text().splitlines(keepends=True)
    out_dir.mkdir(parents=True, exist_ok=True)
    i = 0
    count = 0
    pairs = 0
    entries = 0
    while i < len(lines):
        m = GLABEL_RE.match(lines[i].rstrip())
        if not m:
            i += 1
            continue

        name = m.group(1)
        body: list[str] = []
        while i < len(lines):
            line = lines[i]
            i += 1
            if inner := INNER_LABEL_RE.match(line):
                body.append(f"alabel {inner.group(1)}\n")
                entries += 1
                continue
            body.append(OUTSIDE_RE.sub(number_outside, line))
            if line.strip() == f"endlabel {name}":
                break

        if objects:
            pairs += relocate_pairs(body, objects)
        (out_dir / f"{name}.s").write_text("".join(body))
        count += 1

    print(
        f"split {src}: wrote {count} functions to {out_dir}, "
        f"{entries} inner entry points, {pairs} lui/ori address pairs"
    )
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("src", type=Path, help="path to asm/800.s")
    ap.add_argument("out_dir", type=Path, help="output directory")
    ap.add_argument("--data", type=Path, nargs="*", default=[], help="asm/data/*.s")
    ap.add_argument(
        "--symbols",
        type=Path,
        nargs="*",
        default=[],
        help="asm/undefined_syms_auto.txt",
    )
    args = ap.parse_args()
    objects = data_objects(args.data, args.symbols)
    return split(args.src, args.out_dir, objects)


if __name__ == "__main__":
    raise SystemExit(main())
