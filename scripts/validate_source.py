#!/usr/bin/env python3
"""Source policy check for the C translation units (make validate).

Rejects what a matching source may not contain: inline assembly that emits
instructions, assembler directives, naked functions and fixed offsets
(docs/STYLE.md, "Typed members, never fixed offsets"). Game code may not cast a
member's address to another type either (the include/prim.h helpers do that).

`validate_source.py [--accept NAME]... FILE.c...` prints the violations of each
rejected unit, named by its path under src/ (`game/pad`). Exit status 1 when a
rejected unit is not accepted with `--accept`. A unit's instruction assembly is
also accepted when it lies only in functions named with `--accept`.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

from layout import function_name_regex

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
    """Return the violations among the GCC asm extensions of a text.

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
                continue

        # 2) Empty-template extended asm, a compiler barrier or liveness
        # constraint. Operands and clobbers are fine.
        if re.match(r'^""\s*(?::|$)', stripped):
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
                continue

        violations.append(f"INSTRUCTION_ASM_FORBIDDEN ({token})")

    return violations


def check_source(raw, game):
    """Return the violations of a unit's text.

    The game only rule applies when `game` is true.
    """
    code = strip_comments_and_literals(raw)

    violations = analyze_asm_constructs(raw)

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

    return sorted(set(violations))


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
        end = opening = match.end() - 1
        for end in range(opening, len(code)):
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
        if analyze_asm_constructs(raw[start:end]):
            if name not in accepted:
                return None
            names.append(name)
    rest = analyze_asm_constructs(raw[end:])
    return None if rest or not names else names


def check_files(paths, accepted):
    status = 0
    for path in paths:
        raw = path.read_text(errors="replace")
        parts = path.with_suffix("").parts
        name = "/".join(parts[parts.index("src") + 1 :] if "src" in parts else parts)
        violations = check_source(raw, name.startswith("game/"))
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


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "--accept",
        action="append",
        default=[],
        metavar="NAME",
        help="function or unit whose violations are reported without failing",
    )
    ap.add_argument("files", nargs="+", type=Path)
    args = ap.parse_args()
    return check_files(args.files, frozenset(args.accept))


if __name__ == "__main__":
    raise SystemExit(main())
