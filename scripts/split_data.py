#!/usr/bin/env python3
"""Split splat's data segment into one section per data symbol (make relink).

splat writes the whole data segment (asm/data/58B78.data.s) as one `.data`
section. The relinked image needs each object of it to be placeable: a C
function brings its own jump table, so the table it replaces must be a
section of its own. Each `dlabel` block becomes a section named after its
kind and its label:

- `.rodata.<label>`: strings, constant tables and jump tables, from the start
  of the segment to the first game `.data` object;
- `.data.<label>`: initialised data, up to `_gp`;
- `.sdata.<label>`: small initialised data, from `_gp` to the start of bss;
- `.sbss.<label>`: the start of bss, which the PS-X EXE image pads with
  zeros to a 2048 byte boundary (no contents; the relink pads the file).

Words that hold an address are written as `symbol + offset` so they move
with what they point to: jump table entries and function pointers (the
function that contains the address), and pointers into the segment (the
data symbol that contains it). The bytes do not change.

Extra names for an object (config/data_aliases.txt) are defined next to its
label.
"""

from __future__ import annotations

import argparse
import bisect
import re
import sys
from pathlib import Path

RODATA_START = 0x80068378
DATA_START = 0x80069D88  # g_ScreenFeedbackColor, the first game .data object
BSS_START = 0x800776D0  # entrypoint clears bss from here
TEXT_START = 0x80010000

GLABEL_RE = re.compile(r"^glabel ([A-Za-z_][A-Za-z0-9_]*)\s*$")
ADDR_RE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8})\b")
NONMATCHING_RE = re.compile(r"^nonmatching (\S+)")
DLABEL_RE = re.compile(r"^dlabel (\S+)")
ENDDLABEL_RE = re.compile(r"^enddlabel (\S+)")
WORD_RE = re.compile(
    r"^(\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/ \.word )0x([0-9A-F]{8})\s*$"
)
GP_RE = re.compile(r"\b_gp\s*=\s*(0x[0-9A-Fa-f]+)\s*;")


def function_starts(asm: Path) -> tuple[list[int], list[str], int]:
    """Return the start addresses and names of the functions of asm/800.s,
    and the end of the code."""
    addresses: list[int] = []
    names: list[str] = []
    pending: str | None = None
    last = TEXT_START
    for line in asm.read_text(encoding="utf-8").splitlines():
        if m := GLABEL_RE.match(line):
            pending = m.group(1)
            continue
        if m := ADDR_RE.match(line):
            last = int(m.group(1), 16)
            if pending is not None:
                addresses.append(last)
                names.append(pending)
                pending = None
    return addresses, names, last + 4


def read_blocks(path: Path) -> tuple[list[str], list[tuple[str, int, list[str]]]]:
    """Return the file prologue and the (label, address, lines) blocks."""
    prologue: list[str] = []
    blocks: list[tuple[str, int, list[str]]] = []
    pending: list[str] = []
    current: list[str] | None = None
    label: str | None = None
    address: int | None = None

    for line in path.read_text(encoding="utf-8").splitlines():
        if line.startswith(".section"):
            continue
        if m := NONMATCHING_RE.match(line):
            current = pending + [line]
            pending = []
            label = m.group(1)
            address = None
            continue
        if current is None:
            if line.startswith(".include"):
                prologue.append(line)
            elif line.strip().startswith(".align"):
                pending.append(line)
            continue
        current.append(line)
        if address is None and (m := ADDR_RE.match(line)):
            address = int(m.group(1), 16)
        if ENDDLABEL_RE.match(line):
            if label is None or address is None:
                raise ValueError(f"block without address: {label}")
            blocks.append((label, address, current))
            current = None
            label = None
    if current is not None:
        raise ValueError(f"unterminated block {label}")
    return prologue, blocks


BYTE_RE = re.compile(
    r"^(\s*)/\* ([0-9A-F]+) ([0-9A-F]{8}) \*/ \.byte 0x([0-9A-F]{2})\s*$"
)


def symbolize_bytes(lines: list[str], symbolize) -> tuple[list[str], int]:
    """Write four `.byte` lines at a word boundary that hold an address as
    one `.4byte symbol + offset` (splat writes some pointer tables, such as
    s_ScriptOpcodes, as bytes)."""
    out: list[str] = []
    count = 0
    i = 0
    while i < len(lines):
        group = [m for line in lines[i : i + 4] if (m := BYTE_RE.match(line))]
        if (
            len(group) == 4
            and int(group[0].group(3), 16) % 4 == 0
            and [int(m.group(3), 16) for m in group]
            == [int(group[0].group(3), 16) + k for k in range(4)]
        ):
            value = int.from_bytes(bytes(int(m.group(4), 16) for m in group), "little")
            expr = symbolize(value)
            if expr is not None:
                first = group[0]
                out.append(
                    f"{first.group(1)}/* {first.group(2)} {first.group(3)} */ .4byte {expr}"
                )
                count += 1
                i += 4
                continue
        out.append(lines[i])
        i += 1
    return out, count


def read_aliases(path: Path | None) -> dict[str, list[str]]:
    aliases: dict[str, list[str]] = {}
    if path is None:
        return aliases
    for raw in path.read_text(encoding="utf-8").splitlines():
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        alias, target = line.split()
        aliases.setdefault(target, []).append(alias)
    return aliases


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("data", type=Path, help="asm/data/58B78.data.s")
    ap.add_argument("--asm", type=Path, required=True, help="asm/800.s")
    ap.add_argument("--splat-ld", type=Path, required=True, help="for _gp")
    ap.add_argument("--aliases", type=Path)
    ap.add_argument("-o", "--output", type=Path, required=True)
    args = ap.parse_args()

    gp_match = GP_RE.search(args.splat_ld.read_text(encoding="utf-8"))
    if gp_match is None:
        print(f"error: no _gp in {args.splat_ld}", file=sys.stderr)
        return 1
    gp = int(gp_match.group(1), 16)

    func_addrs, func_names, text_end = function_starts(args.asm)
    prologue, blocks = read_blocks(args.data)
    aliases = read_aliases(args.aliases)

    data_addrs = [address for _, address, _ in blocks]
    data_names = [label for label, _, _ in blocks]
    data_end = blocks[-1][1] + 4 if blocks else 0
    for line in reversed(blocks[-1][2] if blocks else []):
        if m := ADDR_RE.match(line):
            data_end = int(m.group(1), 16) + 4
            break

    def symbolize(value: int) -> str | None:
        if TEXT_START <= value < text_end:
            i = bisect.bisect_right(func_addrs, value) - 1
            base, name = func_addrs[i], func_names[i]
        elif RODATA_START <= value < data_end:
            i = bisect.bisect_right(data_addrs, value) - 1
            base, name = data_addrs[i], data_names[i]
        else:
            return None
        return name if value == base else f"{name} + 0x{value - base:X}"

    def kind(address: int) -> str:
        if address < DATA_START:
            return "rodata"
        if address < gp:
            return "data"
        if address < BSS_START:
            return "sdata"
        return "sbss"

    out = [
        "/* Generated by scripts/split_data.py; do not edit. */",
        *prologue,
        "",
    ]
    symbolized = 0
    for label, address, lines in blocks:
        section = kind(address)
        if section == "sbss":
            size = 0
            for line in lines:
                m = ADDR_RE.match(line)
                if m:
                    end = re.search(r"\.(word|short|byte)\b", line)
                    width = (
                        {"word": 4, "short": 2, "byte": 1}[end.group(1)] if end else 4
                    )
                    size = int(m.group(1), 16) + width - address
            out.append(f'.section .sbss.{label}, "wa", @nobits')
            out.append(f"dlabel {label}")
            out += [f"dlabel {alias}" for alias in aliases.get(label, [])]
            out.append(f"    .space 0x{size:X}")
            out.append(f"enddlabel {label}")
            out.append("")
            continue
        flags = '"a"' if section == "rodata" else '"wa"'
        out.append(f".section .{section}.{label}, {flags}")
        # `.word` and `.short` align their section; an object that starts
        # off that boundary (D_80075359) uses the unaligned directives.
        if address % 4:
            lines = [line.replace(" .word ", " .4byte ") for line in lines]
        if address % 2:
            lines = [line.replace(" .short ", " .2byte ") for line in lines]
        lines, grouped = symbolize_bytes(lines, symbolize)
        symbolized += grouped
        for line in lines:
            m = WORD_RE.match(line)
            if m:
                expr = symbolize(int(m.group(2), 16))
                if expr is not None:
                    out.append(f"{m.group(1)}{expr}")
                    symbolized += 1
                    continue
            out.append(line)
            if DLABEL_RE.match(line):
                out += [f"dlabel {alias}" for alias in aliases.get(label, [])]
        out.append("")

    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text("\n".join(out) + "\n", encoding="utf-8")
    print(
        f"Wrote {args.output}: {len(blocks)} sections, "
        f"{symbolized} address words symbolized"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
