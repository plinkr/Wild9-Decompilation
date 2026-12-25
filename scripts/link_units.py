#!/usr/bin/env python3
"""Write the linker script of the executable from its translation units (make build).

The units are linked in the order of config/link_order.txt, which is the
original link order, and every section goes in that order: nothing here reads the
original image, its disassembly or an address. What the original linker did
besides is alignment:

- .text, .rodata and the Sony library's .data: each object starts at the next
  word. GNU as has padded the library's sections to 16 bytes, which is the
  padding between its objects.
- the game's .data, .sdata and .sbss: each variable at its own alignment (the
  bytes of the background colour are not aligned), each object's .sbss at 8.
- .bss: each variable of the game and each object of the library at 16 bytes,
  the alignment their sections have.
- commons: after the units' .sbss or .bss, from the next multiple of 8, in the
  order of config/commons.txt, with the size the units declare; one above 4
  bytes is aligned to 8, any other to 4.

It defines the segment symbols the header and SNMAIN use (layout.SEGMENT_SYMBOLS
has their original values), `_gp`, and the second names of
config/data_aliases.txt.

`--pad-before LABEL=BYTES` (make shift-test) puts zeros before a unit's section,
named by a symbol at its start or by the first label config/unit_labels.txt gives
it, or before a common.
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

from layout import data_aliases
from units import link_order, sections, symbols

READELF = "mipsel-linux-gnu-readelf"

KINDS = ("text", "rodata", "data", "sdata", "sbss", "bss")
# Sections with contents that are not part of the image.
NOT_LOADED = (".pdr", ".comment", ".mdebug", ".gnu", ".MIPS", ".reginfo")

ORI_LO_RE = re.compile(r"\bori\s+\$\w+,\s*\$\w+,\s*%lo\(([^)]+)\)")


def commons(objects: list[Path]) -> dict[str, int]:
    """Return name -> size of the commons, the largest when two units share one."""
    sizes: dict[str, int] = {}
    out = subprocess.check_output([READELF, "-Ws", *map(str, objects)], text=True)
    for fields in map(str.split, out.splitlines()):
        if len(fields) == 8 and fields[6] == "COM":
            sizes[fields[7]] = max(sizes.get(fields[7], 0), int(fields[2], 0))
    return sizes


def common_lines(
    path: Path, sizes: dict[str, int], padding: dict[str, int]
) -> dict[str, list[str]]:
    """Return the script lines of each block ([sbss], [bss]) of commons.txt.

    Takes from `padding` the commons it pads.
    """
    blocks: dict[str, list[str]] = {}
    seen: set[str] = set()
    lines: list[str] | None = None
    for raw in path.read_text(encoding="utf-8").splitlines():
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        if line.startswith("["):
            if line not in ("[sbss]", "[bss]"):
                raise ValueError(f"{path}: {line} is neither [sbss] nor [bss]")
            lines = blocks.setdefault(line.strip("[]"), [])
        elif lines is None:
            raise ValueError(f"{path}: {line} comes before [sbss] and [bss]")
        elif line.startswith("+"):
            lines.append(f"        . += {int(line[1:])};")
        elif line in seen or line not in sizes:
            raise ValueError(f"{path}: {line} is listed twice or no unit defines it")
        else:
            seen.add(line)
            align = 8 if sizes[line] > 4 else 4
            pad = f". += 0x{padding.pop(line):X}; " if line in padding else ""
            lines.append(
                f"        . = ALIGN({align}); {pad}{line} = .; . += 0x{sizes[line]:X};"
            )
    if missing := sorted(set(sizes) - seen):
        raise ValueError(f"{path} does not list {', '.join(missing)}")
    return blocks


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--link-order", type=Path, required=True)
    ap.add_argument("--src-dir", type=Path, required=True)
    ap.add_argument("--unit-dir", type=Path, required=True)
    ap.add_argument("--header", type=Path, required=True)
    ap.add_argument("--commons", type=Path, required=True)
    ap.add_argument("--unit-labels", type=Path, required=True)
    ap.add_argument("--pad-before", action="append", default=[], metavar="LABEL=BYTES")
    ap.add_argument("-o", "--output", type=Path, required=True)
    args = ap.parse_args()

    units = link_order(args.link_order)
    sources = [
        path.relative_to(args.src_dir).with_suffix("").as_posix()
        for directory in ("game", "sdk")
        for path in (args.src_dir / directory).rglob("*.[cs]")
    ]
    if sorted(units) != sorted(sources):
        wrong = sorted(
            u
            for u in {*units, *sources}
            if units.count(u) != 1 or sources.count(u) != 1
        )
        raise ValueError(
            f"{args.link_order} and {args.src_dir} must have each unit once: "
            + ", ".join(wrong)
        )
    objects = [(name, args.unit_dir / f"{name}.o") for name in units]

    padding = {
        label: int(count, 0)
        for label, _, count in (item.partition("=") for item in args.pad_before)
    }
    anonymous: dict[str, str] = {}
    for line in args.unit_labels.read_text(encoding="utf-8").splitlines():
        fields = line.split("#", 1)[0].split()
        if not fields:
            continue
        if len(fields) != 2 or fields[0] not in units:
            raise ValueError(f"{args.unit_labels}: not `<unit> <label>`: {line}")
        anonymous.setdefault(fields[0], fields[1])

    # (unit, object, section) of every section of a kind, in link order.
    placed: dict[str, list[tuple[str, Path, str]]] = {}
    pads: dict[tuple[Path, str], int] = {}
    for name, obj in objects:
        starts: dict[str, set[str]] = {}
        for sym in symbols(obj):
            if sym.value == 0:
                starts.setdefault(sym.section, set()).add(sym.name)
        filled = {s.name: s for s in sections(obj).values() if s.size}
        if name in anonymous:
            # The literals' section: `.sdata` in a unit with short ones only.
            literals = ".rodata" if ".rodata" in filled else ".sdata"
            starts.setdefault(literals, set()).add(anonymous[name])
        for section in filled.values():
            kind = section.name.split(".")[1] if "." in section.name else ""
            if kind not in KINDS:
                if section.kind in ("PROGBITS", "NOBITS") and not (
                    section.name.startswith(NOT_LOADED)
                ):
                    raise ValueError(f"{obj}: no place for section {section.name}")
                continue
            if kind == "data" and name.startswith("sdk/"):
                kind = "sdk_data"
            placed.setdefault(kind, []).append((name, obj, section.name))
            for label in starts.get(section.name, set()) & padding.keys():
                pads[obj, section.name] = padding.pop(label)
    blocks = common_lines(args.commons, commons([obj for _, obj in objects]), padding)
    if padding:
        raise ValueError(f"no section or common starts at {', '.join(padding)}")

    def output(
        kind: str, head: str, start: tuple[str, ...] = (), end: tuple[str, ...] = ()
    ) -> list[str]:
        lines = [f"    .{kind} {head}", "    {"]
        previous = None
        for i, (_, obj, section) in enumerate(placed[kind]):
            if kind == "sbss" and obj != previous:
                lines.append("        . = ALIGN(8);")
            previous = obj
            if pad := pads.get((obj, section)):
                lines.append(f"        . += 0x{pad:X};")
            if i == 0:
                lines += [f"        {name} = .;" for name in start]
            lines.append(f"        {obj}({section});")
        if kind in blocks:
            lines += ["        . = ALIGN(8);", *blocks[kind]]
        lines += [f"        {name} = .;" for name in end]
        return [*lines, "    }"]

    lines = [
        "/* Generated by scripts/link_units.py; do not edit. */",
        "SECTIONS",
        "{",
        "    .header 0 : AT(0) SUBALIGN(4)",
        "    {",
        f"        {args.header}(.data);",
        "    }",
        *output("text", "0x80010000 : AT(SIZEOF(.header)) SUBALIGN(4)"),
        # The header's load address: the start of the section, padding included.
        "    __text_start = ADDR(.text);",
        *output("rodata", ". : SUBALIGN(4)"),
        *output("data", "ALIGN(4) :", ("__data_start",)),
        *output("sdk_data", "ALIGN(8) : SUBALIGN(4)", (), ("__data_end",)),
        *output("sdata", ". :", ("_gp",)),
        *output("sbss", "ALIGN(8) (NOLOAD) :", ("__sbss_start",)),
        *output("bss", "ALIGN(16) (NOLOAD) :", ("__bss_start",), ("__bss_end",)),
        "    __text_length = SIZEOF(.text);",
        "    __data_length = __data_end - __data_start;",
        "    __bss_length = __bss_end - __bss_start;",
        "    /* The image is padded to 2048 bytes. */",
        (
            "    __text_size = ALIGN(LOADADDR(.sdata) + SIZEOF(.sdata), 2048)"
            " - SIZEOF(.header);"
        ),
        *(f"    {alias} = {target};" for alias, target in data_aliases().items()),
        "    /DISCARD/ :",
        "    {",
        "        *(*);",
        "    }",
        "}",
    ]
    # The handwritten game code builds addresses with `lui` and `ori`, which is
    # right only while the low half is below 0x8000.
    pairs: set[str] = set()
    for name, _ in objects:
        source = args.src_dir / f"{name}.s"
        if source.is_file():
            pairs.update(ORI_LO_RE.findall(source.read_text(encoding="utf-8")))
    lines += [
        f'ASSERT((({name}) & 0x8000) == 0, "lui/ori pair: low half of {name} too high")'
        for name in sorted(pairs)
    ]
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"Wrote {args.output}: {len(objects)} objects")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except ValueError as exc:
        print(f"error: {exc}", file=sys.stderr)
        raise SystemExit(1)
