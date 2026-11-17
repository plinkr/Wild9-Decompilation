#!/usr/bin/env python3
"""Prepare the compiler output of a Sony library function for GNU as.

Sony assembled the library from GCC's output unchanged, in reorder mode.
binutils 2.42 differs only in `move`: it encodes `or`, the original `addu`.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

MOVE_RE = re.compile(r"^(\s*)move\s+(\$\w+)\s*,\s*(\$\w+)\s*$", re.MULTILINE)


def prepare(text: str) -> str:
    return MOVE_RE.sub(r"\1addu\t\2,\3,$0", text)


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(f"usage: {argv[0]} INPUT.gcc.s OUTPUT.s", file=sys.stderr)
        return 2
    Path(argv[2]).write_text(prepare(Path(argv[1]).read_text()))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
