"""Layout facts about the main executable shared by the build scripts.

Run as `layout.py toolchain FUNCTION` to print which toolchain builds a
function: `sdk` (GCC cygnus-2.7.2 pre970318 and GNU as) or `game` (GCC 2.8.1
and maspsx).
"""

from __future__ import annotations

import re
import sys
from functools import cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SYMBOLS = ROOT / "symbols" / "slus_004.25.txt"

# First function of the Sony library: the libapi BIOS call stubs. Everything
# before it is game code (the FMV player at func_80056740..func_8005706C still
# calls game functions); everything from it on is PsyQ 4.2 library code
# (`scripts/psyq_map.py map` lists its objects).
SDK_START = 0x800571C4

# Labelled in the symbols file but not split into its own function yet, so it
# has no INCLUDE_ASM entry in src/main.c and no objdiff unit.
UNSPLIT_FUNCTIONS = frozenset({"entrypoint"})

UNNAMED_RE = re.compile(r"func_([0-9A-Fa-f]{8})")
SYMBOL_RE = re.compile(
    r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9A-Fa-f]+)\s*;.*\btype:func\b"
)


@cache
def named_functions() -> dict[str, int]:
    """Return the functions named in the splat symbols file."""
    names: dict[str, int] = {}
    for line in SYMBOLS.read_text(encoding="utf-8").splitlines():
        m = SYMBOL_RE.match(line)
        if m:
            names[m.group(1)] = int(m.group(2), 16)
    return names


def function_address(name: str) -> int:
    """Return the address of a split function, named or `func_XXXXXXXX`."""
    m = UNNAMED_RE.fullmatch(name)
    if m:
        return int(m.group(1), 16)
    try:
        return named_functions()[name]
    except KeyError:
        raise ValueError(
            f"{name} is neither func_XXXXXXXX nor a type:func symbol in {SYMBOLS}"
        ) from None


@cache
def function_name_regex() -> str:
    """Return a regex alternation matching any split function name."""
    names = sorted(named_functions(), key=len, reverse=True)
    return "|".join([r"func_[0-9A-Fa-f]{8}", *map(re.escape, names)])


def is_sdk_function(name: str) -> bool:
    return function_address(name) >= SDK_START


def main(argv: list[str]) -> int:
    if len(argv) != 3 or argv[1] != "toolchain":
        print(f"usage: {argv[0]} toolchain FUNCTION", file=sys.stderr)
        return 2
    print("sdk" if is_sdk_function(argv[2]) else "game")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
