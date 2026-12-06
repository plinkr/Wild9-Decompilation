#!/usr/bin/env python3
"""Link one function object at its original address and extract its .text.

Undefined symbols resolve to their addresses in the original ELF, so the
output can be compared byte for byte with the original function. A name the
ELF does not define is an error, even when it carries an address
(`g_ScriptPc` after the symbol was renamed): the relinked image would not
resolve it either. The second names of config/data_aliases.txt take the
address of the object they name. Only an object the function file defines
and splat did not label is placed by its name (scripts/layout.py).

The only data a function object may bring is the .rodata of its jump tables
(scripts/jump_tables.py): it is linked at the address of the function's
`jtbl_` labels, and written next to the output as `<name>.rodata.bin` with
its address in `<name>.rodata.txt`, for scripts/match_function.py to compare
with the ROM.

A data object the function file defines (the small tables its module owned,
which ASPSX reaches through $gp with an offset) comes in a section of its own
(scripts/data_symbols.py): it is linked at the address of its symbol, and the
bytes of initialized ones are listed in `<name>.data.txt` for
scripts/match_function.py. Any other data section is rejected.
"""

from __future__ import annotations

import re
import subprocess
import sys
import tempfile
from pathlib import Path

from data_symbols import split_section_symbol
from jump_tables import function_tables, table_extent
from layout import data_address, data_aliases

NM = "mipsel-linux-gnu-nm"
READELF = "mipsel-linux-gnu-readelf"
LD = "mipsel-linux-gnu-ld"
OBJCOPY = "mipsel-linux-gnu-objcopy"


def run(*args: str) -> str:
    return subprocess.check_output(
        args,
        text=True,
    )


def nm_defined(
    path: Path,
) -> dict[str, tuple[int, int, str]]:
    """Return the defined symbols of an ELF or object as name -> (address, size, type).

    A symbol without a size (the bss symbols the linker script assigns) has
    size 0.
    """
    result: dict[str, tuple[int, int, str]] = {}

    for line in run(
        NM,
        "-S",
        "-n",
        str(path),
    ).splitlines():
        fields = line.split()

        if len(fields) == 3:
            fields.insert(1, "0")

        if len(fields) != 4:
            continue

        value, size, sym_type, name = fields

        if sym_type in ("U", "u"):
            continue

        try:
            result[name] = (
                int(value, 16),
                int(size, 16),
                sym_type,
            )
        except ValueError:
            continue

    return result


def nm_undefined(path: Path) -> list[str]:
    names: list[str] = []

    for line in run(
        NM,
        "-u",
        str(path),
    ).splitlines():
        fields = line.split()

        if not fields:
            continue

        names.append(fields[-1])

    return names


def section_sizes(path: Path) -> dict[str, int]:
    """Return section name -> size from `readelf -WS`.

    The columns are `[Nr] Name Type Address Offset Size ...`.
    """
    result: dict[str, int] = {}

    for line in run(
        READELF,
        "-WS",
        str(path),
    ).splitlines():
        match = re.match(
            r"\s*\[\s*\d+\]\s+"
            r"(\S+)\s+"
            r"\S+\s+"
            r"[0-9A-Fa-f]+\s+"
            r"[0-9A-Fa-f]+\s+"
            r"([0-9A-Fa-f]+)",
            line,
        )

        if not match:
            continue

        result[match.group(1)] = int(
            match.group(2),
            16,
        )

    return result


def parse_gp(
    linker_script: Path,
    original_elf: Path,
) -> int:
    """Return the original $gp: `_gp` from the linker script, else from the ELF."""
    text = linker_script.read_text()

    patterns = (
        r"\b_gp\s*=\s*(0x[0-9A-Fa-f]+)\s*;",
        r"\b_gp\s*=\s*([0-9A-Fa-f]+)\s*;",
    )

    for pattern in patterns:
        match = re.search(
            pattern,
            text,
        )

        if match:
            return int(
                match.group(1),
                0,
            )

    symbols = nm_defined(original_elf)

    for name in (
        "_gp",
        "__gnu_local_gp",
    ):
        entry = symbols.get(name)

        if entry is not None:
            return entry[0]

    raise RuntimeError(
        f"Could not determine _gp from {linker_script} or {original_elf}"
    )


def resolve_symbol_address(
    symbol: str,
    original: dict[str, tuple[int, int, str]],
) -> int | None:
    """Return the address of a symbol in the original ELF, or None.

    An alias of config/data_aliases.txt takes the address of its object.
    """
    symbol = data_aliases().get(symbol, symbol)
    entry = original.get(symbol)

    if entry is not None:
        return entry[0]

    return None


def rodata_relocation_targets(path: Path) -> set[str]:
    """Return the symbols the .rodata relocations of an object refer to."""
    targets: set[str] = set()
    in_rodata = False

    for line in run(READELF, "-Wr", str(path)).splitlines():
        if line.startswith("Relocation section"):
            in_rodata = "'.rel.rodata'" in line or "'.rela.rodata'" in line
            continue

        fields = line.split()

        if in_rodata and len(fields) >= 5 and fields[2] == "R_MIPS_32":
            targets.add(fields[4])

    return targets


def jump_table_address(
    function: str,
    obj: Path,
    rodata_size: int,
    original: dict[str, tuple[int, int, str]],
) -> tuple[int, int]:
    """Return the ROM address and span of the function's jump tables, after
    checking that its .rodata holds nothing else: the size of its `jtbl_`
    run, every word relocated against its own .text."""
    tables = function_tables(function)

    if not tables:
        raise RuntimeError(
            f"{function}: function object contains .rodata=0x{rodata_size:X} "
            "but its assembly references no jump table"
        )

    sizes = {name: entry[1] for name, entry in original.items()}

    try:
        address, size = table_extent(tables, sizes)
    except ValueError as exc:
        raise RuntimeError(f"{function}: {exc}") from exc

    # The label can span zero padding after the table: the alignment of the
    # next table (8 bytes, func_8003045C) or the end of a Sony object's
    # .rodata (16 bytes, prnt). scripts/match_function.py checks it is zero.
    if not 0 <= size - rodata_size < 16:
        raise RuntimeError(
            f"{function}: .rodata=0x{rodata_size:X} but its jump tables "
            f"({', '.join(name for name, _ in tables)}) take 0x{size:X}"
        )

    targets = rodata_relocation_targets(obj)

    if targets != {".text"} or rodata_size % 4:
        raise RuntimeError(
            f"{function}: .rodata is not only jump tables into its own .text "
            f"(relocations against {', '.join(sorted(targets)) or 'nothing'})"
        )

    return address, size


def discard_script() -> str:
    return """    /DISCARD/ :
    {
        *(.reginfo)
        *(.MIPS.abiflags)
        *(.pdr)
        *(.gnu.attributes)
        *(.comment)
        *(.note*)
    }
"""


def main() -> int:
    if len(sys.argv) != 6:
        print(
            f"usage: {sys.argv[0]} "
            f"<function> <object> <original-elf> "
            f"<project-ld> <output>",
            file=sys.stderr,
        )
        return 2

    function = sys.argv[1]
    obj = Path(sys.argv[2]).resolve()
    original_elf = Path(sys.argv[3]).resolve()
    project_ld = Path(sys.argv[4]).resolve()
    output = Path(sys.argv[5]).resolve()

    original = nm_defined(original_elf)

    function_entry = original.get(function)

    if function_entry is None:
        raise RuntimeError(f"Function not found in original ELF: {function}")

    function_address, function_size, function_type = function_entry

    if function_type not in ("T", "t"):
        raise RuntimeError(f"Original symbol is not text: {function}")

    # Only .text, jump tables and the objects the file defines are linked; the
    # globals a function uses are extern and resolved to their original
    # addresses below.
    sections = section_sizes(obj)

    forbidden_sections = {
        ".sdata",
        ".sbss",
        ".data",
        ".bss",
        ".rodata",
        ".lit4",
        ".lit8",
    }

    forbidden = {
        name: size
        for name, size in sections.items()
        if name in forbidden_sections and size != 0
    }

    rodata_address: int | None = None
    rodata_span = 0
    rodata_bin = output.with_name(output.stem + ".rodata.bin")
    rodata_txt = output.with_name(output.stem + ".rodata.txt")
    rodata_bin.unlink(missing_ok=True)
    rodata_txt.unlink(missing_ok=True)

    if ".rodata" in forbidden:
        rodata_address, rodata_span = jump_table_address(
            function,
            obj,
            forbidden[".rodata"],
            original,
        )
        del forbidden[".rodata"]

    if forbidden:
        detail = ", ".join(
            f"{name}=0x{size:X}" for name, size in sorted(forbidden.items())
        )

        raise RuntimeError(
            f"{function}: function object contains data sections "
            f"({detail}). "
            "Game globals must be declared extern in globals.h; "
            "do not define storage in the function file."
        )

    # The objects the file defines, one section each (data_symbols.py), go to
    # the address of their symbol.
    data_placements: list[tuple[str, str, str, int]] = []
    data_txt = output.with_name(output.stem + ".data.txt")
    data_txt.unlink(missing_ok=True)

    for name, size in sorted(sections.items()):
        split = split_section_symbol(name)

        if split is None or size == 0:
            continue

        base, symbol = split
        address = resolve_symbol_address(symbol, original)

        if address is None:
            # An object no code reaches at its start has no splat label
            # (D_800775A0, inside D_8007759C): its name gives its address.
            try:
                address = data_address(symbol)
            except ValueError as exc:
                raise RuntimeError(f"{function}: defines '{symbol}': {exc}") from None

        if function_address <= address < function_address + function_size:
            raise RuntimeError(f"{function}: '{symbol}' would overlap its .text")

        data_placements.append((name, base, symbol, address))

    gp = parse_gp(
        project_ld,
        original_elf,
    )

    undefined = sorted(set(nm_undefined(obj)))

    ld_args: list[str] = [
        f"--defsym=_gp=0x{gp:08X}",
    ]

    for symbol in undefined:
        address = resolve_symbol_address(
            symbol,
            original,
        )

        if address is None:
            raise RuntimeError(
                f"{function}: undefined symbol '{symbol}' is not in the "
                "original ELF (a stale name? see symbols/slus_004.25.txt)"
            )

        ld_args.append(f"--defsym={symbol}=0x{address:08X}")

    # GCC aligns a jump table to 8 (`.align 3`); the game's tables sit at
    # 4 byte boundaries in the ROM (jtbl_80068944), so the table is placed
    # where the ROM has it.
    rodata_script = ""
    if rodata_address is not None:
        rodata_script = f"""    .rodata 0x{rodata_address:08X} : SUBALIGN(4)
    {{
        "{obj.as_posix()}"(.rodata)
    }}
"""

    data_script = "".join(
        f"""    {name} 0x{address:08X} :
    {{
        "{obj.as_posix()}"({name})
    }}
"""
        for name, _, _, address in data_placements
    )

    script = f"""SECTIONS
{{
    .text 0x{function_address:08X} : SUBALIGN(1)
    {{
        "{obj.as_posix()}"(.text)
    }}
{rodata_script}{data_script}{discard_script()}}}
"""

    output.parent.mkdir(
        parents=True,
        exist_ok=True,
    )

    with tempfile.TemporaryDirectory(prefix="wild9-link-") as tempdir:
        tempdir_path = Path(tempdir)

        script_path = tempdir_path / "function.ld"

        elf_path = tempdir_path / "function.elf"

        script_path.write_text(script)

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
                str(elf_path),
                str(obj),
            ],
            check=True,
        )

        subprocess.run(
            [
                OBJCOPY,
                "-j",
                ".text",
                "-O",
                "binary",
                str(elf_path),
                str(output),
            ],
            check=True,
        )

        if rodata_address is not None:
            subprocess.run(
                [
                    OBJCOPY,
                    "-j",
                    ".rodata",
                    "-O",
                    "binary",
                    str(elf_path),
                    str(rodata_bin),
                ],
                check=True,
            )
            rodata_txt.write_text(f"0x{rodata_address:08X} 0x{rodata_span:X}\n")

        # One line per placed object: symbol, address, section and, for
        # initialized data, its bytes for scripts/match_function.py.
        manifest: list[str] = []

        for name, base, symbol, address in data_placements:
            contents = "-"

            if base in (".sdata", ".data"):
                data_bin = tempdir_path / "data.bin"
                subprocess.run(
                    [
                        OBJCOPY,
                        "-j",
                        name,
                        "-O",
                        "binary",
                        str(elf_path),
                        str(data_bin),
                    ],
                    check=True,
                )
                contents = data_bin.read_bytes().hex() or "-"

            manifest.append(f"{symbol} 0x{address:08X} {base} {contents}\n")

        if manifest:
            data_txt.write_text("".join(manifest))

    actual_size = output.stat().st_size

    if actual_size != function_size:
        raise RuntimeError(
            f"{function}: linked text size "
            f"0x{actual_size:X} != original symbol size "
            f"0x{function_size:X}"
        )

    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())

    except (
        RuntimeError,
        subprocess.CalledProcessError,
    ) as exc:
        print(
            f"error: {exc}",
            file=sys.stderr,
        )
        raise SystemExit(1)
