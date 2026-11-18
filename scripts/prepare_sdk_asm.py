#!/usr/bin/env python3
"""Prepare the compiler output of a Sony library function for GNU as.

Sony assembled the library from GCC's output unchanged, in reorder mode.
binutils 2.42 differs in two macros:

- `move`: it encodes `or`, the original `addu`.
- `div`, `divu`, `rem`, `remu` with three operands: the original assembler
  emits the divide first and checks the divisor after it (`bnez` with a
  `nop` slot, `break 7`; for signed ones also the -1 / 0x80000000 overflow
  check with `break 6`), where binutils 2.42 moves the divide into the
  `bnez` delay slot. They are expanded here the original way.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

MOVE_RE = re.compile(r"^(\s*)move\s+(\$\w+)\s*,\s*(\$\w+)\s*$", re.MULTILINE)
DIV_RE = re.compile(
    r"^((?:\s*#nop\n)*)(\s*)(div|divu|rem|remu)\s+(\$\w+)\s*,\s*(\$\w+)\s*,\s*(\$\w+)\s*$",
    re.MULTILINE,
)


def expand_division(match: re.Match[str], counter: list[int]) -> str:
    hazard, indent, op, dst, num, den = match.groups()
    signed = op in ("div", "rem")
    insn = "div" if signed else "divu"
    move = "mflo" if op.startswith("div") else "mfhi"
    counter[0] += 1
    label = f"$Ldivchk{counter[0]}"
    # The divide stays in reorder mode, so GNU as still separates it from a
    # preceding mflo/mfhi; only the check after it is kept as written.
    lines = [
        f"{insn}\t$0,{num},{den}",
        ".set\tnoreorder",
        f"bnez\t{den},{label}a",
        "nop",
        "break\t7",
        f"{label}a:",
    ]
    if signed:
        lines += [
            ".set\tnoat",
            "addiu\t$1,$0,-1",
            f"bne\t{den},$1,{label}b",
            "lui\t$1,0x8000",
            f"bne\t{num},$1,{label}b",
            "nop",
            "break\t6",
            f"{label}b:",
            ".set\tat",
        ]
    lines += [".set\treorder", f"{move}\t{dst}"]
    # GCC marks the mflo/mfhi hazard before a divide with "#nop" comments;
    # GNU as does not fill it in front of this expansion, so they become
    # real nops here.
    lines = ["nop"] * hazard.count("#nop") + lines
    return "\n".join(indent + line for line in lines)


def prepare(text: str) -> str:
    text = MOVE_RE.sub(r"\1addu\t\2,\3,$0", text)
    counter = [0]
    return DIV_RE.sub(lambda m: expand_division(m, counter), text)


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(f"usage: {argv[0]} INPUT.gcc.s OUTPUT.s", file=sys.stderr)
        return 2
    Path(argv[2]).write_text(prepare(Path(argv[1]).read_text()))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
