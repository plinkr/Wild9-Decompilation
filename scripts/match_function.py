#!/usr/bin/env python3
"""Compare one linked function with the original executable (make match).

Compares the .text scripts/link_function.py extracted and, when it wrote them
next to it, the function's jump tables (`<name>.rodata.bin`) and the
initialized data objects its file defines (`<name>.data.txt`) with the same
addresses of the original. Prints `<function>: MATCH` and exits 0, or
`MISMATCH` with the first differing bytes and exits 1.
"""

from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

NM = "mipsel-linux-gnu-nm"


def run(*args: str) -> str:
    return subprocess.check_output(args, text=True)


def symbol(path: Path, name: str) -> tuple[int, int]:
    for line in run(NM, "-S", "-n", str(path)).splitlines():
        fields = line.split(None, 3)
        if len(fields) != 4 or fields[3] != name:
            continue
        return int(fields[0], 16), int(fields[1], 16)
    raise RuntimeError(f"symbol not found: {name}")


def psx_load_address(exe: Path) -> int:
    with exe.open("rb") as f:
        f.seek(0x18)
        return struct.unpack("<I", f.read(4))[0]


def main() -> int:
    if len(sys.argv) != 5:
        print(
            f"usage: {sys.argv[0]} <function> <original-exe> <original-elf> <function-bin>",
            file=sys.stderr,
        )
        return 2

    function = sys.argv[1]
    original_exe = Path(sys.argv[2])
    original_elf = Path(sys.argv[3])
    function_bin = Path(sys.argv[4])

    address, expected_size = symbol(original_elf, function)
    actual = function_bin.read_bytes()
    if len(actual) != expected_size:
        raise RuntimeError(
            f"{function}: generated size 0x{len(actual):X} != original size 0x{expected_size:X}"
        )

    load_address = psx_load_address(original_exe)

    def rom_bytes(start: int, size: int) -> bytes:
        with original_exe.open("rb") as f:
            f.seek(0x800 + (start - load_address))
            return f.read(size)

    parts = [("", rom_bytes(address, len(actual)), actual)]
    # The jump tables scripts/link_function.py linked next to the function.
    rodata_bin = function_bin.with_name(function_bin.stem + ".rodata.bin")
    rodata_txt = function_bin.with_name(function_bin.stem + ".rodata.txt")
    if rodata_bin.is_file() and rodata_txt.is_file():
        rodata = rodata_bin.read_bytes()
        fields = rodata_txt.read_text().split()
        rodata_address = int(fields[0], 16)
        span = int(fields[1], 16) if len(fields) > 1 else len(rodata)
        # The ROM label may span padding after the table; it must be zero.
        rodata += bytes(max(span - len(rodata), 0))
        parts.append((" (.rodata)", rom_bytes(rodata_address, len(rodata)), rodata))

    # The initialized objects the function file defines (link_function.py).
    data_txt = function_bin.with_name(function_bin.stem + ".data.txt")
    if data_txt.is_file():
        for line in data_txt.read_text().splitlines():
            name, address, section, contents = line.split()
            if contents == "-":
                continue
            data = bytes.fromhex(contents)
            parts.append(
                (f" ({section} {name})", rom_bytes(int(address, 16), len(data)), data)
            )

    if all(expected == got for _, expected, got in parts):
        print(f"{function}: MATCH")
        return 0

    print(f"{function}: MISMATCH")
    for label, expected, got in parts:
        if expected == got:
            continue
        print(f"First differences{label}:")
        if len(expected) != len(got):
            print(f"  size 0x{len(got):X} != original 0x{len(expected):X}")
        count = 0
        for i, (a, b) in enumerate(zip(expected, got), start=1):
            if a != b:
                print(f"{i:6d} {a:3d} {b:3d}")
                count += 1
                if count >= 40:
                    break
    return 1


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (RuntimeError, subprocess.CalledProcessError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        raise SystemExit(1)
