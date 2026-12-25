#!/usr/bin/env python3
"""Report how much of the game is named: functions, globals, types, members.

A symbol is unnamed while it keeps its placeholder (docs/STYLE.md, "Naming"):
`func_XXXXXXXX`, `D_XXXXXXXX` or `DAT_XXXXXXXX`, a type named after an address
(`func_XXXXXXXX_Out`), a member `unkXX`. Padding (`padXX`) is not counted.
Types and members come from decomp.h and the game unit headers.

`--json` prints the figures as JSON.
"""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

from layout import ROOT, SDK_START, function_address

MAIN_ASM = ROOT / "asm" / "800.s"
GLOBALS_H = ROOT / "include" / "globals.h"
DECOMP_H = ROOT / "include" / "decomp.h"
UNIT_DIRS = (ROOT / "src" / "game", ROOT / "src" / "sdk")

GLABEL_RE = re.compile(r"^glabel ([A-Za-z_][A-Za-z0-9_]*)\s*$", re.MULTILINE)
# A file scope definition: no parenthesis before its name and its `=` or `;`.
UNIT_DATA_RE = re.compile(
    r"^(?:static\s+)?[A-Za-z_][^(;={}\n]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*[=;]",
    re.MULTILINE,
)
UNNAMED_FUNCTION_RE = re.compile(r"func_[0-9A-Fa-f]{8}")
UNNAMED_DATA_RE = re.compile(r"(?:D|DAT)_[0-9A-Fa-f]{8}")
ADDRESS_TYPE_RE = re.compile(r"(?:^|_)[0-9A-Fa-f]{8}(?:_|$)")
UNKNOWN_MEMBER_RE = re.compile(r"unk[0-9A-Fa-f]+")
PAD_MEMBER_RE = re.compile(r"pad[0-9A-Fa-f]*")
EXTERN_RE = re.compile(r"^extern\b([^;]*);", re.MULTILINE)
COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.DOTALL)
MEMBER_RE = re.compile(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?$")


def functions() -> list[str]:
    """Return the function names in ROM order."""
    if not MAIN_ASM.is_file():
        raise SystemExit(f"No {MAIN_ASM}. Run 'make split' first.")
    return GLABEL_RE.findall(MAIN_ASM.read_text(encoding="utf-8"))


def unit_data() -> list[str]:
    """Return the data objects the translation units define at file scope."""
    names: list[str] = []
    for path in sorted([*UNIT_DIRS[0].glob("*.c"), *UNIT_DIRS[1].rglob("*.c")]):
        text = COMMENT_RE.sub("", path.read_text(encoding="utf-8"))
        names += UNIT_DATA_RE.findall(text)
    return names


def externs() -> list[str]:
    text = COMMENT_RE.sub("", GLOBALS_H.read_text(encoding="utf-8"))
    names: list[str] = []
    for body in EXTERN_RE.findall(text):
        body = re.sub(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)", "", body)
        if m := re.search(r"\(\s*\*\s*([A-Za-z_]\w*)", body):
            names.append(m.group(1))
        else:
            names.append(
                re.sub(r"(?:\[[^\]]*\]\s*)+$", "", body.strip()).split()[-1].lstrip("*")
            )
    return names


def types_and_members(path: Path) -> tuple[list[str], list[str]]:
    """Return the typedef names and the member names of a header."""
    text = COMMENT_RE.sub("", path.read_text(encoding="utf-8"))
    text = re.sub(r"^\s*#.*$", "", text, flags=re.MULTILINE)
    types: list[str] = []
    members: list[str] = []
    depth = 0
    statement = ""
    for char in text:
        if char == "{":
            depth += 1
            statement = ""
        elif char == "}":
            depth -= 1
            statement = ""
        elif char == ";":
            declarator = statement.strip()
            statement = ""
            if depth == 0:
                if declarator and re.match(r"^\s*[A-Za-z_]\w*\s*$", declarator):
                    types.append(declarator.strip())
                elif declarator.startswith("typedef") and "(" not in declarator:
                    types.append(re.findall(r"[A-Za-z_]\w*", declarator)[-1])
                continue
            for part in declarator.split(","):
                m = MEMBER_RE.search(part.strip())
                if m and "(" not in part:
                    members.append(m.group(1))
                elif "(" in part and (fp := re.search(r"\(\s*\*\s*(\w+)", part)):
                    members.append(fp.group(1))
        else:
            statement += char
    return types, members


def game_headers() -> list[Path]:
    """Return decomp.h and the header of each game unit (include/<unit>.h)."""
    return [DECOMP_H] + [
        header
        for unit in sorted(UNIT_DIRS[0].glob("*.c"))
        if (header := ROOT / "include" / f"{unit.stem}.h").is_file()
    ]


def ratio(named: int, total: int) -> str:
    share = 100 * named / total if total else 0.0
    return f"{named:5d} / {total:5d}  {share:5.1f}%"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()

    names = functions()
    game = [n for n in names if function_address(n) < SDK_START]
    sdk = [n for n in names if function_address(n) >= SDK_START]
    globals_ = externs()
    local = [n for n in unit_data() if n not in globals_]
    types: list[str] = []
    members: list[str] = []
    for header in game_headers():
        header_types, header_members = types_and_members(header)
        types += header_types
        members += header_members
    counted = [m for m in members if not PAD_MEMBER_RE.fullmatch(m)]

    figures = {
        "game functions": (
            sum(not UNNAMED_FUNCTION_RE.fullmatch(n) for n in game),
            len(game),
        ),
        "sdk functions": (
            sum(not UNNAMED_FUNCTION_RE.fullmatch(n) for n in sdk),
            len(sdk),
        ),
        "globals (globals.h)": (
            sum(not UNNAMED_DATA_RE.fullmatch(n) for n in globals_),
            len(globals_),
        ),
        "unit data (not in globals.h)": (
            sum(not UNNAMED_DATA_RE.fullmatch(n) for n in local),
            len(local),
        ),
        "types (game headers)": (
            sum(not ADDRESS_TYPE_RE.search(n) for n in types),
            len(types),
        ),
        "members (game headers)": (
            sum(not UNKNOWN_MEMBER_RE.fullmatch(m) for m in counted),
            len(counted),
        ),
    }
    if args.json:
        print(
            json.dumps({k: {"named": a, "total": b} for k, (a, b) in figures.items()})
        )
        return 0
    for label, (named, total) in figures.items():
        print(f"{label:28s} {ratio(named, total)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
