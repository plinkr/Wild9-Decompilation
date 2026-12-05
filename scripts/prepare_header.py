#!/usr/bin/env python3
"""Prepare splat's PS-X EXE header (asm/header.s) for the link.

splat writes the initial PC and the .text size as numbers. They become the
`entrypoint` and `__text_size` symbols, so a relinked image whose code moved
or grew still starts at its entry point and loads whole. The original link
gets `__text_size` from `--symbols-out`, with splat's value.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

INITIAL_PC_RE = re.compile(
    r"^\.word 0x[0-9A-Fa-f]{8}(\s+/\* Initial PC \*/)$", re.MULTILINE
)
TEXT_SIZE_RE = re.compile(
    r"^\.word (0x[0-9A-Fa-f]{8})(\s+/\* \.text size \*/)$", re.MULTILINE
)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("src", type=Path, help="asm/header.s")
    ap.add_argument("out", type=Path)
    ap.add_argument("--entry", default="entrypoint")
    ap.add_argument("--symbols-out", type=Path, required=True)
    args = ap.parse_args()

    text, count = INITIAL_PC_RE.subn(rf".word {args.entry}\1", args.src.read_text())
    size = TEXT_SIZE_RE.search(text)
    if count != 1 or size is None:
        print(f"error: {args.src}: no Initial PC or .text size word", file=sys.stderr)
        return 1
    text = TEXT_SIZE_RE.sub(r".word __text_size\2", text)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(text)
    args.symbols_out.write_text(f"__text_size = {size.group(1)};\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
