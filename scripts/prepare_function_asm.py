#!/usr/bin/env python3
"""Prepare the GCC assembly of a game or LIBSN source for GNU as, through
maspsx: a function file, a translation unit (UNITS in the Makefile) or
src/main.c (make c).

GCC declares the globals a file does not define `.extern`, and they stay so:
as in the original, a file reaches through $gp only the small data it defines.
Its tentative definitions stay commons, without the storage maspsx gives them,
and every data object it defines gets a section of its own (data_symbols.py).
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from data_symbols import split_data_sections

LABEL_RE = re.compile(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*:\s*$")

SPACE_RE = re.compile(r"^\s*\.space\s+([0-9]+)\s*$")


def strip_generated_storage(
    maspsx_output: str,
    generated_symbols: set[str],
) -> str:
    """Remove the .sbss and .bss storage maspsx emits for `.comm` symbols.

    Genuine `.lcomm` statics stay.
    """
    if not generated_symbols:
        return maspsx_output

    lines = maspsx_output.splitlines()
    result: list[str] = []

    in_bss = False
    i = 0

    while i < len(lines):
        line = lines[i]
        stripped = line.strip()

        if stripped.startswith(".section "):
            in_bss = stripped in (".section .sbss", ".section .bss")
            result.append(line)
            i += 1
            continue

        if in_bss:
            # maspsx emits `.align N`, `.globl SYMBOL` (in .bss), `SYMBOL:`,
            # `.space SIZE`, sometimes without the `.align`.
            j = i
            if lines[j].strip().startswith(".align"):
                j += 1
            while j < len(lines) and lines[j].strip().startswith(".globl"):
                j += 1
            label_match = LABEL_RE.match(lines[j]) if j < len(lines) else None
            if (
                label_match is not None
                and label_match.group(1) in generated_symbols
                and j + 1 < len(lines)
                and SPACE_RE.match(lines[j + 1]) is not None
            ):
                i = j + 2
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
    parser = argparse.ArgumentParser(description=__doc__)

    parser.add_argument(
        "--gcc-asm",
        type=Path,
        required=True,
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
    args = parser.parse_args()

    gcc_asm = args.gcc_asm.read_text()

    args.output.parent.mkdir(
        parents=True,
        exist_ok=True,
    )

    with tempfile.TemporaryDirectory(prefix="wild9-maspsx-") as tempdir:
        temp_input = Path(tempdir) / "input.s"
        temp_input.write_text(gcc_asm)

        maspsx_output = run_maspsx(
            args.maspsx.resolve(),
            temp_input,
            args.aspsx_version,
            args.small_data_limit,
            args.expand_div,
        )

    # A tentative definition stays a common, as ASPSX left it: maspsx gives
    # it storage of its own like a `.lcomm`, which would define the symbol
    # twice when two files define it (g_FileReadFlags in the cd and music
    # modules). The link resolves every common to its ROM address (a data
    # label of the image, or the script's bss symbol), so it asks for no
    # alignment: ld warns when a definition is less aligned than a common.
    tentative = {
        m.group(1): int(m.group(2))
        for m in re.finditer(
            r"^\s*\.comm\s+([A-Za-z_][A-Za-z0-9_]*)\s*,\s*([0-9]+)",
            gcc_asm,
            re.MULTILINE,
        )
    }

    final_asm = strip_generated_storage(
        maspsx_output,
        set(tentative),
    )
    final_asm += "".join(
        f"\t.comm {symbol},{size},1\n" for symbol, size in tentative.items()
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
