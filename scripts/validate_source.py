#!/usr/bin/env python3
"""Source policy check for decompiled function files.

Rejects what a matching source may not contain: inline assembly that emits
instructions, assembler directives, naked functions, fixed offsets
(docs/STYLE.md, "Typed members, never fixed offsets") and more than one
function definition (`func_XXXXXXXX` or a name of symbols/slus_004.25.txt). Game code may not cast a member's address to
another type either (the include/prim.h helpers do that).

`validate_source.py --check [--accept NAME]... FILE.c...` (make validate)
checks function files named after their functions, and translation units
(any other file, `src/game/pad.c` named `game/pad`), which may define
several functions and get the game only rule under src/game/. It prints the
violations of each rejected file. Exit status 1 when a rejected file is not
accepted with `--accept`. A unit's instruction assembly is accepted when it
lies only in functions named with `--accept`, which stay accepted once their
unit holds them.

`validate_source.py CANDIDATE.c REPORT.txt` checks one file of any name and
writes the verdict to REPORT.txt; exit status 1 and the violation names on
stderr mean it is rejected. The game only rule applies when the environment
variable `FUNCTION_ADDR` holds the address of a game function.
"""

from __future__ import annotations

import argparse
import os
import re
import sys
from pathlib import Path

from layout import SDK_START, function_address, function_name_regex

# fmt: off
MIPS_REG_NAMES = {
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3",
    "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7", "t8", "t9",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
    "k0", "k1", "gp", "sp", "fp", "ra", "hi", "lo",
}
# fmt: on


def strip_comments_and_literals(text):
    out = []
    i = 0
    state = "code"
    while i < len(text):
        ch = text[i]
        nxt = text[i + 1] if i + 1 < len(text) else ""

        if state == "code":
            if ch == "/" and nxt == "/":
                out.extend("  ")
                i += 2
                state = "line_comment"
                continue
            if ch == "/" and nxt == "*":
                out.extend("  ")
                i += 2
                state = "block_comment"
                continue
            if ch == '"':
                out.append(" ")
                i += 1
                state = "string"
                continue
            if ch == "'":
                out.append(" ")
                i += 1
                state = "char"
                continue
            out.append(ch)
            i += 1
            continue

        if state == "line_comment":
            if ch == "\n":
                out.append("\n")
                state = "code"
            else:
                out.append(" ")
            i += 1
            continue

        if state == "block_comment":
            if ch == "*" and nxt == "/":
                out.extend("  ")
                i += 2
                state = "code"
            else:
                out.append("\n" if ch == "\n" else " ")
                i += 1
            continue

        if state in {"string", "char"}:
            if ch == "\\":
                out.append("  ")
                i += 2
                continue
            if (state == "string" and ch == '"') or (state == "char" and ch == "'"):
                out.append(" ")
                i += 1
                state = "code"
                continue
            out.append("\n" if ch == "\n" else " ")
            i += 1

    return "".join(out)


def find_matching_paren(text, open_index):
    depth = 0
    i = open_index
    quote = None
    while i < len(text):
        ch = text[i]
        if quote is not None:
            if ch == "\\":
                i += 2
                continue
            if ch == quote:
                quote = None
            i += 1
            continue
        if ch in {'"', "'"}:
            quote = ch
            i += 1
            continue
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return None


def analyze_asm_constructs(raw):
    """Return (violations, allowed_count) for GCC asm extensions.

    Allowed forms:
      1. register variable binding: register T x asm("a2");
      2. empty-template extended asm barriers such as
         __asm__ volatile("" : "+r"(x));
      3. an asm label on a declaration, which only names the symbol and emits
         no instruction: s32 printf_args(char* fmt) __asm__("printf");

    Anything else (a non-empty template, a basic asm block, asm goto) is a
    violation.
    """
    violations = []
    allowed = 0
    code = strip_comments_and_literals(raw)

    token_re = re.compile(r"(?<![A-Za-z0-9_])(__asm__|__asm|asm)(?![A-Za-z0-9_])")
    for match in token_re.finditer(raw):
        token = match.group(1)
        # `code` keeps the offsets of `raw`: a token it blanked lies in a
        # comment or a literal.
        if code[match.start() : match.end()] != token:
            continue
        pos = match.end()
        suffix = raw[pos:]
        volatile_match = re.match(r"\s+volatile\b", suffix)
        if volatile_match:
            pos += volatile_match.end()
        while pos < len(raw) and raw[pos].isspace():
            pos += 1

        if pos >= len(raw) or raw[pos] != "(":
            violations.append(f"INVALID_ASM_SYNTAX ({token})")
            continue

        close = find_matching_paren(raw, pos)
        if close is None:
            violations.append(f"UNTERMINATED_ASM ({token})")
            continue

        body = raw[pos + 1 : close]
        stripped = body.strip()

        # 1) GCC register-variable binding. The asm string must name a real
        # MIPS register and the containing declaration must contain `register`.
        reg_match = re.fullmatch(r'(["\'])([A-Za-z][A-Za-z0-9]*)\1', stripped)
        label_match = re.fullmatch(r'(")([A-Za-z_][A-Za-z0-9_]*)\1', stripped)
        if reg_match and reg_match.group(2).lower() in MIPS_REG_NAMES:
            statement_start = (
                max(
                    raw.rfind(";", 0, match.start()),
                    raw.rfind("{", 0, match.start()),
                    raw.rfind("}", 0, match.start()),
                )
                + 1
            )
            declaration_prefix = raw[statement_start : match.start()]
            if re.search(r"\bregister\b", declaration_prefix):
                allowed += 1
                continue

        # 2) Empty-template extended asm, a compiler barrier or liveness
        # constraint. Operands and clobbers are fine.
        if re.match(r'^""\s*(?::|$)', stripped):
            allowed += 1
            continue

        # 3) Asm label on a file scope declaration: the string is one C
        # identifier, a declarator comes before the keyword and `;` ends the
        # declaration. Outside every brace nothing is a statement, a file
        # scope asm block has no declarator before it, and `volatile` never
        # belongs to a label.
        if (
            not volatile_match
            and label_match
            and label_match.group(2).lower() not in MIPS_REG_NAMES
        ):
            statement_start = (
                max(
                    raw.rfind(";", 0, match.start()),
                    raw.rfind("{", 0, match.start()),
                    raw.rfind("}", 0, match.start()),
                )
                + 1
            )
            declaration_prefix = code[statement_start : match.start()].strip()
            before = code[: match.start()]
            after = raw[close + 1 :].lstrip()
            if (
                before.count("{") == before.count("}")
                and re.search(r"[\w)\]]$", declaration_prefix)
                and not re.search(r"\bregister\b", declaration_prefix)
                and after.startswith(";")
            ):
                allowed += 1
                continue

        violations.append(f"INSTRUCTION_ASM_FORBIDDEN ({token})")

    return violations, allowed


def check_source(raw, game, unit=False):
    """Return (violations, allowed_asm) for the text of a function file, or
    of a translation unit, which defines several functions.

    The game only rule applies when `game` is true.
    """
    code = strip_comments_and_literals(raw)

    violations = []
    asm_violations, allowed_asm = analyze_asm_constructs(raw)
    violations.extend(asm_violations)

    # Assembler directives, looked for outside comments and literals. A
    # preceding identifier, `)` or `]` makes it a member access (`rgbc.word`).
    if re.search(
        r"(?<![\w)\]])\.(?:word|half|byte|dword|set|section|text|data|globl|ent|end|align)\b",
        code,
    ):
        violations.append("ASSEMBLER_DIRECTIVE")

    if re.search(r"__attribute__\s*\(\s*\(\s*(?:naked|naked_function)", code):
        violations.append("ASSEMBLY_STYLE_ATTRIBUTE")

    # Fixed offsets (docs/STYLE.md): fields are typed members.
    const = r"(?:0x[0-9A-Fa-f]+|\d+)"
    if re.search(r"\bM2C_FIELD\b", code):
        violations.append("FIXED_OFFSET_M2C_FIELD")
    if re.search(
        r"\(\s*(?:u8|s8|char|unsigned\s+char|signed\s+char|void)\s*\*\s*\)\s*[A-Za-z_][\w.\->]*\s*[+-]\s*"
        + const,
        code,
    ):
        violations.append("FIXED_OFFSET_BYTE_POINTER")
    if re.search(
        r"\*\s*\(\s*[A-Za-z_]\w*\s*\*+\s*\)\s*\(\s*[A-Za-z_][\w.\->]*\s*[+-]\s*"
        + const
        + r"\s*\)",
        code,
    ):
        violations.append("FIXED_OFFSET_CAST")
    if re.search(
        r"\(\s*\(\s*(?:s8|u8|s16|u16|s32|u32|int|void)\s*\*\s*\)\s*[A-Za-z_][\w.\->]*\s*\)\s*\[\s*"
        + const
        + r"\s*\]",
        code,
    ):
        violations.append("FIXED_OFFSET_INDEX")
    # Game code stores through a member's address with another width only via
    # the include/prim.h helpers; Sony's C keeps its own idioms, so the rule
    # stays off for it.
    if game and re.search(
        r"\*\s*\(\s*\w+\s*\*+\s*\)\s*&\s*\w+(?:\[[^\]]*\]|->\w+|\.\w+)*(?:->|\.)\w+",
        code,
    ):
        violations.append("MEMBER_REINTERPRET_CAST")

    function_defs = re.findall(
        rf"(?m)^[ \t]*[^()\n;{{}}]*\b({function_name_regex()})[ \t]*\([^()\n;{{}}]*\)[ \t]*\{{",
        code,
    )
    if not unit and len(set(function_defs)) > 1:
        violations.append("MULTIPLE_FUNCTION_DEFINITIONS")

    return sorted(set(violations)), allowed_asm


def function_regions(raw):
    """Return (name, start, end) for each function a unit defines: from the
    end of the previous definition (or the start of the file) to the closing
    brace of its body, so that a helper macro written above a function
    belongs to it."""
    code = strip_comments_and_literals(raw)
    regions = []
    start = 0
    pattern = re.compile(
        rf"(?m)^[ \t]*[^()\n;{{}}]*\b({function_name_regex()})[ \t]*\([^()\n;{{}}]*\)[ \t]*\{{"
    )
    for match in pattern.finditer(code):
        if match.start() < start:
            continue
        depth = 0
        for end in range(match.end() - 1, len(code)):
            if code[end] == "{":
                depth += 1
            elif code[end] == "}":
                depth -= 1
                if depth == 0:
                    break
        regions.append((match.group(1), start, end + 1))
        start = end + 1
    return regions


def unit_accepted_asm(raw, accepted):
    """Return the accepted functions of a unit whose instruction assembly
    explains every INSTRUCTION_ASM_FORBIDDEN of the unit, or None when some
    lies outside them: a function in VALIDATE_ACCEPTED stays accepted once
    its unit holds it."""
    regions = function_regions(raw)
    names = []
    end = 0
    for name, start, end in regions:
        violations, _ = analyze_asm_constructs(raw[start:end])
        if violations:
            if name not in accepted:
                return None
            names.append(name)
    rest, _ = analyze_asm_constructs(raw[end:])
    return None if rest or not names else names


def check_files(paths, accepted):
    """Check function files, named after their functions, and translation
    units (any file outside src/functions/, named by its path under src/,
    such as `game/pad`), and return the exit status."""
    status = 0
    for path in paths:
        raw = path.read_text(errors="replace")
        if path.parent.name == "functions":
            name = path.stem
            violations, _ = check_source(raw, function_address(name) < SDK_START)
        else:
            parts = path.with_suffix("").parts
            name = "/".join(
                parts[parts.index("src") + 1 :] if "src" in parts else parts
            )
            violations, _ = check_source(raw, name.startswith("game/"), unit=True)
            asm = [v for v in violations if v.startswith("INSTRUCTION_ASM_FORBIDDEN")]
            functions = unit_accepted_asm(raw, accepted) if asm else None
            if functions:
                print(f"{name} ({', '.join(functions)}): accepted ({'; '.join(asm)})")
                violations = [v for v in violations if v not in asm]
        if not violations:
            continue
        if name in accepted:
            print(f"{name}: accepted ({'; '.join(violations)})")
        else:
            print(f"{name}: {'; '.join(violations)}", file=sys.stderr)
            status = 1
    return status


def check_candidate(source_path, report_path):
    """Check one file of any name, write its verdict and return the status."""
    function_addr = int(os.environ.get("FUNCTION_ADDR", "0"), 0)
    violations, allowed_asm = check_source(
        source_path.read_text(errors="replace"),
        bool(function_addr) and function_addr < SDK_START,
    )

    if violations:
        report = [
            "SOURCE_POLICY=REJECT",
            "REASON=FORBIDDEN_ASSEMBLY_INJECTION_FIXED_OFFSET_OR_SOURCE_SHAPE",
            "VIOLATIONS=" + ",".join(violations),
            "Allowed GCC asm constructs: register-variable bindings, empty-template barriers and asm labels on declarations only.",
            "Fields are typed struct members: no M2C_FIELD, byte-pointer offsets or constant indexes on void*/s32*.",
            "Game code reinterprets a member's address only through the include/prim.h helpers.",
            "The candidate was rejected before compilation and must never be ranked as a matching candidate.",
        ]
        report_path.write_text("\n".join(report) + "\n")
        print("; ".join(violations), file=sys.stderr)
        return 1

    report_path.write_text(
        "SOURCE_POLICY=ACCEPT\n"
        f"Allowed GCC asm constructs used: {allowed_asm}\n"
        "No instruction-emitting inline assembly or assembly injection detected.\n"
    )
    return 0


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--check", action="store_true", help="check function files")
    ap.add_argument(
        "--accept",
        action="append",
        default=[],
        metavar="NAME",
        help="function whose violations --check reports without failing",
    )
    ap.add_argument("files", nargs="+", type=Path)
    args = ap.parse_args()

    if args.check:
        try:
            return check_files(args.files, frozenset(args.accept))
        except ValueError as exc:
            print(f"error: {exc}", file=sys.stderr)
            return 2
    if len(args.files) != 2:
        ap.error("expected CANDIDATE.c REPORT.txt, or --check FILE.c...")
    return check_candidate(*args.files)


if __name__ == "__main__":
    raise SystemExit(main())
