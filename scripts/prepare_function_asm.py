#!/usr/bin/env python3
"""Prepare the GCC assembly of a game or LIBSN function for GNU as, through
maspsx.

GCC declares the game globals `.extern`. The small ones the original reaches
through $gp become `.comm`, so that maspsx addresses them through $gp too;
the storage maspsx then emits for them is removed. The delay-slot stores are
rewritten as ASPSX expands them (aspsx_delay_slot.py), and every data object
the file defines gets a section of its own (data_symbols.py).

A game translation unit (UNITS in the Makefile) passes one `--function` per
function and `--no-reference-gp`, which leaves every extern an extern: only
the small data the unit defines is reached through $gp.
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from aspsx_delay_slot import rewrite as rewrite_delay_slot_stores
from aspsx_delay_slot import rewrite_translation_unit
from data_symbols import split_data_sections

GP_REL_RE = re.compile(r"%gp_rel\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)")

GP_OPERAND_RE = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(\s*\$gp\s*\)")

EXTERN_RE = re.compile(
    r"^(\s*)\.extern\s+"
    r"([A-Za-z_][A-Za-z0-9_]*)"
    r"\s*,\s*([0-9]+)\s*$"
)

LABEL_RE = re.compile(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*:\s*$")

SPACE_RE = re.compile(r"^\s*\.space\s+([0-9]+)\s*$")


def read_function(text: str, function: str) -> str:
    patterns = [
        re.compile(
            rf"^\s*glabel\s+{re.escape(function)}\s*$",
            re.MULTILINE,
        ),
        re.compile(
            rf"^\s*{re.escape(function)}\s*:\s*$",
            re.MULTILINE,
        ),
    ]

    start_match = None
    for pattern in patterns:
        start_match = pattern.search(text)
        if start_match:
            break

    if start_match is None:
        raise RuntimeError(f"Could not find {function} in reference assembly")

    start = start_match.end()

    end_match = re.search(
        r"^\s*endlabel\b",
        text[start:],
        re.MULTILINE,
    )

    if end_match:
        return text[start : start + end_match.start()]

    next_function = re.search(
        r"^\s*glabel\s+[A-Za-z_][A-Za-z0-9_]*\s*$",
        text[start:],
        re.MULTILINE,
    )

    if next_function:
        return text[start : start + next_function.start()]

    return text[start:]


def gp_references(reference_asm: Path, function: str) -> set[str]:
    text = reference_asm.read_text()
    body = read_function(text, function)

    result: set[str] = set()

    for match in GP_REL_RE.finditer(body):
        result.add(match.group(1))

    for match in GP_OPERAND_RE.finditer(body):
        result.add(match.group(1))

    return result


def parse_externs(
    gcc_asm: str,
    gp_symbols: set[str],
    small_data_limit: int,
) -> tuple[str, set[str]]:
    transformed: list[str] = []
    converted: set[str] = set()

    for line in gcc_asm.splitlines():
        match = EXTERN_RE.match(line)

        if match is None:
            transformed.append(line)
            continue

        indent, symbol, size_text = match.groups()
        size = int(size_text)

        if symbol in gp_symbols and 0 < size <= small_data_limit:
            transformed.append(f"{indent}.comm {symbol},{size}")
            converted.add(symbol)
        else:
            transformed.append(line)

    return "\n".join(transformed) + "\n", converted


def strip_generated_sbss(
    maspsx_output: str,
    generated_symbols: set[str],
) -> str:
    """Remove the .sbss storage maspsx emits for the converted `.comm` symbols.

    Genuine function-local .sbss variables stay.
    """
    if not generated_symbols:
        return maspsx_output

    lines = maspsx_output.splitlines()
    result: list[str] = []

    in_sbss = False
    i = 0

    while i < len(lines):
        line = lines[i]
        stripped = line.strip()

        if stripped == ".section .sbss":
            in_sbss = True
            result.append(line)
            i += 1
            continue

        if (
            in_sbss
            and stripped.startswith(".section ")
            and stripped != ".section .sbss"
        ):
            in_sbss = False
            result.append(line)
            i += 1
            continue

        if in_sbss:
            # maspsx emits `.align N`, `SYMBOL:`, `.space SIZE`, sometimes
            # without the `.align`.
            if stripped.startswith(".align") and i + 2 < len(lines):
                label_match = LABEL_RE.match(lines[i + 1])
                space_match = SPACE_RE.match(lines[i + 2])

                if (
                    label_match is not None
                    and space_match is not None
                    and label_match.group(1) in generated_symbols
                ):
                    i += 3
                    continue

            label_match = LABEL_RE.match(line)
            if label_match is not None and i + 1 < len(lines):
                space_match = SPACE_RE.match(lines[i + 1])

                if (
                    space_match is not None
                    and label_match.group(1) in generated_symbols
                ):
                    i += 2
                    continue

        result.append(line)
        i += 1

    return "\n".join(result) + "\n"


def run_maspsx(
    maspsx_script: Path,
    input_path: Path,
    aspsx_version: str,
    small_data_limit: int,
    expand_div: bool = False,
) -> str:
    command = [
        sys.executable,
        str(maspsx_script),
        f"--aspsx-version={aspsx_version}",
        f"-G{small_data_limit}",
    ]
    if expand_div:
        command.append("--expand-div")
    command.append(str(input_path))

    completed = subprocess.run(
        command,
        check=True,
        text=True,
        capture_output=True,
    )

    if completed.stderr:
        sys.stderr.write(completed.stderr)

    return completed.stdout


def main() -> int:
    parser = argparse.ArgumentParser(
        description=(
            "Prepare the GCC assembly of one game function for "
            "maspsx by restoring small-data handling for "
            "externally-defined game globals."
        )
    )

    parser.add_argument(
        "--gcc-asm",
        type=Path,
        required=True,
    )
    parser.add_argument(
        "--reference-asm",
        type=Path,
        required=True,
    )
    parser.add_argument(
        "--function",
        required=True,
        action="append",
        help="the function; repeat it for a translation unit of several functions",
    )
    parser.add_argument(
        "--output",
        type=Path,
        required=True,
    )
    parser.add_argument(
        "--maspsx",
        type=Path,
        default=Path("tools/maspsx/maspsx.py"),
    )
    parser.add_argument(
        "--aspsx-version",
        default="2.67",
    )
    parser.add_argument(
        "--small-data-limit",
        type=int,
        default=8,
    )
    parser.add_argument(
        "--expand-div",
        action="store_true",
    )
    parser.add_argument(
        "--no-reference-gp",
        action="store_true",
        help="keep every extern an extern: only what the file defines is small data",
    )

    args = parser.parse_args()

    gcc_asm = args.gcc_asm.read_text()

    # A unit's externs are declared once for all its functions: the symbols
    # any of them reaches through $gp.
    gp_symbols: set[str] = set()
    if not args.no_reference_gp:
        for function in args.function:
            gp_symbols |= gp_references(args.reference_asm, function)

    prepared_asm, converted = parse_externs(
        gcc_asm,
        gp_symbols,
        args.small_data_limit,
    )

    args.output.parent.mkdir(
        parents=True,
        exist_ok=True,
    )

    with tempfile.TemporaryDirectory(prefix="wild9-maspsx-") as tempdir:
        temp_input = Path(tempdir) / "input.s"
        temp_input.write_text(prepared_asm)

        maspsx_output = run_maspsx(
            args.maspsx.resolve(),
            temp_input,
            args.aspsx_version,
            args.small_data_limit,
            args.expand_div,
        )

    final_asm = strip_generated_sbss(
        maspsx_output,
        converted,
    )

    if len(args.function) == 1:
        reference_body = read_function(
            args.reference_asm.read_text(),
            args.function[0],
        )
        final_asm, _ = rewrite_delay_slot_stores(
            final_asm,
            reference_body,
        )
    else:
        final_asm, _ = rewrite_translation_unit(
            final_asm,
            args.reference_asm.read_text(),
        )

    # A tentative definition (`.comm`) stays global: maspsx gives it local
    # .sbss or .bss storage like a `static`, aligned as ASPSX aligns a
    # `.lcomm` (its size rounded up to a power of two, at most 16). The
    # original linker placed commons on word boundaries (g_Iris, 280 bytes,
    # is at 8 mod 16) and the link puts each at its ROM address, so a larger
    # alignment is lowered to a word.
    for symbol in re.findall(
        r"^\s*\.comm\s+([A-Za-z_][A-Za-z0-9_]*)\s*,", gcc_asm, re.MULTILINE
    ):
        final_asm = re.sub(
            rf"^\s*\.align\s+([3-9])\s*\n((?:\s*\.globl\s+{re.escape(symbol)}\s*\n)*"
            rf"{re.escape(symbol)}:\s*$)",
            r"\t.align 2\n\2",
            final_asm,
            count=1,
            flags=re.MULTILINE,
        )
        final_asm = re.sub(
            rf"^{re.escape(symbol)}:\s*$",
            f"\t.globl {symbol}\n{symbol}:",
            final_asm,
            count=1,
            flags=re.MULTILINE,
        )

    # Data the file defines is linked object by object at its ROM address.
    final_asm, _ = split_data_sections(final_asm)

    args.output.write_text(final_asm)

    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (
        RuntimeError,
        OSError,
        subprocess.CalledProcessError,
    ) as exc:
        print(
            f"error: {exc}",
            file=sys.stderr,
        )
        raise SystemExit(1)
