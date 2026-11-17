"""Layout facts about the main executable shared by the build scripts.

Run as `layout.py toolchain FUNCTION` to print which toolchain builds a
function: `sdk` (GCC 2.7.2 and GNU as) or `game` (GCC 2.8.1 and maspsx).
"""

from __future__ import annotations

import sys

# First function of the Sony library: the libapi BIOS call stubs. Everything
# before it is game code (the FMV player at func_80056740..func_8005706C still
# calls game functions); everything from it on is PsyQ 4.2 library code
# (`scripts/psyq_map.py map` lists its objects).
SDK_START = 0x800571C4


def function_address(name: str) -> int:
    """Return the address of a `func_XXXXXXXX` symbol."""
    return int(name.removeprefix("func_"), 16)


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
