#!/usr/bin/env python3
"""Prepare the compiler output of a Sony library function for GNU as.

Sony assembled the library from GCC's output unchanged, in reorder mode.
binutils 2.42 differs in two macros and one delay slot rule:

- `move`: it encodes `or`, the original `addu`.
- `div`, `divu`, `rem`, `remu` with three operands: the original assembler
  emits the divide first and checks the divisor after it (`bnez` with a
  `nop` slot, `break 7`; for signed ones also the -1 / 0x80000000 overflow
  check with `break 6`), where binutils 2.42 moves the divide into the
  `bnez` delay slot. They are expanded here the original way.
- A branch whose previous instruction follows one emitted under
  `.set noreorder`: binutils 2.42 moves that instruction into the delay
  slot, the original assembler did not. An empty noreorder block before the
  branch reproduces it.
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


BRANCHES = {
    "j",
    "jal",
    "jr",
    "jalr",
    "b",
    "bal",
    "beq",
    "bne",
    "beqz",
    "bnez",
    "blez",
    "bgtz",
    "bltz",
    "bgez",
    "bltzal",
    "bgezal",
}


def keep_unreordered_neighbour(text: str) -> str:
    """Stop GNU as from filling a branch slot across a `.set noreorder` block.

    The original assembler never moved the instruction before a branch into
    its delay slot when the instruction before that one had been emitted in
    `.set noreorder` (CdRead: `jal VSync` / `li` / `sw` / `jal CdStatus`
    keeps the `sw` in front and a `nop` in the slot). binutils 2.42 still
    makes that swap after a noreorder call. An empty noreorder block in front
    of the branch makes it forget the previous instruction, as the original
    did.
    """
    out: list[str] = []
    noreorder = False
    # Reorder state of the last two instructions, newest last.
    recent: list[bool] = []
    for line in text.split("\n"):
        stripped = line.strip()
        words = stripped.split("#")[0].replace(",", " ").split()
        if not words or stripped.startswith("#"):
            out.append(line)
            continue
        if words[0] == ".set" and len(words) > 1:
            if words[1] == "noreorder":
                noreorder = True
            elif words[1] == "reorder":
                noreorder = False
            out.append(line)
            continue
        if stripped.startswith("."):
            out.append(line)
            continue
        if stripped.endswith(":"):
            out.append(line)
            continue
        if (
            not noreorder
            and words[0] in BRANCHES
            and len(recent) == 2
            and recent[0]
            and not recent[1]
        ):
            out += ["\t.set\tnoreorder", "\t.set\treorder"]
        out.append(line)
        # A macro (`la`, an access to a symbol, a wide `li`) assembles into
        # two or more instructions in the current mode.
        count = 2 if is_macro(words) else 1
        recent = (recent + [noreorder] * count)[-2:]
    return "\n".join(out)


def is_macro(words: list[str]) -> bool:
    if words[0] in BRANCHES:
        return False
    if words[0] in ("la", "dla"):
        return True
    if words[0] == "li":
        value = int(words[2], 0)
        return not (-0x8000 <= value < 0x10000)
    operands = [w for w in words[1:] if not w.startswith("#")]
    return any(w[0].isalpha() or w[0] in "_." or w.startswith("$L") for w in operands)


def prepare(text: str) -> str:
    text = MOVE_RE.sub(r"\1addu\t\2,\3,$0", text)
    counter = [0]
    text = DIV_RE.sub(lambda m: expand_division(m, counter), text)
    return keep_unreordered_neighbour(text)


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(f"usage: {argv[0]} INPUT.gcc.s OUTPUT.s", file=sys.stderr)
        return 2
    Path(argv[2]).write_text(prepare(Path(argv[1]).read_text()))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
