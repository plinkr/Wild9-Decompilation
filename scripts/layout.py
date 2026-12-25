"""Layout facts about the main executable shared by the build scripts.

Run as `layout.py toolchain FUNCTION` to print which toolchain builds a
function: `game` (GCC 2.8.1 and maspsx), `sdk` (GCC cygnus-2.7.2 pre970318 and
GNU as) or `libsn` (GCC 2.7.2 and maspsx).

Names: a symbol keeps its address in its name (`func_XXXXXXXX`,
`D_XXXXXXXX`, `jtbl_XXXXXXXX`, `DAT_XXXXXXXX`) until symbols/slus_004.25.txt
names it. That file has three kinds of entry, which splat writes into the
assembly:

- `Name = 0x...; // type:func`: a function;
- `Name = 0x...; // type:label`: an entry point inside a function (a C
  function takes its address), which scripts/split_800_functions.py makes a
  global `alabel`;
- `Name = 0x...;` with no type: a data object or a bss symbol (splat has no
  data type for symbol files).

A second name of a data object (config/data_aliases.txt) has the address of
the object it names.
"""

from __future__ import annotations

import re
import sys
from functools import cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SYMBOLS = ROOT / "symbols" / "slus_004.25.txt"
DATA_ALIASES = ROOT / "config" / "data_aliases.txt"

# First data object: the code ends here and .rodata starts.
RODATA_START = 0x80068378

# The segment symbols scripts/link_units.py defines, at their original values.
SEGMENT_SYMBOLS = {
    "__text_start": 0x80010000,
    "__text_length": 0x58378,
    "__data_start": 0x80069D88,
    "__data_length": 0xD6DC,
    "__sbss_start": 0x800776D0,
    "__bss_start": 0x80077C10,
    "__bss_length": 0x96A8,
    "__bss_end": 0x800812B8,
}

# First function of the Sony library: the libapi BIOS call stubs. Everything
# before it is game code (the FMV player at MovieSliceCallback..MoviePlay still
# calls game functions); everything from it on is PsyQ 4.2 library code
# (`scripts/psyq_map.py map` lists its objects).
SDK_START = 0x800571C4

# The PsyQ objects in link order (`scripts/psyq_map.py map --objects`).
SDK_OBJECTS = ROOT / "config" / "sdk_objects.txt"

# LIBSN.LIB, SN Systems' own library inside the Sony code (OPEN.OBJ to
# SNMAIN.OBJ and READ.OBJ to SNWRITE.OBJ; LIBAPI C57.OBJ sits between them),
# was built like a game, with the stock GCC 2.7.2 cc1 and ASPSX: PCread and
# PCwrite keep a branch delay slot empty that the Cygnus snapshots fill, and
# ASPSX never fills the slot of `jr $ra`.
LIBSN_LIBRARY = "LIBSN.LIB"

UNNAMED_FUNCTION_RE = re.compile(r"func_([0-9A-Fa-f]{8})")
UNNAMED_DATA_RE = re.compile(r"(?:D|DAT|jtbl)_([0-9A-Fa-f]{8})")
SYMBOL_RE = re.compile(
    r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9A-Fa-f]+)\s*;\s*(?://(.*))?$"
)
TYPE_RE = re.compile(r"\btype:(\S+)")
ASSIGN_RE = re.compile(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
DLABEL_RE = re.compile(r"^dlabel ([A-Za-z_][A-Za-z0-9_]*)\s*$")
DATA_ADDR_RE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ")


@cache
def named_symbols() -> dict[str, tuple[int, str]]:
    """Return name -> (address, kind) of the symbols file; kind is `func`,
    `label` or `data`."""
    names: dict[str, tuple[int, str]] = {}
    for number, line in enumerate(SYMBOLS.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.lstrip().startswith("//"):
            continue
        m = SYMBOL_RE.match(line)
        if m is None:
            raise ValueError(f"{SYMBOLS}:{number}: not `Name = 0x...; // ...`")
        kind = "data"
        if m.group(3) and (t := TYPE_RE.search(m.group(3))):
            kind = t.group(1)
        if kind not in ("func", "label", "data"):
            raise ValueError(f"{SYMBOLS}:{number}: unknown type:{kind}")
        if m.group(1) in names:
            raise ValueError(f"{SYMBOLS}:{number}: {m.group(1)} named twice")
        names[m.group(1)] = (int(m.group(2), 16), kind)
    return names


@cache
def data_aliases() -> dict[str, str]:
    """Return alias -> data object of config/data_aliases.txt."""
    aliases: dict[str, str] = {}
    for line in DATA_ALIASES.read_text(encoding="utf-8").splitlines():
        fields = line.split("#", 1)[0].split()
        if fields:
            alias, target = fields
            aliases[alias] = target
    return aliases


@cache
def named_functions() -> dict[str, int]:
    """Return the functions and inner entry points named in the symbols file."""
    return {
        name: address
        for name, (address, kind) in named_symbols().items()
        if kind in ("func", "label")
    }


@cache
def named_data() -> dict[str, int]:
    """Return the data symbols named in the symbols file."""
    return {
        name: address
        for name, (address, kind) in named_symbols().items()
        if kind == "data"
    }


def function_address(name: str) -> int:
    """Return the address of a split function, named or `func_XXXXXXXX`."""
    m = UNNAMED_FUNCTION_RE.fullmatch(name)
    if m:
        return int(m.group(1), 16)
    try:
        return named_functions()[name]
    except KeyError:
        raise ValueError(
            f"{name} is neither func_XXXXXXXX nor a type:func or type:label "
            f"symbol in {SYMBOLS}"
        ) from None


def data_address(name: str) -> int:
    """Return the address of a data symbol: `D_XXXXXXXX`, named, or an alias."""
    m = UNNAMED_DATA_RE.fullmatch(name)
    if m:
        return int(m.group(1), 16)
    if name in named_data():
        return named_data()[name]
    if name in data_aliases():
        return data_address(data_aliases()[name])
    raise ValueError(
        f"{name} is neither D_XXXXXXXX nor a data symbol of {SYMBOLS} or {DATA_ALIASES}"
    )


@cache
def function_name_regex() -> str:
    """Return a regex alternation matching any split function name."""
    names = sorted(named_functions(), key=len, reverse=True)
    return "|".join([r"func_[0-9A-Fa-f]{8}", *map(re.escape, names)])


@cache
def data_name_regex() -> str:
    """Return a regex alternation matching `D_XXXXXXXX` and the named data
    symbols (not the aliases, which globals.h declares apart)."""
    names = sorted(named_data(), key=len, reverse=True)
    return "|".join([r"D_[0-9A-Fa-f]{8}", *map(re.escape, names)])


def data_labels(paths: list[Path]) -> dict[str, int]:
    """Return name -> address of the `dlabel`s of splat's data files."""
    labels: dict[str, int] = {}
    for path in paths:
        label: str | None = None
        for line in path.read_text(encoding="utf-8").splitlines():
            if m := DLABEL_RE.match(line):
                label = m.group(1)
            elif label is not None and (m := DATA_ADDR_RE.match(line)):
                labels.setdefault(label, int(m.group(1), 16))
                label = None
    return labels


def assignments(paths: list[Path]) -> dict[str, int]:
    """Return the `name = 0x...;` lines of linker symbol files
    (undefined_syms_auto.txt)."""
    symbols: dict[str, int] = {}
    for path in paths:
        for line in path.read_text(encoding="utf-8").splitlines():
            if m := ASSIGN_RE.match(line):
                symbols[m.group(1)] = int(m.group(2), 16)
    return symbols


@cache
def sdk_objects() -> list[tuple[int, int, str]]:
    """Return (start, end, `LIB/OBJ`) of config/sdk_objects.txt."""
    objects = []
    for line in SDK_OBJECTS.read_text(encoding="utf-8").splitlines():
        fields = line.split("#", 1)[0].split()
        if fields:
            objects.append((int(fields[0], 16), int(fields[1], 16), fields[2]))
    return objects


def is_sdk_function(name: str) -> bool:
    return function_address(name) >= SDK_START


def function_toolchain(name: str) -> str:
    """Return the toolchain class that builds a function."""
    address = function_address(name)
    for start, end, obj in sdk_objects():
        if start <= address < end and obj.split("/", 1)[0] == LIBSN_LIBRARY:
            return "libsn"
    return "sdk" if address >= SDK_START else "game"


def main(argv: list[str]) -> int:
    if len(argv) != 3 or argv[1] != "toolchain":
        print(f"usage: {argv[0]} toolchain FUNCTION", file=sys.stderr)
        return 2
    print(function_toolchain(argv[2]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
