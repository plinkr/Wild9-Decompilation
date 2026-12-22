#!/usr/bin/env python3
"""Rename a batch of symbols across the tree.

`rename_symbols.py BATCH.csv [--dry-run]` reads rows `old,new,kind,evidence`
(with that header line) and, when every check passes:

1. names each function, inner entry point and data symbol in
   symbols/slus_004.25.txt (`type:func`, `type:label`, no type), which splat
   writes into the assembly; an alias of config/data_aliases.txt only changes
   there;
2. moves src/functions/<old>.c to <new>.c with `git mv`;
3. replaces the old name as a whole word in the tracked files of src/,
   include/, config/, docs/, scripts/, the Makefile and README.md, and in
   the notes of docs/ai_match/ (not ghidra/ nor sdk_map.txt, which keeps the
   `func_` alias of every PsyQ name), then runs clang-format on the C files
   it changed and scripts/sort_declarations.py;
4. splits again (`make prepare`) and checks that splat's output no longer
   has the old names.

Kinds: `func`, `label` (an entry point inside a function), `data` (a global,
a bss symbol or an alias), `type`, `member` (`Type.member`, only when that
member name is declared once in include/), `macro`. An identifier derived
from a symbol (`func_8001D96C_inline`, `D_8007768C_Node`, `D_8007782C_READ8`)
is a row of its own: the batch fails while any is left, and while any old
name is left as a word. A directory in a path (`asm/nonmatchings/main`) is
never rewritten nor counted; a file name (`functions/func_X.c`) is.

`--names-csv docs/ai_match/ghidra/names.csv` marks the rows of the renamed
symbols `applied`, for scripts/ai/ghidra/sync_back.py.

The gates still run by hand afterwards: make relink, make relink UNITS=,
make verify, make match-unit, make shift-test, make validate,
make check-prototypes.
"""

from __future__ import annotations

import argparse
import csv
import re
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

from layout import (
    ROOT,
    SYMBOLS,
    data_address,
    data_aliases,
    function_address,
    named_symbols,
)

KINDS = ("func", "label", "data", "type", "member", "macro")
SYMBOL_KINDS = ("func", "label", "data")
SCOPE_DIRS = ("src", "include", "config", "docs", "scripts")
SCOPE_FILES = ("Makefile", "README.md")
NOTES_DIR = ROOT / "docs" / "ai_match"
NOTES_EXCLUDED = (NOTES_DIR / "ghidra", NOTES_DIR / "sdk_map.txt")
FUNCTION_DIR = Path("src/functions")
SPLAT_OUTPUTS = (
    "asm/800.s",
    "asm/data",
    "asm/nonmatchings/main",
    "undefined_syms_auto.txt",
)
IDENTIFIER_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
PLACEHOLDER_RE = re.compile(r"(?:func|D|DAT|jtbl)_[0-9A-Fa-f]{8}\w*")
# Never a new or an old name: C keywords, and `main`, which every
# asm/nonmatchings/main path holds and to which GCC adds a call to __main.
RESERVED = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if", "inline",
    "int", "long", "register", "return", "short", "signed", "sizeof", "static",
    "struct", "switch", "typedef", "union", "unsigned", "void", "volatile",
    "while", "asm", "main",
}  # fmt: skip
STYLE = {
    "func": (re.compile(r"[A-Z][A-Za-z0-9]*"), "PascalCase"),
    "label": (re.compile(r"[A-Z][A-Za-z0-9]*"), "PascalCase"),
    "data": (re.compile(r"[gs]_[A-Z][A-Za-z0-9]*"), "g_PascalCase or s_PascalCase"),
    "type": (re.compile(r"[A-Z][A-Za-z0-9]*"), "PascalCase"),
    "member": (re.compile(r"[a-z][A-Za-z0-9]*"), "camelCase"),
    "macro": (re.compile(r"[A-Z][A-Z0-9_]*"), "SCREAMING_SNAKE_CASE"),
}


@dataclass
class Row:
    old: str
    new: str
    kind: str
    evidence: str

    @property
    def word(self) -> str:
        """The identifier the tree spells: a member's name without its type."""
        return self.old.split(".", 1)[1] if self.kind == "member" else self.old


def word_re(name: str) -> re.Pattern[str]:
    """The name as a whole word or a file name, not a directory in a path."""
    n = re.escape(name)
    return re.compile(rf"(?<![A-Za-z0-9_/]){n}(?![A-Za-z0-9_])|(?<=/){n}(?=\.\w)")


def derived_re(name: str) -> re.Pattern[str]:
    """Identifiers made of the name and a suffix (`func_X_inline`)."""
    return re.compile(rf"(?<![A-Za-z0-9_]){re.escape(name)}_[A-Za-z0-9_]+")


def scope_files() -> list[Path]:
    tracked = subprocess.check_output(
        ["git", "ls-files", "-z", "--", *SCOPE_DIRS, *SCOPE_FILES], cwd=ROOT, text=True
    ).split("\0")
    paths = {ROOT / p for p in tracked if p}
    if NOTES_DIR.is_dir():
        paths.update(
            p for p in NOTES_DIR.rglob("*") if p.suffix in (".md", ".c", ".h", ".txt")
        )
    paths.discard(SYMBOLS)
    result: list[Path] = []
    for path in sorted(paths):
        if any(path == ex or ex in path.parents for ex in NOTES_EXCLUDED):
            continue
        if not path.is_file():
            continue
        try:
            path.read_text(encoding="utf-8")
        except UnicodeDecodeError:
            continue
        result.append(path.relative_to(ROOT))
    return result


def read_batch(path: Path) -> list[Row]:
    with path.open(encoding="utf-8", newline="") as f:
        reader = csv.DictReader(f)
        missing = {"old", "new", "kind", "evidence"} - set(reader.fieldnames or [])
        if missing:
            raise SystemExit(f"{path}: missing columns {', '.join(sorted(missing))}")
        return [
            Row(*(r[k].strip() for k in ("old", "new", "kind", "evidence")))
            for r in reader
            if r["old"].strip() and not r["old"].startswith("#")
        ]


def symbol_address(row: Row) -> int:
    if row.kind in ("func", "label"):
        return function_address(row.old)
    return data_address(row.old)


def check(rows: list[Row], texts: dict[Path, str]) -> list[str]:
    """Return the problems of a batch before anything changes."""
    errors: list[str] = []
    olds = [r.old for r in rows]
    news = [r.new for r in rows]
    for name in sorted({n for n in olds + news if (olds + news).count(n) > 1}):
        errors.append(f"{name}: in more than one row")
    symbols = named_symbols()
    for row in rows:
        where = f"{row.old} -> {row.new}"
        if row.kind not in KINDS:
            errors.append(f"{where}: unknown kind {row.kind!r} ({', '.join(KINDS)})")
            continue
        if not row.evidence:
            errors.append(f"{where}: no evidence")
        if not IDENTIFIER_RE.fullmatch(row.new) or row.new in RESERVED:
            errors.append(f"{where}: {row.new} is not a usable name")
            continue
        if row.word in RESERVED:
            errors.append(f"{where}: {row.word} is reserved; rename it by hand")
            continue
        if PLACEHOLDER_RE.fullmatch(row.new):
            errors.append(f"{where}: the new name is still a placeholder")
        pattern, style = STYLE[row.kind]
        if not pattern.fullmatch(row.new):
            print(f"warning: {where}: not {style} (docs/STYLE.md)", file=sys.stderr)
        if row.kind in SYMBOL_KINDS:
            try:
                symbol_address(row)
            except ValueError as exc:
                errors.append(f"{where}: {exc}")
            if row.new in symbols:
                errors.append(f"{where}: {row.new} is already in {SYMBOLS.name}")
        if row.kind == "member":
            if "." not in row.old:
                errors.append(f"{where}: a member is written Type.member")
                continue
            declared = sum(
                len(re.findall(rf"\b{re.escape(row.word)}\b\s*(?:\[[^\]]*\])*\s*;", t))
                for p, t in texts.items()
                if p.parts[0] == "include"
            )
            if declared != 1:
                errors.append(
                    f"{where}: {row.word} is declared {declared} times in include/; "
                    "rename it by hand"
                )
        if not any(word_re(row.word).search(t) for t in texts.values()):
            errors.append(f"{where}: {row.word} does not occur in the tree")
        if row.kind != "member":
            taken = [str(p) for p, t in texts.items() if word_re(row.new).search(t)]
            if taken:
                errors.append(
                    f"{where}: {row.new} already occurs in {', '.join(taken[:5])}"
                )
    return errors


def rewrite(texts: dict[Path, str], rows: list[Row]) -> dict[Path, str]:
    """Return the files the batch changes, with their new text."""
    changed: dict[Path, str] = {}
    for path, text in texts.items():
        new = text
        for row in rows:
            new = word_re(row.word).sub(row.new, new)
        if new != text:
            changed[path] = new
    return changed


def leftovers(texts: dict[Path, str], rows: list[Row]) -> list[str]:
    """Return every place an old name, or an identifier derived from it, is
    left."""
    found: list[str] = []
    for path, text in texts.items():
        for row in rows:
            if row.kind == "member":
                continue
            for pattern in (word_re(row.word), derived_re(row.word)):
                for m in pattern.finditer(text):
                    line = text.count("\n", 0, m.start()) + 1
                    found.append(f"{path}:{line}: {m.group(0)}")
    return found


def update_symbols(rows: list[Row]) -> str:
    """Return the symbols file with the batch's names."""
    lines = SYMBOLS.read_text(encoding="utf-8").splitlines()
    aliases = data_aliases()
    for row in rows:
        if row.kind not in SYMBOL_KINDS or row.old in aliases:
            continue
        old_line = re.compile(rf"^(\s*){re.escape(row.old)}(\s*=)")
        index = next((i for i, line in enumerate(lines) if old_line.match(line)), None)
        if index is not None:
            lines[index] = old_line.sub(rf"\g<1>{row.new}\g<2>", lines[index])
            continue
        address = symbol_address(row)
        suffix = {"func": " // type:func", "label": " // type:label"}.get(row.kind, "")
        # Address order, after the first line (entrypoint).
        position = len(lines)
        for i, line in enumerate(lines[1:], 1):
            m = re.match(r"\s*\w+\s*=\s*0x([0-9A-Fa-f]+)", line)
            if m and int(m.group(1), 16) > address:
                position = i
                break
        lines.insert(position, f"{row.new} = 0x{address:08X};{suffix}")
    return "\n".join(lines) + "\n"


def update_names_csv(path: Path, rows: list[Row], addresses: dict[str, int]) -> int:
    """Mark the rows of the renamed names `applied`, adding a row for a name
    Ghidra had none for; return how many."""
    with path.open(encoding="utf-8", newline="") as f:
        reader = csv.DictReader(f)
        fields = list(reader.fieldnames or [])
        records = list(reader)
    by_old = {r.old: r for r in rows}
    seen: set[str] = set()
    for record in records:
        row = by_old.get(record.get("repo_name", ""))
        if row is None:
            continue
        seen.add(row.old)
        record["repo_name"] = row.new
        record["proposed_name"] = row.new
        record["status"] = "applied"
        note = f"applied: {row.evidence}"
        record["evidence"] = (
            f"{note}; {record['evidence']}" if record["evidence"] else note
        )
    for row in rows:
        if row.old in seen or row.kind == "macro":
            continue
        address = addresses.get(row.old)
        record = dict.fromkeys(fields, "")
        record.update(
            address=f"0x{address:08X}" if address is not None else "",
            kind={"func": "func", "label": "func"}.get(row.kind, row.kind),
            repo_name=row.new,
            proposed_name=row.new,
            status="applied",
            evidence=f"applied: {row.evidence}",
        )
        records.append(record)
    count = len(rows)
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=fields)
        writer.writeheader()
        writer.writerows(records)
    return count


def stale_splat_output(rows: list[Row]) -> list[str]:
    """Return the places splat's output still has an old symbol name."""
    olds = {r.old for r in rows if r.kind in SYMBOL_KINDS}
    stale: list[str] = []
    for output in SPLAT_OUTPUTS:
        target = ROOT / output
        paths = sorted(target.rglob("*.s")) if target.is_dir() else [target]
        for path in paths:
            if path.stem in olds:
                stale.append(str(path.relative_to(ROOT)))
                continue
            text = path.read_text(encoding="utf-8")
            stale += [
                f"{path.relative_to(ROOT)}: {old}"
                for old in sorted(olds)
                if re.search(rf"(?<![\w.]){re.escape(old)}(?!\w)", text)
            ]
    return stale


def main() -> int:
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("batch", type=Path)
    ap.add_argument(
        "--dry-run", action="store_true", help="check and list, change nothing"
    )
    ap.add_argument("--no-split", action="store_true", help="do not run make prepare")
    ap.add_argument("--names-csv", type=Path, help="docs/ai_match/ghidra/names.csv")
    args = ap.parse_args()

    rows = read_batch(args.batch)
    if not rows:
        print("error: empty batch", file=sys.stderr)
        return 1
    texts = {p: (ROOT / p).read_text(encoding="utf-8") for p in scope_files()}

    errors = check(rows, texts)
    if errors:
        print("error: batch not applied:\n  " + "\n  ".join(errors), file=sys.stderr)
        return 1
    changed = rewrite(texts, rows)
    left = leftovers({**texts, **changed}, rows)
    if left:
        print(
            "error: batch not applied, old names would be left (a derived "
            "identifier needs a row of its own):\n  " + "\n  ".join(left[:60]),
            file=sys.stderr,
        )
        return 1

    moves = {
        FUNCTION_DIR / f"{r.old}.c": FUNCTION_DIR / f"{r.new}.c"
        for r in rows
        if r.kind == "func" and (ROOT / FUNCTION_DIR / f"{r.old}.c").is_file()
    }
    for row in rows:
        print(f"{row.kind:6s} {row.old} -> {row.new}  ({row.evidence})")
    for src, dst in moves.items():
        print(f"git mv {src} {dst}")
    print(f"{len(changed)} files to rewrite:")
    for path in sorted(changed):
        print(f"  {path}")
    if args.dry_run:
        return 0

    addresses = {r.old: symbol_address(r) for r in rows if r.kind in SYMBOL_KINDS}
    SYMBOLS.write_text(update_symbols(rows), encoding="utf-8")
    for path, text in changed.items():
        (ROOT / path).write_text(text, encoding="utf-8")
    for src, dst in moves.items():
        subprocess.run(["git", "mv", str(src), str(dst)], cwd=ROOT, check=True)
    c_files = [
        str(moves.get(p, p))
        for p in changed
        if p.suffix in (".c", ".h") and p.parts[0] in ("src", "include")
    ]
    if c_files:
        subprocess.run(
            ["clang-format", "--style=file", "-i", *c_files], cwd=ROOT, check=True
        )
    subprocess.run(
        [
            sys.executable,
            "scripts/sort_declarations.py",
            "include/functions.h",
            "include/globals.h",
        ],
        cwd=ROOT,
        check=True,
    )
    if args.names_csv:
        print(
            f"{args.names_csv}: {update_names_csv(args.names_csv, rows, addresses)} rows applied"
        )
    if args.no_split:
        return 0

    subprocess.run(["make", "--no-print-directory", "prepare"], cwd=ROOT, check=True)
    stale = stale_splat_output(rows)
    if stale:
        print(
            "error: splat still writes old names:\n  " + "\n  ".join(stale[:40]),
            file=sys.stderr,
        )
        return 1
    print("Renamed. Run the gates: make relink, make relink UNITS=, make verify, "
          "make match-unit, make shift-test, make validate, make check-prototypes.")  # fmt: skip
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
