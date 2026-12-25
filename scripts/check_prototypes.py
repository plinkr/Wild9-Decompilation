#!/usr/bin/env python3
"""Check that the prototypes of the headers agree with the units' definitions.

Compares return and parameter types; parameter names, array bounds and the
`register`, `const`, `volatile`, `static` and `inline` keywords are ignored.
Exit status 1 on a conflict.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

from layout import function_name_regex

FUNC_RE = re.compile(rf"\b(?:{function_name_regex()})\b")
COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.DOTALL)
STORAGE_RE = re.compile(r"\b(?:register|const|volatile|static|inline)\b")
IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
TYPE_KEYWORDS = {
    "void",
    "int",
    "char",
    "long",
    "short",
    "signed",
    "unsigned",
    "float",
    "double",
    "struct",
    "union",
    "enum",
    "_Bool",
}


class Decl:
    __slots__ = ("args", "line", "name", "path", "ret")

    def __init__(self, name: str, ret: str, args: str, path: str, line: int) -> None:
        self.name = name
        self.ret = ret
        self.args = args
        self.path = path
        self.line = line

    def render(self) -> str:
        params = normalise_params(self.args)
        return f"{self.ret} {self.name}({', '.join(params) if params else 'void'})"

    def signature(self) -> tuple[str, tuple[str, ...]]:
        return (canon_type(self.ret), normalise_params(self.args))


def strip_comments(text: str) -> str:
    return COMMENT_RE.sub(lambda m: " " * len(m.group(0)), text)


def canon_type(text: str) -> str:
    t = re.sub(r"\[[^\]]*\]", "", text)
    t = re.sub(r"\basm\s*\(.*?\)", " ", t, flags=re.DOTALL)
    t = STORAGE_RE.sub(" ", t)
    return re.sub(r"\s+", "", t)


NAME_ONLY = re.compile(r"^(\*+)([A-Za-z_][A-Za-z0-9_]*)$")
TAG_KEYWORDS = {"struct", "union", "enum"}


def drop_param_name(param: str) -> str:
    text = re.sub(r"\[[^\]]*\]", " ", param)
    text = re.sub(r"\basm\s*\(.*?\)", " ", text, flags=re.DOTALL)
    text = STORAGE_RE.sub(" ", text)
    tokens = text.split()
    if len(tokens) < 2:
        return text

    last = tokens[-1]

    m = NAME_ONLY.match(last)
    if m:
        return " ".join(tokens[:-1] + [m.group(1)])

    if len(tokens) == 2 and tokens[-2] in TAG_KEYWORDS:
        return text

    if IDENT_RE.fullmatch(last) and last not in TYPE_KEYWORDS:
        return " ".join(tokens[:-1])

    return text


def split_top_level(text: str) -> list[str]:
    out, depth, cur = [], 0, []
    for ch in text:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    if "".join(cur).strip():
        out.append("".join(cur))
    return [x.strip() for x in out if x.strip()]


def normalise_params(args: str) -> tuple[str, ...]:
    a = args.strip()
    if not a or a == "void":
        return ()
    return tuple(canon_type(drop_param_name(p)) for p in split_top_level(a))


def scan_calls(text: str) -> list[tuple[str, str, str, int, int]]:
    out = []
    for m in FUNC_RE.finditer(text):
        i = m.end()
        while i < len(text) and text[i] in " \t":
            i += 1
        if i >= len(text) or text[i] != "(":
            continue
        depth, j = 0, i
        while j < len(text):
            if text[j] == "(":
                depth += 1
            elif text[j] == ")":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        if j >= len(text):
            continue
        head = text[text.rfind("\n", 0, m.start()) + 1 : m.start()]
        out.append(
            (
                head,
                m.group(0),
                text[i + 1 : j],
                text.count("\n", 0, m.start()) + 1,
                j + 1,
            )
        )
    return out


def prototypes_from_header(path: Path) -> list[Decl]:
    text = strip_comments(path.read_text())
    decls = []
    for head, name, args, line, end in scan_calls(text):
        tail = text[end:]
        if not tail.lstrip(" \t\r\n").startswith(";"):
            continue
        decls.append(Decl(name, head.strip() or "int", args, str(path), line))
    return decls


def definitions_from_source(path: Path) -> list[Decl]:
    text = strip_comments(path.read_text())
    decls = []
    for head, name, args, line, end in scan_calls(text):
        if text[end : end + 40].lstrip(" \t\r\n")[:1] != "{":
            continue
        decls.append(Decl(name, head.strip() or "int", args, str(path), line))
    return decls


def main() -> int:
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--header", action="append", required=True, type=Path)
    ap.add_argument(
        "--unit-dir",
        action="append",
        required=True,
        type=Path,
        help="directory of translation units, searched recursively",
    )
    args = ap.parse_args()

    protos: dict[str, list[Decl]] = {}
    for header in args.header:
        for decl in prototypes_from_header(header):
            protos.setdefault(decl.name, []).append(decl)

    defs: dict[str, list[Decl]] = {}
    for unit_dir in args.unit_dir:
        for path in sorted(unit_dir.rglob("*.c")):
            for decl in definitions_from_source(path):
                defs.setdefault(decl.name, []).append(decl)

    checked = sorted(set(protos) & set(defs))
    errors = [
        f"{p.path}:{p.line}: prototype `{p.render()}` conflicts with "
        f"definition `{d.render()}` in {d.path}:{d.line}"
        for name in checked
        for p in protos[name]
        for d in defs[name]
        if p.signature() != d.signature()
    ]
    for error in errors:
        print("error: " + error, file=sys.stderr)
    print(
        f"definitions={sum(map(len, defs.values()))} prototypes={len(protos)} "
        f"checked={len(checked)} errors={len(errors)}"
    )
    return 1 if errors else 0


if __name__ == "__main__":
    raise SystemExit(main())
