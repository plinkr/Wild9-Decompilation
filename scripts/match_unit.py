#!/usr/bin/env python3
"""Link one translation unit object in its ROM range and compare it (make match-unit).

The unit's .text goes where its first known symbol says, each data
section to the address of the symbols it defines: one object per section
for a game unit (scripts/data_symbols.py), one section per kind for a Sony
object. A section that defines no symbol holds the jump tables and literals
config/unit_labels.txt assigns to the unit, and goes to the first of their
labels. Undefined symbols and commons (tentative definitions) resolve to
their addresses in the original ELF. A name it does not define is an error,
even when it carries an address: the build would not resolve it either.

Then it checks that every function and every data symbol the original ELF
knows lies at its original address, and compares the .text and each
initialized data section with the ROM. Prints `<unit>: MATCH` and exits 0,
or `MISMATCH` with the misplaced symbols and, for the code, a verdict and
the first differing bytes of each function, and exits 1.
"""

from __future__ import annotations

import argparse
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

from layout import SEGMENT_SYMBOLS, data_address, data_aliases
from units import sections, symbols, unit_functions

LD = "mipsel-linux-gnu-ld"
NM = "mipsel-linux-gnu-nm"
OBJCOPY = "mipsel-linux-gnu-objcopy"

DATA_PREFIXES = (
    ".rodata",
    ".rdata",
    ".data",
    ".sdata",
    ".bss",
    ".sbss",
    ".lit4",
    ".lit8",
)
COMPILER_LABELS = {"gcc2_compiled.", "__gnu_compiled_c"}

DISCARD = """    /DISCARD/ :
    {
        *(.reginfo)
        *(.MIPS.abiflags)
        *(.pdr)
        *(.gnu.attributes)
        *(.comment)
        *(.note*)
    }
"""


def nm_defined(path: Path) -> dict[str, tuple[int, int, str]]:
    """Return the defined symbols of an ELF as name -> (address, size, type).

    A symbol without a size (the bss symbols the linker script assigns) has
    size 0.
    """
    result: dict[str, tuple[int, int, str]] = {}
    out = subprocess.check_output([NM, "-S", "-n", str(path)], text=True)
    for fields in map(str.split, out.splitlines()):
        if len(fields) == 3:
            fields.insert(1, "0")
        if len(fields) == 4 and fields[2] not in ("U", "u"):
            result[fields[3]] = (int(fields[0], 16), int(fields[1], 16), fields[2])
    return result


def nm_undefined(obj: Path) -> set[str]:
    out = subprocess.check_output([NM, "-u", str(obj)], text=True)
    return {fields[-1] for fields in map(str.split, out.splitlines()) if fields}


def resolve_symbol_address(
    symbol: str, original: dict[str, tuple[int, int, str]]
) -> int | None:
    """Return the address of a symbol, or of the object an alias names, in the
    original ELF."""
    entry = original.get(data_aliases().get(symbol, symbol))
    return entry[0] if entry is not None else None


def unit_labels(path: Path | None, unit: str) -> list[str]:
    """Return the labels config/unit_labels.txt assigns to the unit."""
    if path is None:
        return []
    labels: list[str] = []
    for line in path.read_text(encoding="utf-8").splitlines():
        fields = line.split("#", 1)[0].split()
        if len(fields) == 2 and fields[0] == unit:
            labels.append(fields[1])
    return labels


def nm_commons(obj: Path) -> set[str]:
    """Return the common symbols of an object."""
    out = subprocess.check_output([NM, str(obj)], text=True)
    return {
        fields[2]
        for fields in map(str.split, out.splitlines())
        if len(fields) == 3 and fields[1] == "C"
    }


def symbol_address(name: str, original: dict[str, tuple[int, int, str]]) -> int | None:
    address = resolve_symbol_address(name, original)
    if address is not None:
        return address
    try:
        # An object no code reaches at its start has no splat label.
        return data_address(name)
    except ValueError:
        return None


def place_sections(
    obj: Path,
    anonymous: list[str],
    original: dict[str, tuple[int, int, str]],
) -> dict[str, int]:
    """Return the address of each data section of the unit."""
    by_section: dict[str, list[tuple[str, int]]] = {}
    for sym in symbols(obj):
        if sym.kind != "FUNC" and sym.name not in COMPILER_LABELS:
            by_section.setdefault(sym.section, []).append((sym.name, sym.value))
    pending = [label for label in anonymous if label in original]
    unknown = [label for label in anonymous if label not in original]
    if unknown:
        raise RuntimeError(f"no data label {', '.join(unknown)} in the original ELF")

    placed: dict[str, int] = {}
    for name, section in sections(obj).items():
        if not name.startswith(DATA_PREFIXES) or section.size == 0:
            continue
        starts: set[int] = set()
        for symbol, value in by_section.get(name, []):
            address = symbol_address(symbol, original)
            if address is None:
                raise RuntimeError(f"{symbol} ({name}) is not in the original ELF")
            starts.add(address - value)
        if not starts:
            if not pending:
                raise RuntimeError(
                    f"{name} defines no symbol and the unit has no "
                    "unit_labels.txt label left for it"
                )
            starts = {min(original[label][0] for label in pending)}
            pending = []
        if len(starts) > 1:
            raise RuntimeError(
                f"the symbols of {name} are not laid out as in the ROM "
                f"(section starts {', '.join(f'0x{a:08X}' for a in sorted(starts))})"
            )
        placed[name] = starts.pop()
    return placed


def link(
    obj: Path,
    text_address: int,
    placed: dict[str, int],
    original: dict[str, tuple[int, int, str]],
    gp: int,
    elf: Path,
) -> None:
    ld_args = [f"--defsym=_gp=0x{gp:08X}"]
    # A common (a tentative definition) is placed like an undefined symbol.
    for symbol in sorted(nm_undefined(obj) | nm_commons(obj)):
        address = resolve_symbol_address(symbol, original)
        if address is None:
            address = SEGMENT_SYMBOLS.get(symbol)
        if address is None:
            raise RuntimeError(
                f"undefined symbol '{symbol}' is not in the original ELF "
                "(a stale name? see symbols/slus_004.25.txt)"
            )
        ld_args.append(f"--defsym={symbol}=0x{address:08X}")
    path = obj.as_posix()
    body = [
        f"    .text 0x{text_address:08X} : SUBALIGN(1)",
        "    {",
        f'        "{path}"(.text)',
        "    }",
    ]
    # SUBALIGN(1): the ROM may hold a jump table at 4 mod 8, where GCC aligns
    # the object's .rodata to 8.
    for name, address in placed.items():
        body += [
            f"    {name} 0x{address:08X} : SUBALIGN(1)",
            "    {",
            f'        "{path}"({name})',
            "    }",
        ]
    script = "SECTIONS\n{\n" + "\n".join(body) + "\n" + DISCARD + "}\n"
    script_path = elf.with_suffix(".ld")
    script_path.write_text(script, encoding="utf-8")
    subprocess.run(
        [
            LD,
            "-EL",
            "-nostdlib",
            "-G8",
            "--no-check-sections",
            *ld_args,
            "-T",
            str(script_path),
            "-o",
            str(elf),
            str(obj),
        ],
        check=True,
    )


def section_bytes(elf: Path, name: str, tmp: Path) -> bytes:
    out = tmp / "section.bin"
    out.unlink(missing_ok=True)
    if name not in sections(elf):
        return b""
    subprocess.run(
        [OBJCOPY, "-j", name, "-O", "binary", str(elf), str(out)], check=True
    )
    return out.read_bytes() if out.is_file() else b""


def differences(expected: bytes, got: bytes, limit: int = 20) -> list[str]:
    lines: list[str] = []
    if len(expected) != len(got):
        lines.append(f"  size 0x{len(got):X} != original 0x{len(expected):X}")
    for i, (a, b) in enumerate(zip(expected, got), start=1):
        if a != b:
            lines.append(f"{i:6d} {a:3d} {b:3d}")
            if len(lines) >= limit:
                break
    return lines


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument(
        "unit", help="the unit's path under src/ without its suffix (game/pad)"
    )
    ap.add_argument("object", type=Path)
    ap.add_argument("--original-exe", type=Path, required=True)
    ap.add_argument("--original-elf", type=Path, required=True)
    ap.add_argument("--unit-labels", type=Path)
    args = ap.parse_args()

    original = nm_defined(args.original_elf)
    functions = unit_functions(args.object)
    missing = [
        name
        for name in functions
        if original.get(name, (0, 0, ""))[2] not in ("T", "t")
    ]
    if missing:
        raise RuntimeError(f"not functions of the original ELF: {', '.join(missing)}")
    # The .text may start before its first function (a version record), have no
    # function (game/zero_block) or be empty (LIBSPU S_M).
    text_address = next(
        (
            address - sym.value
            for sym in symbols(args.object)
            if sym.section == ".text"
            and (address := symbol_address(sym.name, original)) is not None
        ),
        0,
    )
    placed = place_sections(
        args.object, unit_labels(args.unit_labels, args.unit), original
    )

    with open(args.original_exe, "rb") as f:
        f.seek(0x18)
        load_address = struct.unpack("<I", f.read(4))[0]
        f.seek(0)
        rom = f.read()

    def rom_bytes(address: int, size: int) -> bytes:
        start = 0x800 + address - load_address
        return rom[start : start + size]

    with tempfile.TemporaryDirectory(prefix="wild9-unit-") as tmp_name:
        tmp = Path(tmp_name)
        elf = tmp / "unit.elf"
        link(
            args.object,
            text_address,
            placed,
            original,
            original["_gp"][0],
            elf,
        )
        linked = nm_defined(elf)
        text = section_bytes(elf, ".text", tmp)
        data = {
            name: section_bytes(elf, name, tmp)
            for name, section in sections(args.object).items()
            if name in placed and section.kind == "PROGBITS"
        }

    report: list[str] = []
    # Every symbol the original knows at its original address.
    misplaced = [
        f"  {sym.name}: 0x{linked[sym.name][0]:08X}, original 0x{original[sym.name][0]:08X}"
        for sym in symbols(args.object)
        if sym.name in original
        and sym.name in linked
        and sym.name not in COMPILER_LABELS
        and linked[sym.name][0] != original[sym.name][0]
    ]
    if misplaced:
        report += ["Symbols not at their original address:", *misplaced]

    end = max(
        (original[name][0] + original[name][1] for name in functions),
        default=text_address,
    )
    # A Sony object's .text is padded to 16 bytes, and the ROM keeps that.
    span = end - text_address
    if len(text) < span or text != rom_bytes(text_address, len(text)):
        if len(text) != span:
            report.append(
                f".text: size 0x{len(text):X}, the functions span 0x{span:X} in the ROM"
            )
        for name in functions:
            address, size, _ = original[name]
            start = linked[name][0] - text_address
            expected = rom_bytes(address, size)
            got = text[start : start + linked[name][1]]
            if got == expected:
                report.append(f"{name}: MATCH")
            else:
                report += [f"{name}: MISMATCH", *differences(expected, got)]
        if not any(line.endswith(": MISMATCH") for line in report):
            report += [
                "First differences (.text, outside the functions):",
                *differences(rom_bytes(text_address, len(text)), text),
            ]

    for name, contents in data.items():
        expected = rom_bytes(placed[name], len(contents))
        if contents != expected:
            report += [
                f"First differences ({name} at 0x{placed[name]:08X}):",
                *differences(expected, contents),
            ]

    if report:
        print(f"{args.unit}: MISMATCH")
        print("\n".join(report))
        return 1
    print(
        f"{args.unit}: MATCH ({len(functions)} functions, 0x{len(text):X} bytes of .text, "
        f"{len(placed)} data sections)"
    )
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (RuntimeError, subprocess.CalledProcessError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        raise SystemExit(1)
