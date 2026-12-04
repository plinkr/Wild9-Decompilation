#!/usr/bin/env python3
"""Write the linker script of the relinked executable (make relink).

Every function is its own object, placed in ROM order: the C object of each
function src/main.c includes, the assembly object of each INCLUDE_ASM entry.
Words of asm/800.s that lie outside every function (padding between the
original objects, and two data words of the Sony library) are emitted as
LONGs after the function they follow, with their splat labels.

The data segment comes from scripts/split_data.py, one section per data
object, in ROM order: `.rodata` (strings and jump tables), `.data`, `.sdata`
(`_gp` is its start) and the start of `.sbss`. A C function whose switch has
a jump table brings it in its own `.rodata`, which takes the place of the
table's section (with the zero padding the ROM label spans after it).

Symbols of the splat symbol files are defined here: bss symbols relative to
the start of `.sbss`, so they move with the image, the others at their
address. Any other undefined symbol is an error.
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

from jump_tables import function_tables

NM = "mipsel-linux-gnu-nm"
READELF = "mipsel-linux-gnu-readelf"

BSS_START = 0x800776D0
BSS_END = 0x800812B8  # D_800812B8, where entrypoint stops clearing

GLABEL_RE = re.compile(r"^glabel ([A-Za-z_][A-Za-z0-9_]*)\s*$")
ENDLABEL_RE = re.compile(r"^endlabel ([A-Za-z_][A-Za-z0-9_]*)\s*$")
LABEL_RE = re.compile(r"^\s*(?:dlabel|alabel) ([A-Za-z_][A-Za-z0-9_]*)\s*$")
WORD_RE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/")
MAIN_C_RE = re.compile(
    r'^(?:INCLUDE_ASM\("asm/nonmatchings/main", ([A-Za-z_][A-Za-z0-9_]*)\);'
    r'|#include "functions/([A-Za-z_][A-Za-z0-9_]*)\.c")\s*$'
)
ASSIGN_RE = re.compile(r"^\s*([A-Za-z_.$][A-Za-z0-9_.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
SECTION_RE = re.compile(
    r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]+)"
)
DATA_KINDS = ("rodata", "data", "sdata", "sbss")


def main_c_functions(main_c: Path) -> list[tuple[str, bool]]:
    """Return (function, is_c) in src/main.c order."""
    result: list[tuple[str, bool]] = []
    for line in main_c.read_text(encoding="utf-8").splitlines():
        m = MAIN_C_RE.match(line)
        if m:
            result.append((m.group(1) or m.group(2), m.group(2) is not None))
    return result


Gap = tuple[int, int, list[str]]


def rom_layout(asm: Path) -> tuple[list[str], dict[str, list[Gap]]]:
    """Return the functions of asm/800.s in order, and the words found outside
    every function as (address, word, labels), keyed by the function they
    follow."""
    order: list[str] = []
    gaps: dict[str, list[Gap]] = {}
    labels: list[str] = []
    current: str | None = None
    for line in asm.read_text(encoding="utf-8").splitlines():
        if m := GLABEL_RE.match(line):
            name: str = m.group(1)
            order.append(name)
            current = name
            continue
        if ENDLABEL_RE.match(line):
            current = None
            continue
        if current is not None or not order:
            continue
        if m := LABEL_RE.match(line):
            labels.append(m.group(1))
        elif m := WORD_RE.match(line):
            word = int.from_bytes(bytes.fromhex(m.group(2)), "little")
            gaps.setdefault(order[-1], []).append((int(m.group(1), 16), word, labels))
            labels = []
    return order, gaps


def nm_symbols(objects: list[Path]) -> tuple[set[str], set[str]]:
    """Return the symbols the objects define and those they leave undefined."""
    defined: set[str] = set()
    undefined: set[str] = set()
    out = subprocess.check_output([NM, *map(str, objects)], text=True)
    for line in out.splitlines():
        fields = line.split()
        if len(fields) == 2 and fields[0] == "U":
            undefined.add(fields[1])
        elif len(fields) == 3:
            defined.add(fields[2])
    return defined, undefined


def script_symbols(paths: list[Path]) -> dict[str, int]:
    symbols: dict[str, int] = {}
    for path in paths:
        for line in path.read_text(encoding="utf-8").splitlines():
            if m := ASSIGN_RE.match(line):
                symbols[m.group(1)] = int(m.group(2), 16)
    return symbols


def sections(path: Path) -> list[tuple[str, int]]:
    """Return (name, size) of each section of an object, in file order."""
    result: list[tuple[str, int]] = []
    out = subprocess.check_output([READELF, "-WS", str(path)], text=True)
    for line in out.splitlines():
        if m := SECTION_RE.match(line):
            result.append((m.group(1), int(m.group(3), 16)))
    return result


def c_jump_tables(
    functions: list[tuple[str, bool]],
    objects: list[Path],
    data_sizes: dict[str, int],
) -> tuple[dict[str, tuple[Path, int, int]], set[str]]:
    """Return the C objects that bring jump tables, keyed by the section of
    their first table: (object, .rodata size, span of the replaced tables),
    and the table sections they replace."""
    replaced: dict[str, tuple[Path, int, int]] = {}
    dropped: set[str] = set()
    for (name, is_c), path in zip(functions, objects):
        if not is_c:
            continue
        size = dict(sections(path)).get(".rodata", 0)
        if not size:
            continue
        tables = function_tables(name)
        if not tables:
            raise ValueError(f"{name}: .rodata but no jump table in its assembly")
        keys = [f".rodata.{label}" for label, _ in tables]
        missing = [key for key in keys if key not in data_sizes]
        if missing:
            raise ValueError(f"{name}: no data section {', '.join(missing)}")
        span = sum(data_sizes[key] for key in keys)
        if not 0 <= span - size < 16:
            raise ValueError(f"{name}: .rodata=0x{size:X}, its tables span 0x{span:X}")
        replaced[keys[0]] = (path, size, span)
        dropped.update(keys)
    return replaced, dropped


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--main-c", type=Path, required=True)
    ap.add_argument("--asm", type=Path, required=True, help="asm/800.s")
    ap.add_argument("--c-dir", type=Path, required=True)
    ap.add_argument("--asm-dir", type=Path, required=True)
    ap.add_argument("--header", type=Path, required=True)
    ap.add_argument(
        "--data", type=Path, required=True, help="scripts/split_data.py object"
    )
    ap.add_argument("--symbols", type=Path, nargs="*", default=[])
    ap.add_argument(
        "--pad-before",
        action="append",
        default=[],
        metavar="FUNCTION=BYTES",
        help="insert zero bytes before a function (shift test)",
    )
    ap.add_argument("-o", "--output", type=Path, required=True)
    args = ap.parse_args()

    functions = main_c_functions(args.main_c)
    order, gaps = rom_layout(args.asm)
    if [name for name, _ in functions] != order:
        print(
            f"error: {args.main_c} does not list the functions of {args.asm} "
            "in ROM order",
            file=sys.stderr,
        )
        return 1

    padding = {}
    for item in args.pad_before:
        name, _, count = item.partition("=")
        padding[name] = int(count, 0)

    objects = [
        (args.c_dir if is_c else args.asm_dir) / f"{name}.o" for name, is_c in functions
    ]
    data_sections = [
        (name, size)
        for name, size in sections(args.data)
        if len(name.split(".", 2)) == 3 and name.split(".")[1] in DATA_KINDS
    ]
    data_sizes = dict(data_sections)
    try:
        replaced, dropped = c_jump_tables(functions, objects, data_sizes)
    except ValueError as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1

    defined, undefined = nm_symbols([args.header, *objects, args.data])
    gap_labels = {
        label for words in gaps.values() for _, _, names in words for label in names
    }
    known = script_symbols(args.symbols)
    needed = sorted(undefined - defined - gap_labels - {"_gp"})
    unresolved = [name for name in needed if name not in known]
    if unresolved:
        print(f"error: undefined symbols: {', '.join(unresolved)}", file=sys.stderr)
        return 1

    lines = [
        "/* Generated by scripts/gen_link_script.py; do not edit. */",
        "SECTIONS",
        "{",
        "    .header : AT(0) SUBALIGN(2)",
        "    {",
        f"        {args.header}(.data);",
        "    }",
        "    .main 0x80010000 : AT(SIZEOF(.header)) SUBALIGN(4)",
        "    {",
        "        FILL(0x00000000);",
    ]
    for (name, _), path in zip(functions, objects):
        if name in padding:
            lines.append(f"        . += 0x{padding[name]:X};")
        lines.append(f"        {path}(.text);")
        for address, word, names in gaps.get(name, []):
            lines += [
                f"        {label} = .;" for label in names if label not in defined
            ]
            lines.append(f"        LONG(0x{word:08X}); /* 0x{address:08X} */")
    lines.append("    }")

    # One output section per run of data sections of a kind; a C jump table
    # gets its own, since its object aligns it to 8 and the ROM may have it
    # at 4 (jtbl_80068944).
    run: list[str] = []
    run_kind: str | None = None
    count = 0
    previous = ".main"

    def flush() -> None:
        nonlocal run, count, previous
        if not run:
            return
        kind = run_kind or ""
        noload = " (NOLOAD)" if kind == "sbss" else ""
        previous = f".{kind}.{count}"
        lines.append(f"    {previous}{noload} :")
        lines.append("    {")
        if kind == "sdata" and count == 0:
            lines.append("        _gp = .;")
        if kind == "sbss" and count == 0:
            lines.append("        __bss_start = .;")
        lines.extend(run)
        lines.append("    }")
        run = []
        count += 1

    for section, _ in data_sections:
        kind = section.split(".")[1]
        if kind != run_kind:
            flush()
            run_kind = kind
            count = 0
        if section in replaced:
            path, size, span = replaced[section]
            flush()
            # An explicit address: ld would align the section start to the
            # object's alignment, whatever SUBALIGN says.
            lines.append(
                f"    .{kind}.{count} . : "
                f"AT(LOADADDR({previous}) + SIZEOF({previous})) SUBALIGN(4)"
            )
            previous = f".{kind}.{count}"
            lines.append("    {")
            lines.append(f"        {path}(.rodata);")
            lines += ["        LONG(0x00000000);"] * ((span - size) // 4)
            lines.append("    }")
            count += 1
            continue
        if section in dropped:
            continue
        run.append(f"        {args.data}({section});")
    flush()

    lines.append("    /* bss symbols move with the image. */")
    for name in needed:
        address = known[name]
        if BSS_START <= address <= BSS_END:
            lines.append(f"    {name} = __bss_start + 0x{address - BSS_START:X};")
        else:
            lines.append(f"    {name} = 0x{address:08X};")
    lines += [
        "    /DISCARD/ :",
        "    {",
        "        *(*);",
        "    }",
        "}",
    ]
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text("\n".join(lines) + "\n", encoding="utf-8")

    c_count = sum(is_c for _, is_c in functions)
    print(
        f"Wrote {args.output}: {len(functions)} functions ({c_count} C), "
        f"{sum(map(len, gaps.values()))} padding words, "
        f"{len(data_sections)} data sections, {len(replaced)} C jump tables"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
