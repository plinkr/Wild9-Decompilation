#!/usr/bin/env python3
"""Shift test of the relinked image, without an emulator.

Links the relink objects twice: as `make relink` does, and with zero bytes
inserted before one function, entry point or data label (.rodata, .data or
.sdata), by its current name. Then checks, from the linked ELFs (`ld
--emit-relocs`):

1. every symbol at or after the insertion point moved by the padding, every
   symbol before it stayed;
2. every byte that no relocation covers is unchanged (moved with its
   address);
3. no word without a relocation still holds an address in the moved range:
   a data word, a `lui` of a `0x8001`..`0x8008` high half, a `j`/`jal`.
   Those are references the linker cannot move; they are listed;
4. every `%gp_rel` access still reaches its moved target from the new
   `_gp`, and the offsets stay in the 16 bit range;
5. the header's initial PC is the moved `entrypoint` and its .text size
   covers the image.

Exit status 1 when a check fails (make shift-test).
"""

from __future__ import annotations

import argparse
import re
import struct
import subprocess
import sys
from pathlib import Path

from layout import RODATA_START, data_labels

JTBL_RE = re.compile(r"jtbl_([0-9A-F]{8})")

NM = "mipsel-linux-gnu-nm"
READELF = "mipsel-linux-gnu-readelf"
OBJCOPY = "mipsel-linux-gnu-objcopy"
LD = "mipsel-linux-gnu-ld"

LOAD = 0x80010000
TOP = 0x80090000


def symbols(elf: Path, absolute: bool = False) -> dict[str, int]:
    out = subprocess.check_output([NM, str(elf)], text=True)
    result: dict[str, int] = {}
    for line in out.splitlines():
        fields = line.split()
        if (
            len(fields) == 3
            and (absolute or fields[1] not in "aA")
            and not fields[2].endswith(".NON_MATCHING")
        ):
            result[fields[2]] = int(fields[0], 16)
    return result


def gp_offset(img: bytes, address: int) -> int:
    word = struct.unpack_from("<I", img, address - LOAD + 0x800)[0]
    return ((word & 0xFFFF) ^ 0x8000) - 0x8000


def relocated(elf: Path) -> dict[int, str]:
    """Return address -> relocation type of every relocation kept in the ELF."""
    out = subprocess.check_output([READELF, "-Wr", str(elf)], text=True)
    sites: dict[int, str] = {}
    for line in out.splitlines():
        fields = line.split()
        if len(fields) >= 3 and fields[2].startswith("R_MIPS_"):
            try:
                sites[int(fields[0], 16)] = fields[2]
            except ValueError:
                continue
    return sites


def script_data_sources(script_args: list[str]) -> list[Path]:
    """Return the --data-src files of the gen_link_script.py arguments."""
    paths: list[Path] = []
    taking = False
    for arg in script_args:
        if arg.startswith("--"):
            taking = arg == "--data-src"
        elif taking:
            paths.append(Path(arg))
    return paths


def image(elf: Path, out: Path) -> bytes:
    subprocess.run([OBJCOPY, "-O", "binary", str(elf), str(out)], check=True)
    return out.read_bytes()


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--script-args", nargs=argparse.REMAINDER, required=True)
    ap.add_argument("--function", "--label", dest="function", required=True)
    ap.add_argument("--bytes", type=lambda v: int(v, 0), default=16)
    ap.add_argument("--build", type=Path, required=True)
    ap.add_argument("--base-elf", type=Path, required=True)
    args = ap.parse_args()

    args.build.mkdir(parents=True, exist_ok=True)
    ld_script = args.build / "shift.ld"
    elf = args.build / "shift.elf"
    subprocess.run(
        [
            sys.executable,
            str(Path(__file__).with_name("gen_link_script.py")),
            *args.script_args,
            "--pad-before",
            f"{args.function}={args.bytes}",
            "-o",
            str(ld_script),
        ],
        check=True,
    )
    subprocess.run(
        [
            LD,
            "-EL",
            "-nostdlib",
            "--no-check-sections",
            "--emit-relocs",
            "-T",
            str(ld_script),
            "-o",
            str(elf),
        ],
        check=True,
    )

    base_syms = symbols(args.base_elf)
    new_syms = symbols(elf)
    point = base_syms.get(args.function)
    if point is None and (m := JTBL_RE.fullmatch(args.function)):
        # A C function's jump table is a local label of its object; jump
        # tables keep the address in their name.
        point = int(m.group(1), 16)
    if point is None:
        # A label a unit replaces with an anonymous literal (unit_labels.txt).
        point = data_labels(script_data_sources(args.script_args)).get(args.function)
    if point is None:
        print(f"error: {args.function} is not a symbol of the image", file=sys.stderr)
        return 1
    delta = args.bytes

    def moved(address: int) -> int:
        return address + delta if point <= address < TOP else address

    wrong = [
        (name, address, new_syms.get(name))
        for name, address in base_syms.items()
        if name in new_syms and new_syms[name] != moved(address)
    ]

    base_img = image(args.base_elf, args.build / "base.bin")
    new_img = image(elf, args.build / "shift.bin")
    sites = relocated(elf)
    covered: set[int] = set()
    for address in sites:
        covered.update(range(address, address + 4))

    changed = 0
    for offset in range(0x800, len(base_img)):
        address = LOAD + offset - 0x800
        new_address = moved(address)
        if new_address in covered:
            continue
        new_offset = new_address - LOAD + 0x800
        if new_offset >= len(new_img) or new_img[new_offset] != base_img[offset]:
            changed += 1

    # Code ends where the data segment starts.
    text_end = moved(RODATA_START)
    stale: list[tuple[int, str, int]] = []
    for offset in range(0x800, len(new_img) - 3, 4):
        address = LOAD + offset - 0x800
        if address in sites:
            continue
        word = struct.unpack_from("<I", new_img, offset)[0]
        op = word >> 26
        if address >= text_end:
            if LOAD <= word < TOP and moved(point) <= word:
                stale.append((address, "word", word))
        elif op == 0x0F and 0x8001 <= (word & 0xFFFF) <= 0x8008:
            stale.append((address, "lui", word))
        elif op in (2, 3) and ((word & 0x3FFFFFF) << 2) | 0x80000000 >= moved(point):
            stale.append((address, "j/jal", word))

    # %gp_rel accesses: same target, moved, from the new _gp.
    base_gp = symbols(args.base_elf, absolute=True)["_gp"]
    new_gp = symbols(elf, absolute=True)["_gp"]
    base_sites = relocated(args.base_elf)
    gp_sites = [a for a, kind in base_sites.items() if kind == "R_MIPS_GPREL16"]
    gp_wrong: list[tuple[int, int, int]] = []
    offsets: list[int] = []
    for address in gp_sites:
        target = base_gp + gp_offset(base_img, address)
        offset = gp_offset(new_img, moved(address))
        offsets.append(offset)
        if new_gp + offset != moved(target):
            gp_wrong.append((address, moved(target), new_gp + offset))

    header_entry = struct.unpack_from("<I", new_img, 0x10)[0]
    entry = new_syms["entrypoint"]
    header_size = struct.unpack_from("<I", new_img, 0x1C)[0]
    image_size = (len(new_img) + 0x7FF & ~0x7FF) - 0x800

    print(f"Shift test: {delta} bytes before {args.function} (0x{point:08X})")
    print(f"  symbols checked: {len(base_syms)}, misplaced: {len(wrong)}")
    for name, old, new in wrong[:20]:
        print(f"    {name}: 0x{old:08X} -> 0x{new:08X}")
    print(f"  unrelocated bytes changed: {changed}")
    print(f"  unrelocated references into the moved range: {len(stale)}")
    for address, kind, word in stale[:40]:
        print(f"    0x{address:08X} {kind} 0x{word:08X}")
    print(
        f"  _gp 0x{base_gp:08X} -> 0x{new_gp:08X}; %gp_rel accesses: {len(gp_sites)}, "
        f"wrong: {len(gp_wrong)}, offsets {min(offsets, default=0):#x}..{max(offsets, default=0):#x}"
    )
    for address, expected, got in gp_wrong[:20]:
        print(f"    0x{address:08X}: 0x{got:08X}, expected 0x{expected:08X}")
    print(
        f"  header entry point 0x{header_entry:08X}, entrypoint 0x{entry:08X}"
        + ("" if header_entry == entry else " (WRONG)")
    )
    print(
        f"  header .text size 0x{header_size:X}, image 0x{image_size:X}"
        + ("" if header_size == image_size else " (WRONG)")
    )
    ok = (
        not wrong
        and not changed
        and not stale
        and not gp_wrong
        and header_entry == entry
        and header_size == image_size
    )
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
