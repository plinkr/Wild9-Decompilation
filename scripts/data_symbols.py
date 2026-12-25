#!/usr/bin/env python3
"""Give each data object a game or LIBSN unit defines a section of its own.

The original linker packed these objects at their own alignment, while GNU as
aligns a whole section to its most aligned object. `split_data_sections`
(scripts/prepare_function_asm.py) moves each object the assembly defines in
.sdata/.sbss/.data/.bss to `.sdata.<symbol>` and so on; relocations against the
symbol do not change.
"""

from __future__ import annotations

import re

DATA_SECTIONS = {
    ".sdata": "@progbits",
    ".data": "@progbits",
    ".sbss": "@nobits",
    ".bss": "@nobits",
}

SECTION_RE = re.compile(r"^\s*\.section\s+([^\s,]+)")
BARE_SECTION_RE = re.compile(r"^\s*(\.text|\.data|\.sdata|\.rdata|\.bss|\.sbss)\s*$")
LABEL_RE = re.compile(r"^([A-Za-z_][A-Za-z0-9_.]*)\s*:\s*$")
# Directives that may precede a label and belong to the object it starts.
LEADING_RE = re.compile(r"^\s*\.(align|globl|global|local|type|size)\b")


def current_section(line: str) -> str | None:
    """Return the section a directive line switches to, or None."""
    match = SECTION_RE.match(line)
    if match is not None:
        return match.group(1)

    match = BARE_SECTION_RE.match(line)
    if match is not None:
        name = match.group(1)
        return ".rodata" if name == ".rdata" else name

    return None


def split_data_sections(text: str) -> tuple[str, list[str]]:
    """Give every object defined in a data section a section of its own.

    Anonymous data GCC emits in an initialized section after an object (the
    string literals of a table, or of a function) stays in that object's
    section: the original object's section was one run in emission order, so
    each split section is a contiguous part of it.

    Returns the new assembly and the symbols moved.
    """
    out: list[str] = []
    moved: list[str] = []
    section: str | None = None
    # The section of the last object split from each initialized section.
    last_split: dict[str, str] = {}
    # Index in `out` after the last line that emitted data in this section;
    # the `.align`/`.globl` lines after it belong to the next object.
    boundary = 0

    for line in text.splitlines():
        switched = current_section(line)

        if switched is not None:
            section = switched
            out.append(line)
            if section in last_split:
                out.append(last_split[section])
            boundary = len(out)
            continue

        label = LABEL_RE.match(line)

        if section in DATA_SECTIONS and label is not None:
            symbol = label.group(1)
            directive = f'\t.section {section}.{symbol},"aw",{DATA_SECTIONS[section]}'
            out.insert(boundary, directive)
            out.append(line)
            moved.append(symbol)
            if DATA_SECTIONS[section] == "@progbits":
                last_split[section] = directive
            boundary = len(out)
            continue

        out.append(line)

        stripped = line.strip()
        if (
            section in DATA_SECTIONS
            and stripped
            and not stripped.startswith("#")
            and not LEADING_RE.match(line)
        ):
            boundary = len(out)

    return "\n".join(out) + "\n", moved
