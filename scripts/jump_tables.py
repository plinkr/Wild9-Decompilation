#!/usr/bin/env python3
"""Find the jump tables (`jtbl_` labels of the data segment) a function uses.

A C function whose switch compiles to a jump table brings the table in its
own .rodata. The ROM keeps it among the strings of the data segment, at the
address of the `jtbl_` label the function's assembly references. Tables of
one function are adjacent in the ROM (GCC emits them in one .rodata), so the
function's .rodata is placed at the first table's address.

Shared by scripts/link_function.py (per function match) and
scripts/gen_link_script.py (make relink).
"""

from __future__ import annotations

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NONMATCH_DIR = ROOT / "asm" / "nonmatchings" / "main"

JTBL_REF_RE = re.compile(r"\b(jtbl_([0-9A-F]{8}))\b")


def function_tables(
    function: str, asm_dir: Path = NONMATCH_DIR
) -> list[tuple[str, int]]:
    """Return the (label, address) of each jump table the target assembly of
    `function` references, sorted by address."""
    path = asm_dir / f"{function}.s"
    if not path.is_file():
        return []
    found = {
        m.group(1): int(m.group(2), 16)
        for m in JTBL_REF_RE.finditer(path.read_text(encoding="utf-8"))
    }
    return sorted(found.items(), key=lambda item: item[1])


def table_extent(
    tables: list[tuple[str, int]],
    sizes: dict[str, int],
) -> tuple[int, int]:
    """Return (address, size) of the run the tables form.

    Raises ValueError when a size is unknown or the tables are not adjacent.
    """
    address = tables[0][1]
    end = address
    for label, table_address in tables:
        if label not in sizes:
            raise ValueError(f"no size for {label}")
        if table_address != end:
            raise ValueError(
                f"{label} at 0x{table_address:08X} does not follow the previous "
                f"table (expected 0x{end:08X})"
            )
        end = table_address + sizes[label]
    return address, end - address
