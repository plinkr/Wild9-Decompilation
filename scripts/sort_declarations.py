#!/usr/bin/env python3
"""Sort and deduplicate function and data declarations by address.

Rewrites each header in place (make format, make sort-declarations). A
function is `func_XXXXXXXX` or named in symbols/slus_004.25.txt, a data
symbol `D_XXXXXXXX` or named there or in config/data_aliases.txt
(scripts/layout.py). Stops with an error when a symbol has two different
declarations or comments, or when other text sits between the declarations.
"""

import itertools
import re
import sys
from pathlib import Path

from layout import (
    data_address,
    data_name_regex,
    function_address,
    function_name_regex,
)

FUNCTION = function_name_regex()
DATA = data_name_regex()

# A declaration may be wrapped by clang-format over several lines; the
# continuation lines are always indented.
CONTINUATION = r"(?:\n[ \t]+[^\n;]*)*"

DECLARATION = re.compile(
    rf"""(?mx)
    ^
    (?P<decl>
        (?:
            [ \t]*extern[^\n;]*\b(?:{DATA})\b[^\n;]*{CONTINUATION};
            |
            [^\n;]*\b(?:{FUNCTION})\b[^\n;]*{CONTINUATION};
        )
    )
    [ \t]*
    (?P<comment>//[^\n]*)?
    (?P<newline>\n|$)
    """
)

FUNCTION_SYMBOL = re.compile(rf"\b(?:{FUNCTION})\b")
DATA_SYMBOL = re.compile(rf"\b(?:{DATA})\b")


def normalize_comment(comment: str | None) -> str:
    if not comment:
        return ""
    return comment.strip()


def normalize_declaration(decl: str) -> str:
    """Ignore the line wrapping clang-format may have applied."""
    decl = re.sub(r"\s+", " ", decl)
    return decl.replace("( ", "(").replace(" )", ")")


def declaration_key(decl: str) -> tuple[str, int]:
    """Return (kind, address): `extern` declares data, the rest functions."""
    if decl.lstrip().startswith("extern"):
        match = DATA_SYMBOL.search(decl)
        if match:
            return "data", data_address(match.group(0))
    match = FUNCTION_SYMBOL.search(decl)
    if match:
        return "func", function_address(match.group(0))
    raise ValueError(f"Could not determine declaration address: {decl!r}")


def symbol_label(key: tuple[str, int]) -> str:
    kind, address = key
    return f"{kind} at 0x{address:08X}"


def declaration_code(match: re.Match[str]) -> str:
    return match.group("decl").rstrip()


def format_declaration(
    decl: str,
    comment: str,
    newline: str,
) -> str:
    if comment:
        return f"{decl.rstrip()} {comment.strip()}{newline}"
    return f"{decl.rstrip()}{newline}"


def sort_declarations(path: Path) -> None:
    text = path.read_text()

    matches = list(DECLARATION.finditer(text))
    if not matches:
        return

    # The sort rewrites the whole region: blank lines between declarations
    # are dropped, and any other text there would be lost, so it is an error.
    start = matches[0].start()
    end = matches[-1].end()

    for previous, current in itertools.pairwise(matches):
        gap = text[previous.end() : current.start()]
        if gap.strip():
            line = text.count("\n", 0, previous.end()) + 1
            raise SystemExit(
                f"{path}: declarations are not in one contiguous block "
                f"(unrelated text after line {line}: {gap.strip()!r}); "
                "refusing to reorder to avoid deleting unrelated comments or code."
            )

    declarations: dict[tuple[str, int], tuple[str, str, str]] = {}

    for match in matches:
        decl = declaration_code(match)
        comment = normalize_comment(match.group("comment"))
        newline = match.group("newline")

        key = declaration_key(decl)

        if key not in declarations:
            declarations[key] = (decl, comment, newline)
            continue

        previous_decl, previous_comment, _ = declarations[key]

        if normalize_declaration(previous_decl) != normalize_declaration(decl):
            symbol = symbol_label(key)
            raise SystemExit(
                f"{path}: conflicting declarations for {symbol}:\n"
                f"  {previous_decl};"
                + (f" {previous_comment}" if previous_comment else "")
                + "\n"
                f"  {decl};" + (f" {comment}" if comment else "")
            )

        # Same declaration: preserve the comment if only one copy has it.
        if previous_comment and comment and previous_comment != comment:
            symbol = symbol_label(key)
            raise SystemExit(
                f"{path}: conflicting comments for {symbol}:\n"
                f"  {previous_comment}\n"
                f"  {comment}"
            )

        if not previous_comment and comment:
            declarations[key] = (previous_decl, comment, newline)

    ordered = sorted(
        declarations.values(),
        key=lambda item: declaration_key(item[0]),
    )

    output = "".join(
        format_declaration(decl, comment, newline) for decl, comment, newline in ordered
    )

    path.write_text(text[:start] + output + text[end:])


def main() -> None:
    if len(sys.argv) < 2:
        raise SystemExit(f"Usage: {sys.argv[0]} HEADER [HEADER ...]")

    for argument in sys.argv[1:]:
        sort_declarations(Path(argument))


if __name__ == "__main__":
    main()
