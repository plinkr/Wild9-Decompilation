#!/usr/bin/env python3
"""Write the linker script of a link with some units left out (make relink UNITS=).

The full link is scripts/link_units.py's; this one takes the functions and the
data of the units that are not listed from the disassembly.

Every function is its own object, placed in ROM order: the C object of each
function src/main.c includes, the assembly object of each INCLUDE_ASM entry
and of each function of an INCLUDE_UNIT entry (a unit whose function files
are retired), which a linked unit replaces.
Words of asm/800.s that lie outside every function (padding between the
original objects, and two data objects of the Sony library, D_80057FB4 and
D_8005CE84) are emitted as LONGs after the function they follow, with their
splat labels, unless the `.text` of a linked unit covers them.

The data segment comes from scripts/split_data.py, one section per data
object, in ROM order: `.rodata` (strings and jump tables), `.data`, `.sdata`
(`_gp` is its start) and the start of `.sbss`. A C function whose switch has
a jump table brings it in its own `.rodata`, which takes the place of the
table's section (with the zero padding the ROM label spans after it).

The data objects a C function file defines (scripts/data_symbols.py) are
placed NOLOAD at the data object's label, over its bytes. The `.bss` of a Sony
unit is placed whole, past the image.

A translation unit object (`--unit`) takes the place of the objects of the
functions it defines and of the sections of the data labels it defines. Its
commons (tentative definitions, which two units may share) resolve to the
data label of the same name or to the bss symbol defined here.

Symbols of the splat symbol files are defined here: bss symbols relative to
a `.sbss` label, so they move with the image, the others at their address. A
second name of a bss symbol (config/data_aliases.txt) is defined with it;
split_data.py defines the second names of the other data objects. The segment
symbols SNMAIN uses (layout.SEGMENT_SYMBOLS) are defined here too. Any other
undefined symbol is an error.

Addresses come from names only through splat's output: the `dlabel`s of its
data files (`--data-src`) and its symbol files (`--symbols`), so a data
symbol may have any name.
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from data_symbols import split_section_symbol
from jump_tables import function_tables
from layout import SEGMENT_SYMBOLS, data_address, data_labels, function_address
from units import main_c_entries, symbols, unit_functions

NM = "mipsel-linux-gnu-nm"
READELF = "mipsel-linux-gnu-readelf"
OBJCOPY = "mipsel-linux-gnu-objcopy"

BSS_START = 0x800776D0
BSS_END = 0x800812B8  # D_800812B8, where entrypoint stops clearing

GLABEL_RE = re.compile(r"^glabel ([A-Za-z_][A-Za-z0-9_]*)\s*$")
ENDLABEL_RE = re.compile(r"^endlabel ([A-Za-z_][A-Za-z0-9_]*)\s*$")
LABEL_RE = re.compile(r"^\s*(?:dlabel|alabel) ([A-Za-z_][A-Za-z0-9_]*)\s*$")
WORD_RE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/")
ASSIGN_RE = re.compile(r"^\s*([A-Za-z_.$][A-Za-z0-9_.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
SECTION_RE = re.compile(
    r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]+)"
)
DATA_KINDS = ("rodata", "data", "sdata", "sbss")


def read_aliases(path: Path | None) -> list[tuple[str, str]]:
    """Return (alias, label) pairs of config/data_aliases.txt."""
    if path is None:
        return []
    pairs: list[tuple[str, str]] = []
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if line:
            alias, target = line.split()
            pairs.append((alias, target))
    return pairs


ORI_LO_RE = re.compile(r"\bori\s+\$\w+,\s*\$\w+,\s*%lo\(([^)]+)\)")


def ori_pairs(functions: list[tuple[str, bool]], asm_src: Path) -> list[str]:
    """Return the symbols an INCLUDE_ASM function builds with `lui`/`ori`.

    `%hi` assumes the low half is sign extended (`addiu`); `ori` zero extends
    it, so such a pair is right only while the low half is below 0x8000.
    """
    found: list[str] = []
    for name, is_c in functions:
        if is_c:
            continue
        path = asm_src / f"{name}.s"
        if not path.is_file():
            continue
        for m in ORI_LO_RE.finditer(path.read_text(encoding="utf-8")):
            if m.group(1) not in found:
                found.append(m.group(1))
    return found


def main_c_functions(main_c: Path, unit_dir: Path) -> list[tuple[str, bool]]:
    """Return (function, is_c) in src/main.c order.

    The functions of an INCLUDE_UNIT line are those its object defines; they
    have no function file, so a link without the unit takes their assembly.
    """
    result: list[tuple[str, bool]] = []
    for kind, name in main_c_entries(main_c):
        if kind != "unit":
            result.append((name, kind == "c"))
            continue
        obj = unit_dir / f"{name}.o"
        if not obj.is_file():
            raise ValueError(f'no {obj} for INCLUDE_UNIT("{name}")')
        result += [(function, False) for function in unit_functions(obj)]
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
    """Return the symbols the objects define and those they leave undefined.

    A common (a game unit's tentative definition) is placed like an undefined
    bss symbol, unless an object defines it: several units may hold the same
    common, which then resolves to that one address.
    """
    defined: set[str] = set()
    undefined: set[str] = set()
    out = subprocess.check_output([NM, *map(str, objects)], text=True)
    for line in out.splitlines():
        fields = line.split()
        if len(fields) == 2 and fields[0] == "U":
            undefined.add(fields[1])
        elif len(fields) == 3 and fields[1] == "C":
            undefined.add(fields[2])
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


def data_bytes(data: Path, section: str) -> bytes:
    """Return the contents of one section of the data object."""
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / "section.bin"
        subprocess.run(
            [OBJCOPY, "-O", "binary", "-j", section, str(data), str(out)],
            check=True,
        )
        return out.read_bytes()


def bss_start(path: Path, addresses: dict[str, int]) -> int:
    """Return the ROM address of a Sony unit's `.bss`, one section for all its
    uninitialized statics: each one the ROM has a label for must agree."""
    starts = {
        addresses[sym.name] - sym.value
        for sym in symbols(path)
        if sym.section == ".bss" and sym.name in addresses
    }
    if len(starts) != 1:
        found = ", ".join(f"0x{start:08X}" for start in sorted(starts)) or "none"
        raise ValueError(f"{path}: its .bss symbols give no single start ({found})")
    return starts.pop()


def defined_data(
    functions: list[tuple[str, bool]],
    objects: list[Path],
    data_sections: list[tuple[str, int]],
    addresses: dict[str, int],
    skip: frozenset[tuple[Path, str]] = frozenset(),
) -> list[str]:
    """Return output sections for the data objects C function files define.

    scripts/data_symbols.py gives each one a section named like the data
    object's own (`.sbss.D_800776E8`). Every function of a module includes
    its `static` tables, so several objects carry a copy: each copy is
    placed NOLOAD at the data object's label, which keeps the image bytes
    (scripts/match_function.py has compared the initialized copies with the
    ROM) and moves with it. The explicit LMA keeps ld from warning that dot
    moved backwards.

    A Sony unit has one `.bss` for all its statics (PUTCHAR's buffer), past
    the image like the bss symbols: it is placed as a whole (bss_start).
    """
    # (address, label, size, kind) of every data section, in ROM order.
    labelled: list[tuple[int, str, int, str]] = []
    for section, size in data_sections:
        _, kind, label = section.split(".", 2)
        labelled.append((addresses[label], label, size, kind))
    lines: list[str] = []
    for (name, is_c), path in zip(functions, objects):
        if not is_c:
            continue
        for section, size in sections(path):
            split = split_section_symbol(section)
            if not size or (path, section) in skip:
                continue
            if section == ".bss":
                kind, symbol = "bss", ".bss"
                address = bss_start(path, addresses)
            elif split is None:
                continue
            else:
                kind, symbol = split[0].lstrip("."), split[1]
                # An object no code reaches at its start has no splat label
                # unless symbols/ names it: its name gives its address.
                try:
                    address = addresses.get(symbol) or data_address(symbol)
                except ValueError as exc:
                    raise ValueError(f"{name}: cannot place {symbol}: {exc}") from None
            # The data object's label at or before the address (splat may
            # have split the object at the elements a function reaches).
            holder = [entry for entry in labelled if entry[0] <= address]
            sbss_end = max(
                (a + s for a, _, s, k in labelled if k == "sbss"), default=BSS_START
            )
            if kind in ("sbss", "bss") and sbss_end <= address <= BSS_END:
                # A static past the image (main's s_ScreenFeedbackPrims0):
                # it follows the bss symbols (__bss_tail). Aligned to 4 at
                # most: GNU as aligns a Sony object's .bss to 16, and a
                # shift of fewer bytes (make shift-test) would misplace it.
                align = min(4, address & -address)
                place = f"__bss_tail + 0x{address - sbss_end:X}"
                lines += [
                    (
                        f"    {section}.{name} {place} (NOLOAD) :"
                        f" AT(LOADADDR(.main) + {place} - ADDR(.main)) SUBALIGN({align})"
                    ),
                    "    {",
                    f"        {path}({section});",
                    "    }",
                ]
                continue
            if not holder or holder[-1][3] != kind:
                raise ValueError(f"{name}: no {kind} data label holds {symbol}")
            start, label, _, _ = holder[-1]
            end = next((a + s for a, _, s, k in reversed(labelled) if k == kind), start)
            if address + size > end:
                raise ValueError(
                    f"{name}: {symbol} (0x{size:X} bytes) runs past .{kind}"
                )
            place = label if start == address else f"{label} + 0x{address - start:X}"
            lines += [
                (
                    f"    {section}.{name} {place} (NOLOAD) :"
                    f" AT(LOADADDR(.main) + {place} - ADDR(.main))"
                ),
                "    {",
                f"        {path}({section});",
                "    }",
            ]
    return lines


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--main-c", type=Path, required=True)
    ap.add_argument("--asm", type=Path, required=True, help="asm/800.s")
    ap.add_argument("--c-dir", type=Path, required=True)
    ap.add_argument("--asm-dir", type=Path, required=True)
    ap.add_argument(
        "--asm-src",
        type=Path,
        default=Path("asm/nonmatchings/main"),
        help="sources of the --asm-dir objects",
    )
    ap.add_argument("--header", type=Path, required=True)
    ap.add_argument(
        "--data", type=Path, required=True, help="scripts/split_data.py object"
    )
    ap.add_argument(
        "--data-src",
        type=Path,
        nargs="+",
        required=True,
        help="splat's data files (asm/data/*.s), for the address of each label",
    )
    ap.add_argument("--symbols", type=Path, nargs="*", default=[])
    ap.add_argument(
        "--aliases",
        type=Path,
        help="config/data_aliases.txt: a second name of a bss symbol is defined with it",
    )
    ap.add_argument(
        "--pad-before",
        action="append",
        default=[],
        metavar="FUNCTION=BYTES",
        help="insert zero bytes before a function or a data label (shift test)",
    )
    ap.add_argument(
        "--unit",
        type=Path,
        action="append",
        default=[],
        help="a translation unit object: replaces the functions and data labels it defines",
    )
    ap.add_argument(
        "--unit-dir",
        type=Path,
        default=Path("build/units"),
        help="unit objects, for the functions of src/main.c's INCLUDE_UNIT lines",
    )
    ap.add_argument(
        "--unit-labels",
        type=Path,
        help="data labels a unit replaces without defining them (anonymous literals): "
        "lines `UNIT LABEL`, UNIT the source path under src/ without .c",
    )
    ap.add_argument("-o", "--output", type=Path, required=True)
    args = ap.parse_args()

    try:
        functions = main_c_functions(args.main_c, args.unit_dir)
    except ValueError as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1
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
    padded: set[str] = set()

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

    # Translation units: the functions and data labels each one defines.
    unit_of_function: dict[str, Path] = {}
    unit_of_label: dict[str, Path] = {}
    unit_split_label: dict[str, tuple[Path, str]] = {}
    names = [name for name, _ in functions]
    labels = {section.split(".", 2)[2]: section for section, _ in data_sections}
    for unit in args.unit:
        # A game unit's data comes one section per symbol (data_symbols.py).
        # A symbol that is a data label takes that label's place; any other
        # is placed over the object that holds it (defined_data).
        split: set[str] = set()
        for name, _ in sections(unit):
            pair = split_section_symbol(name)
            if pair is None:
                continue
            split.add(pair[1])
            if pair[1] in labels:
                unit_split_label[pair[1]] = (unit, name)
        out = subprocess.check_output([NM, str(unit)], text=True)
        for line in out.splitlines():
            fields = line.split()
            if len(fields) != 3:
                continue
            if fields[1] in "Tt" and fields[2] in names:
                unit_of_function[fields[2]] = unit
            elif (
                fields[1] in "DdBbRrSsGg"
                and fields[2] in labels
                and fields[2] not in split
            ):
                unit_of_label[fields[2]] = unit
    if args.unit_labels:
        for line in args.unit_labels.read_text(encoding="utf-8").splitlines():
            fields = line.split("#", 1)[0].split()
            if not fields:
                continue
            unit_name, label = fields
            matches = [
                unit
                for unit in args.unit
                if unit.as_posix().endswith(f"/{unit_name}.o")
            ]
            if not matches:
                continue  # that unit is not linked
            if label not in labels:
                print(
                    f"error: {args.unit_labels}: no data label {label}", file=sys.stderr
                )
                return 1
            unit_of_label[label] = matches[0]
    # A data label a unit defines as a global would be defined twice: the link
    # takes a copy of the data object where that label is weak, so the data
    # object's own references to it (SNMAIN's word for the start of .data,
    # g_ScreenFeedbackColor) reach the unit's definition. A common stays the
    # data object's: the label defines it.
    unit_globals = sorted(
        line.split()[2]
        for unit in args.unit
        for line in subprocess.check_output(
            [NM, "-g", "--defined-only", str(unit)], text=True
        ).splitlines()
        if len(line.split()) == 3
        and line.split()[1] != "C"
        and line.split()[2] in labels
    )
    unit_objects = [
        path for (name, _), path in zip(functions, objects) if name in unit_of_function
    ]
    linked_objects = [p for p in objects if p not in unit_objects] + list(args.unit)
    # A label a unit replaces with a `static` that another object still names
    # (entrypoint clears the bss from D_800776D0, the main module's first
    # static): the script defines it where the unit's object starts, and the
    # data object's copy becomes local.
    _, outside = nm_symbols([args.header, *linked_objects])
    static_labels = sorted(
        label
        for label in unit_split_label
        if label in outside and label not in unit_globals
    )
    if unit_globals or static_labels:
        localized = args.output.with_suffix(".data.o")
        subprocess.run(
            [
                OBJCOPY,
                *[f"--weaken-symbol={name}" for name in unit_globals],
                *[f"--localize-symbol={name}" for name in static_labels],
                str(args.data),
                str(localized),
            ],
            check=True,
        )
        args.data = localized
    defined, undefined = nm_symbols([args.header, *linked_objects, args.data])
    gap_labels = {
        label for words in gaps.values() for _, _, names in words for label in names
    }
    known = script_symbols(args.symbols)
    for alias, target in read_aliases(args.aliases):
        if target in known:
            known.setdefault(alias, known[target])
    # Name -> address of every data label and bss symbol.
    addresses = {**known, **data_labels(args.data_src)}
    missing = [label for label in labels if label not in addresses]
    if missing:
        print(
            f"error: data sections without a label in {', '.join(map(str, args.data_src))}: "
            + ", ".join(missing),
            file=sys.stderr,
        )
        return 1
    needed = sorted(undefined - defined - gap_labels - {"_gp", "__text_size", *SEGMENT_SYMBOLS})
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
    # A unit's .text, then each (unit, kind) of its data sections.
    placed_units: set[Path | tuple[Path, str]] = set()
    # The ROM range of each unit's .text: the words between its functions, before
    # the first (a version record) and after the last (padding) are its own.
    unit_text: list[tuple[int, int]] = []
    for unit in args.unit:
        for sym in symbols(unit):
            if sym.name in unit_of_function:
                start = function_address(sym.name) - sym.value
                unit_text.append((start, start + dict(sections(unit))[".text"]))
                break
    for (name, _), path in zip(functions, objects):
        unit = unit_of_function.get(name)
        # Only before a unit's first function: the rest are inside its .text.
        if name in padding and unit not in placed_units:
            lines.append(f"        . += 0x{padding[name]:X};")
            padded.add(name)
        if unit is None:
            lines.append(f"        {path}(.text);")
        elif unit not in placed_units:
            # The unit's functions are consecutive in the ROM.
            lines.append(f"        {unit}(.text);")
            placed_units.add(unit)
        for address, word, names in gaps.get(name, []):
            if any(start <= address < end for start, end in unit_text):
                continue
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
    loaded = ".main"
    # _gp is the start of .sdata, whichever object comes first.
    gp_defined = False

    def flush() -> None:
        nonlocal run, count, previous, loaded, gp_defined
        if not run:
            return
        kind = run_kind or ""
        noload = " (NOLOAD)" if kind == "sbss" else ""
        previous = f".{kind}.{count}"
        if not noload:
            loaded = previous
        lines.append(f"    {previous}{noload} :")
        lines.append("    {")
        # Padding before the section's first label (shift test) moves the
        # section's start symbols with it.
        while run and run[0].lstrip().startswith(". +="):
            lines.append(run.pop(0))
        if kind == "sdata" and not gp_defined:
            lines.append("        _gp = .;")
            gp_defined = True
        if kind == "sbss" and count == 0:
            lines.append("        __sbss_start = .;")
        lines.extend(run)
        lines.append("    }")
        run = []
        count += 1

    covered_until = 0
    for section, _ in data_sections:
        kind = section.split(".")[1]
        if kind != run_kind:
            flush()
            run_kind = kind
            count = 0
        pad = padding.get(section.split(".", 2)[2])
        label = section.split(".", 2)[2]
        label_address = addresses[label]
        if covered_until:
            if label_address < covered_until:
                # splat split the unit's object at the elements code reaches,
                # or labelled the literals that follow it in its section.
                end = label_address + data_sizes[section]
                if end > covered_until:
                    if kind in ("sbss", "bss"):
                        run.append(f"        . += 0x{end - covered_until:X};")
                    else:
                        tail = data_bytes(args.data, section)[
                            covered_until - label_address :
                        ]
                        tail_lines = [f"        BYTE(0x{b:02X});" for b in tail]
                        if not run and lines[-1] == "    }":
                            # Right after a unit's section whose last literal
                            # ends unaligned ("R" in script_native's .sdata):
                            # a new output section would start aligned and
                            # move everything after it.
                            lines[-1:-1] = tail_lines
                        else:
                            run += tail_lines
                    covered_until = end
                continue
            covered_until = 0
        if label in unit_split_label and kind in ("sbss", "bss"):
            unit, unit_section = unit_split_label[label]
            size = dict(sections(unit))[unit_section]
            if pad:
                run.append(f"        . += 0x{pad:X};")
                padded.add(label)
            if label in static_labels:
                run.append(f"        {label} = .;")
            run.append(f"        {unit}({unit_section});")
            if data_sizes[section] > size:
                run.append(f"        . += 0x{data_sizes[section] - size:X};")
            else:
                covered_until = label_address + size
            continue
        if label in unit_split_label:
            unit, unit_section = unit_split_label[label]
            flush()
            size = dict(sections(unit))[unit_section]
            tail = data_bytes(args.data, section)[size:]
            if size > data_sizes[section]:
                covered_until = label_address + size
            # A byte object (the background colour of game/tiles) sits at an
            # odd address: align no further than the label itself.
            align = min(4, label_address & -label_address)
            lines.append(
                f"    .{kind}.{count} . : "
                f"AT(LOADADDR({previous}) + SIZEOF({previous})) SUBALIGN({align})"
            )
            previous = loaded = f".{kind}.{count}"
            lines.append("    {")
            if pad:
                lines.append(f"        . += 0x{pad:X};")
                padded.add(label)
            if kind == "sdata" and not gp_defined:
                lines.append("        _gp = .;")
                gp_defined = True
            if label in static_labels:
                lines.append(f"        {label} = .;")
            lines.append(f"        {unit}({unit_section});")
            lines += [f"        BYTE(0x{b:02X});" for b in tail]
            lines.append("    }")
            count += 1
            continue
        unit = unit_of_label.get(label)
        if unit is not None and kind == "sbss":
            # An assembly unit's whole .sbss (SNMAIN's word).
            if (unit, kind) not in placed_units:
                placed_units.add((unit, kind))
                if pad:
                    run.append(f"        . += 0x{pad:X};")
                    padded.add(label)
                run.append(f"        {unit}(.sbss);")
                run.append(
                    f"        . += 0x{data_sizes[section] - dict(sections(unit))['.sbss']:X};"
                )
            continue
        if unit is not None:
            if (unit, kind) in placed_units:
                continue
            placed_units.add((unit, kind))
            flush()
            unit_size = dict(sections(unit)).get(f".{kind}", 0)
            # The labels the unit defines from here on, and the bytes of the
            # last one past the unit's data (the next object's start, which
            # splat left inside that label).
            covered = [
                s
                for s, _ in data_sections
                if s.split(".")[1] == kind
                and unit_of_label.get(s.split(".", 2)[2]) == unit
            ]
            span = sum(data_sizes[s] for s in covered)
            tail = data_bytes(args.data, covered[-1])[
                unit_size - (span - data_sizes[covered[-1]]) :
            ]
            lines.append(
                f"    .{kind}.{count} . : "
                f"AT(LOADADDR({previous}) + SIZEOF({previous})) SUBALIGN(4)"
            )
            previous = loaded = f".{kind}.{count}"
            lines.append("    {")
            if pad:
                lines.append(f"        . += 0x{pad:X};")
                padded.add(label)
            if kind == "sdata" and not gp_defined:
                lines.append("        _gp = .;")
                gp_defined = True
            lines.append(f"        {unit}(.{kind});")
            lines += [f"        BYTE(0x{b:02X});" for b in tail]
            if unit_size > span:
                # The section's padding covers a label of zeros after it.
                covered_until = label_address + unit_size
            lines.append("    }")
            count += 1
            continue
        if section in replaced:
            path, size, span = replaced[section]
            flush()
            # An explicit address: ld would align the section start to the
            # object's alignment, whatever SUBALIGN says.
            lines.append(
                f"    .{kind}.{count} . : "
                f"AT(LOADADDR({previous}) + SIZEOF({previous})) SUBALIGN(4)"
            )
            previous = loaded = f".{kind}.{count}"
            lines.append("    {")
            if pad:
                lines.append(f"        . += 0x{pad:X};")
                padded.add(label)
            lines.append(f"        {path}(.rodata);")
            lines += ["        LONG(0x00000000);"] * ((span - size) // 4)
            lines.append("    }")
            count += 1
            continue
        if section in dropped:
            continue
        if pad:
            run.append(f"        . += 0x{pad:X};")
            padded.add(label)
        run.append(f"        {args.data}({section});")
    flush()
    unplaced = sorted(set(padding) - padded)
    if unplaced:
        print(
            "error: no padding can go before "
            + ", ".join(unplaced)
            + ": neither a function outside a unit, a unit's first function nor "
            "the start of a data section (a bss symbol past the last .sbss "
            "section moves with __bss_tail)",
            file=sys.stderr,
        )
        return 1
    # The end of the last .sbss section: where the bss without a data
    # section starts.
    if run_kind == "sbss" and lines[-1] == "    }":
        lines.insert(len(lines) - 1, "        __bss_tail = .;")
    # The header's .text size: the loaded image after the header, padded to
    # 2048 bytes as the PS-X EXE writer did.
    lines.append(
        f"    __text_size = ALIGN(LOADADDR({loaded}) + SIZEOF({loaded}), 2048)"
        " - SIZEOF(.header);"
    )

    try:
        # A unit replaces its functions' objects; the data sections a game
        # unit defines (data_symbols.py) are placed like theirs.
        kept = [
            (entry, path)
            for entry, path in zip(functions, objects)
            if entry[0] not in unit_of_function
        ]
        lines += defined_data(
            [entry for entry, _ in kept] + [(unit.stem, True) for unit in args.unit],
            [path for _, path in kept] + list(args.unit),
            data_sections,
            addresses,
            frozenset(unit_split_label.values()),
        )
    except ValueError as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1

    # The bss symbols past the image (no data section) follow the end of the
    # last .sbss section, those inside it the label that holds them, so
    # both move with padding inserted anywhere before them.
    sbss = [
        (addresses[label], label, size)
        for section, size in data_sections
        if section.startswith(".sbss.") and (label := section.split(".", 2)[2])
    ]
    tail = sbss[-1][0] + sbss[-1][2] if sbss else BSS_START
    # The segment symbols of SNMAIN (sdk/libsn/snmain); the first .data object is
    # main's g_ScreenFeedbackColor.
    bss = SEGMENT_SYMBOLS["__bss_start"] - tail
    lines += [
        "    __text_start = ADDR(.main);",
        "    __text_length = SIZEOF(.main);",
        "    __data_start = g_ScreenFeedbackColor;",
        "    __data_length = _gp - __data_start;",
        f"    __bss_start = __bss_tail + 0x{bss:X};",
        f"    __bss_length = 0x{SEGMENT_SYMBOLS['__bss_length']:X};",
        "    __bss_end = __bss_start + __bss_length;",
        "    /* bss symbols move with the image. */",
    ]
    for name in needed:
        address = known[name]
        holder = [entry for entry in sbss if entry[0] <= address]
        if tail <= address <= BSS_END and sbss:
            lines.append(f"    {name} = __bss_tail + 0x{address - tail:X};")
        elif holder and BSS_START <= address < tail:
            start, label, _ = holder[-1]
            lines.append(f"    {name} = {label} + 0x{address - start:X};")
        elif BSS_START <= address <= BSS_END:
            lines.append(f"    {name} = __sbss_start + 0x{address - BSS_START:X};")
        else:
            lines.append(f"    {name} = 0x{address:08X};")
    lines += [
        "    /DISCARD/ :",
        "    {",
        "        *(*);",
        "    }",
        "}",
    ]
    linked_asm = [entry for entry in functions if entry[0] not in unit_of_function]
    for symbol in ori_pairs(linked_asm, args.asm_src):
        lines.append(
            f'ASSERT((({symbol}) & 0x8000) == 0, "lui/ori pair: low half of {symbol} too high")'
        )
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
