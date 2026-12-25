#!/usr/bin/env python3
"""Identify PsyQ library objects in the executable from their signatures.

`versions` scores every PsyQ release in tools/psx_psyq_signatures against the
image. `map` assigns each split function to a LIB/OBJ and, when the object
exports it, to its library name. `map --objects` prints only the objects in
link order: the content of config/sdk_objects.txt, which `scripts/layout.py`
reads.

Run by hand. Reads iso/us/SLUS_004.25 and, for `map`, asm/nonmatchings/main/.
"""

from __future__ import annotations

import argparse
import json
import re
import struct
from pathlib import Path
from typing import NamedTuple

from layout import SDK_START, function_address

ROOT = Path(__file__).resolve().parent.parent
SIGNATURES = ROOT / "tools/psx_psyq_signatures"
EXE = ROOT / "iso/us/SLUS_004.25"
ASM_DIR = ROOT / "asm/nonmatchings/main"

# Version search order per library. LIBPAD is newer than the rest of the SDK.
DEFAULT_ORDER = ["420", "410", "430", "440", "450", "460", "470", "400", "370"]
LIBRARY_ORDER = {"LIBPAD.LIB": ["440", "450", "430", "460", "470", "420"]}

# Accept a signature with up to this fraction of known bytes differing.
NEAR_MATCH = 0.01
# Report a partial object when this many leading bytes match exactly.
PARTIAL_HEAD = 0x100
# Length of the fully known run used to locate candidates for a near match.
ANCHOR_SIZE = 32
# Shorter signatures (BIOS stubs) are identical in every release.
MIN_SCORED_SIZE = 32
# Objects the image does not have, whose signature is the same as a linked
# one's (relocated words are wildcards). LIBSPU's S_R.OBJ differs from S_W.OBJ
# only in its callee, and the image's calls _spu_Fw, which writes.
NOT_LINKED = {("LIBSPU.LIB", "S_R.OBJ")}
LOCAL_LABEL = re.compile(r"^(loc|text|data|bss)_[0-9A-F]+$")


def load_image() -> tuple[bytes, int]:
    data = EXE.read_bytes()
    text_addr = struct.unpack_from("<I", data, 0x18)[0]
    return data[0x800:], text_addr


def parse_sig(sig: str) -> list[int | None]:
    return [None if t == "??" else int(t, 16) for t in sig.split()]


def sig_regex(pattern: list[int | None]) -> re.Pattern[bytes]:
    return re.compile(
        b"".join(b"." if b is None else re.escape(bytes([b])) for b in pattern),
        re.DOTALL,
    )


def versions() -> list[str]:
    return sorted(
        p.name for p in SIGNATURES.iterdir() if p.is_dir() and p.name.isdigit()
    )


def objects(version: str):
    for lib in sorted((SIGNATURES / version).glob("*.json")):
        for obj in json.loads(lib.read_text()):
            if "sig" in obj:
                yield lib.name.removesuffix(".json"), obj


def compare(
    image: bytes, offset: int, pattern: list[int | None]
) -> tuple[int, int, int]:
    """Return (differing known bytes, known bytes, exact leading bytes)."""
    window = image[offset : offset + len(pattern)]
    if len(window) < len(pattern):
        return len(pattern), len(pattern), 0
    diffs = known = 0
    head = None
    for i, (p, b) in enumerate(zip(pattern, window)):
        if p is None:
            continue
        known += 1
        if p != b:
            diffs += 1
            if head is None:
                head = i & ~3
    return diffs, known, len(pattern) if head is None else head


def find(image: bytes, pattern: list[int | None]):
    """Yield (offset, diffs, known, head) for aligned exact or anchored hits."""
    anchor = next(
        (
            i
            for i in range(0, len(pattern) - ANCHOR_SIZE + 1, 4)
            if all(b is not None for b in pattern[i : i + ANCHOR_SIZE])
        ),
        None,
    )
    if anchor is None:
        for m in sig_regex(pattern).finditer(image):
            if m.start() % 4 == 0:
                yield m.start(), 0, sum(p is not None for p in pattern), len(pattern)
        return
    rx = sig_regex(pattern[anchor : anchor + ANCHOR_SIZE])
    for m in rx.finditer(image):
        start = m.start() - anchor
        if start % 4 == 0 and start >= 0:
            yield (start, *compare(image, start, pattern))


def cmd_versions(image: bytes, text_addr: int) -> None:
    print("version objects bytes")
    for v in versions():
        count = size = 0
        for _, obj in objects(v):
            pattern = parse_sig(obj["sig"])
            if len(pattern) < MIN_SCORED_SIZE:
                continue
            if any(sig_regex(pattern).finditer(image)):
                count += 1
                size += len(pattern)
        print(f"{v:>7} {count:7} {size:6}")


class Hit(NamedTuple):
    partial: bool
    diffs: int
    rank: int
    offset: int
    size: int
    lib: str
    obj: str
    version: str
    status: str
    labels: list


def object_hits(image: bytes, text_addr: int) -> list[Hit]:
    """Return every SDK hit of each object, from its preferred version only."""
    by_version = {v: list(objects(v)) for v in versions()}
    libs = sorted({lib for objs in by_version.values() for lib, _ in objs})
    hits = []
    for lib in libs:
        order = LIBRARY_ORDER.get(lib, DEFAULT_ORDER)
        names = {
            o["name"] for v in order for lb, o in by_version.get(v, []) if lb == lib
        }
        for name in sorted(names):
            if (lib, name) in NOT_LINKED:
                continue
            for rank, v in enumerate(order):
                obj = next(
                    (
                        o
                        for lb, o in by_version.get(v, [])
                        if lb == lib and o["name"] == name
                    ),
                    None,
                )
                if obj is None:
                    continue
                pattern = parse_sig(obj["sig"])
                found = []
                for off, diffs, known, head in find(image, pattern):
                    if text_addr + off < SDK_START:
                        continue
                    if diffs <= known * NEAR_MATCH:
                        status = f"diff={diffs}" if diffs else "exact"
                        found.append(
                            Hit(
                                False,
                                diffs,
                                rank,
                                off,
                                len(pattern),
                                lib,
                                name,
                                v,
                                status,
                                obj["labels"],
                            )
                        )
                    elif head >= PARTIAL_HEAD:
                        status = f"partial head=0x{head:X}/0x{len(pattern):X}"
                        found.append(
                            Hit(
                                True,
                                diffs,
                                rank,
                                off,
                                head,
                                lib,
                                name,
                                v,
                                status,
                                obj["labels"],
                            )
                        )
                if found:
                    hits.extend(found)
                    break
    return hits


def cmd_map(image: bytes, text_addr: int, objects_only: bool = False) -> None:
    hits = object_hits(image, text_addr)

    # Identical signatures in two libraries: prefer the library with more code.
    weight: dict[str, int] = {}
    for h in hits:
        weight[h.lib] = weight.get(h.lib, 0) + h.size
    hits.sort(
        key=lambda h: (h.partial, -h.size, h.diffs, -weight[h.lib], h.rank, h.offset)
    )
    chosen: list[Hit] = []
    for h in hits:
        # The linker takes a library member once; this tells apart members
        # with identical signatures (LIBSN READ.OBJ and WRITE.OBJ).
        if any((h.lib, h.obj) == (c.lib, c.obj) for c in chosen):
            continue
        if any(
            h.offset < c.offset + c.size and c.offset < h.offset + h.size
            for c in chosen
        ):
            continue
        chosen.append(h)
    chosen.sort(key=lambda h: h.offset)

    if objects_only:
        print("# Generated by `scripts/psyq_map.py map --objects`; do not edit.")
        print("# The PsyQ objects in link order: start end lib/obj version status.")
        print("# A function no object covers belongs to the object before it")
        print("# (PadStepData, the last function of LIBPAD PADIF.OBJ).")
        for h in chosen:
            start = text_addr + h.offset
            print(
                f"{start:08X} {start + h.size:08X} {h.lib}/{h.obj} {h.version} {h.status}"
            )
        return
    print("# objects: start end lib/obj version status")
    funcs = sorted(function_address(p.stem) for p in ASM_DIR.glob("*.s"))
    funcs = [a for a in funcs if a >= SDK_START]
    labels: dict[int, str] = {}
    for h in chosen:
        start = text_addr + h.offset
        print(
            f"{start:08X} {start + h.size:08X} {h.lib}/{h.obj} {h.version} {h.status}"
        )
        for label in h.labels:
            if not LOCAL_LABEL.match(label["name"]) and label["offset"] < h.size:
                labels.setdefault(start + label["offset"], label["name"])
    print("# functions: function lib/obj name")
    for a in funcs:
        owner = next(
            (
                h
                for h in chosen
                if text_addr + h.offset <= a < text_addr + h.offset + h.size
            ),
            None,
        )
        where = f"{owner.lib}/{owner.obj}" if owner else "-"
        print(f"func_{a:08X} {where} {labels.get(a, '-')}")
    print("# labels not at a split function")
    for a in sorted(set(labels) - set(funcs)):
        print(f"{a:08X} {labels[a]}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("command", choices=["versions", "map"])
    parser.add_argument(
        "--objects",
        action="store_true",
        help="map: only the objects (config/sdk_objects.txt)",
    )
    args = parser.parse_args()
    image, text_addr = load_image()
    if args.command == "map":
        cmd_map(image, text_addr, args.objects)
    else:
        cmd_versions(image, text_addr)


if __name__ == "__main__":
    main()
