#!/usr/bin/env python3
"""Find where the game's original modules begin and end.

The game was compiled from C and assembly files linked in text order.
Nothing in the image names them, so the evidence it keeps becomes constraints
between adjacent functions.

A cut puts a module start between two functions:

- `gp`: ASPSX reaches small data through $gp only in the module that defines
  it, tentatively or not; any other module uses lui/%lo. Below ASPSX 2.70 a
  common is reached through $gp only at offset 0, and the offset of a
  reference is not checked.
- `jtbl`: GCC 2.8.1 aligns jump tables to 8 within an object and objects
  link at 4, so a change of address mod 8 between consecutive tables
  separates their functions.
- `gap`: the 4 KB of zeros after Atan2.
- `asm`: a handwritten function (config/handwritten_functions.txt) comes
  from an assembly file, a module of its own.

A span keeps a run of functions in one module:

- `sdata`, `lcomm`: an initialized small variable has one definer, so its
  $gp users share a module; so do all the users of a `.lcomm` static.
- `order`: each module's .rodata, .sdata and `.lcomm` statics are in link
  order, so the owners of two objects in inverted order share a module.
- `literal`: GCC pools string literals per module.

Commands:
    symbols                  small symbols, their users and access modes
    constraints              every cut and span with its evidence
    map                      fewest module starts and the window of each
    check [FILE]             validate config/game_modules.txt
    candidate FIRST LAST     print a unit that includes a range of functions
    test [FILE [MODULE...]]  make match-unit on each C module's unit, or on a
                             candidate unit if it has none
    sdk                      library padding and data per object

A window of one function is a proven boundary. A run with no evidence may
hold more modules than `map` shows. `--ghidra DIR` adds the function names of
DIR/names.csv to `map` as hints.
"""

from __future__ import annotations

import argparse
import bisect
import csv
import itertools
import re
import struct
import subprocess
import sys
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path

from layout import SDK_START, data_labels, sdk_objects

ROOT = Path(__file__).resolve().parents[1]
FUNCTION_ASM = ROOT / "asm" / "nonmatchings" / "main"
DATA_ASM = ROOT / "asm" / "data"
BSS_SYMBOLS = ROOT / "undefined_syms_auto.txt"
HANDWRITTEN = ROOT / "config" / "handwritten_functions.txt"
GAME_MODULES = ROOT / "config" / "game_modules.txt"
GLOBALS_H = ROOT / "include" / "globals.h"
FUNCTION_SRC = ROOT / "src" / "functions"

DATA_START = 0x80069D88  # g_ScreenFeedbackColor, the first game .data object
SDATA_START = 0x80077464  # _gp
BSS_START = 0x800776D0
# The `.lcomm` statics of every module, in link order, end with LIBSN
# SNMAIN's at 0x80077748; the commons follow.
LCOMM_END = 0x8007774C
BSS_END = 0x800812B8
SMALL_DATA_LIMIT = 8

ADDR_RE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8})\b")
INSN_RE = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(\S+)")
REF_RE = re.compile(
    r"%(hi|lo|gp_rel)\(([A-Za-z_]\w*)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?\)"
)
JAL_RE = re.compile(r"\bjal\s+([A-Za-z_]\w*)\s*$")
DLABEL_RE = re.compile(r"^dlabel (\S+)")
DATA_RE = re.compile(r"\.(asciz|ascii|word|short|byte)\b\s*(.*)")
ASSIGN_RE = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]+)\s*;")


@dataclass
class Ref:
    mode: str  # gp, gpla, abs, la
    symbol: str
    offset: int


@dataclass
class Function:
    name: str
    start: int
    end: int
    index: int = 0
    refs: list[Ref] = field(default_factory=list)
    calls: list[str] = field(default_factory=list)
    handwritten: bool = False


@dataclass
class Symbol:
    name: str
    address: int
    size: int = 0
    text: list[str] = field(default_factory=list)
    words: list[int | str] = field(default_factory=list)

    @property
    def section(self) -> str:
        a = self.address
        if a < DATA_START:
            return "rodata"
        if a < SDATA_START:
            return "data"
        if a < BSS_START:
            return "sdata"
        if a < LCOMM_END:
            return "lcomm"
        return "bss"


def handwritten_names() -> set[str]:
    names: set[str] = set()
    for line in HANDWRITTEN.read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if line:
            names.add(line.split()[0])
    return names


def read_functions(sdk: bool = False) -> list[Function]:
    """Return the game functions in ROM order; with `sdk`, every function."""
    handwritten = handwritten_names()
    functions: list[Function] = []
    for path in FUNCTION_ASM.glob("*.s"):
        start = end = None
        refs: list[Ref] = []
        calls: list[str] = []
        for line in path.read_text(encoding="utf-8").splitlines():
            m = ADDR_RE.match(line)
            if m is None:
                continue
            address = int(m.group(1), 16)
            if start is None:
                start = address
            end = address + 4
            mnemonic = (i.group(1) if (i := INSN_RE.match(line)) else "").lower()
            for r in REF_RE.finditer(line):
                kind, symbol, offset = r.group(1), r.group(2), int(r.group(3) or "0", 0)
                if kind == "hi":
                    continue
                if kind == "gp_rel":
                    mode = "gpla" if mnemonic == "addiu" else "gp"
                else:
                    mode = "la" if mnemonic == "addiu" else "abs"
                refs.append(Ref(mode, symbol, offset))
            if j := JAL_RE.search(line):
                calls.append(j.group(1))
        if start is None or end is None or (start >= SDK_START and not sdk):
            continue
        name = path.stem
        functions.append(
            Function(
                name,
                start,
                end,
                refs=refs,
                calls=calls,
                handwritten=name in handwritten,
            )
        )
    functions.sort(key=lambda f: f.start)
    for i, f in enumerate(functions):
        f.index = i
    return functions


def read_symbols() -> dict[str, Symbol]:
    """Return every data label and bss symbol. A size is the distance to the
    next symbol."""
    symbols: dict[str, Symbol] = {}
    for path in sorted(DATA_ASM.glob("*.s")):
        current: Symbol | None = None
        for line in path.read_text(encoding="utf-8").splitlines():
            if m := DLABEL_RE.match(line):
                current = Symbol(m.group(1), 0)
                symbols[current.name] = current
                continue
            if current is None:
                continue
            a = ADDR_RE.match(line)
            if a and current.address == 0:
                current.address = int(a.group(1), 16)
            if d := DATA_RE.search(line):
                kind, value = d.group(1), d.group(2).strip()
                if kind in ("asciz", "ascii"):
                    current.text.append(value[:60])
                elif kind == "word":
                    current.words.append(
                        int(value, 16) if value.startswith("0x") else value
                    )
    labels = data_labels(sorted(DATA_ASM.glob("*.s")))
    for name, address in labels.items():
        symbols[name].address = address
    for line in BSS_SYMBOLS.read_text(encoding="utf-8").splitlines():
        if (m := ASSIGN_RE.match(line)) and m.group(1) not in symbols:
            address = int(m.group(2), 16)
            if BSS_START <= address < BSS_END:
                symbols[m.group(1)] = Symbol(m.group(1), address)
    ordered = sorted(symbols.values(), key=lambda s: s.address)
    for s, nxt in itertools.pairwise(ordered):
        s.size = nxt.address - s.address
    if ordered:
        ordered[-1].size = 4
    return symbols


def rom_bytes(address: int, size: int) -> bytes:
    exe = ROOT / "iso" / "us" / "SLUS_004.25"
    data = exe.read_bytes()
    offset = address - 0x80010000 + 0x800
    return data[offset : offset + size]


@dataclass
class Cut:
    """A module starts at one of the functions lo+1..hi."""

    lo: int
    hi: int
    kind: str
    evidence: str


@dataclass
class Span:
    """Functions lo..hi are in one module."""

    lo: int
    hi: int
    kind: str
    evidence: str


class Evidence:
    def __init__(self) -> None:
        self.functions = read_functions()
        self.by_name = {f.name: f for f in self.functions}
        self.starts = [f.start for f in self.functions]
        self.symbols = read_symbols()
        self.users: dict[str, dict[int, set[str]]] = defaultdict(
            lambda: defaultdict(set)
        )
        for f in self.functions:
            for r in f.refs:
                self.users[r.symbol][f.index].add(r.mode)
        self.cuts: list[Cut] = []
        self.spans: list[Span] = []
        self.notes: list[str] = []
        self.collect()

    def name(self, i: int) -> str:
        return self.functions[i].name

    def small(self, s: Symbol) -> bool:
        return s.section in ("sdata", "lcomm") or (
            s.section == "bss" and 0 < s.size <= SMALL_DATA_LIMIT
        )

    def definers(self, symbol: str) -> list[int]:
        return sorted(i for i, m in self.users[symbol].items() if m & {"gp", "gpla"})

    def outsiders(self, symbol: str) -> list[int]:
        return sorted(
            i
            for i, m in self.users[symbol].items()
            if "abs" in m and not m & {"gp", "gpla"}
        )

    def collect_gp(self) -> None:
        for name, s in sorted(self.symbols.items(), key=lambda kv: kv[1].address):
            if s.section not in ("sdata", "lcomm", "bss"):
                continue
            definers = self.definers(name)
            if not definers:
                continue
            outsiders = self.outsiders(name)
            for o in outsiders:
                left = [d for d in definers if d < o]
                right = [d for d in definers if d > o]
                why = f"{name} ({s.section}) $gp in {self.name(left[-1] if left else right[0])}, lui/%lo in {self.name(o)}"
                if left:
                    self.cuts.append(Cut(left[-1], o, "gp", why))
                if right:
                    why = f"{name} ({s.section}) lui/%lo in {self.name(o)}, $gp in {self.name(right[0])}"
                    self.cuts.append(Cut(o, right[0], "gp", why))
            if s.section == "sdata" and len(definers) > 1:
                self.spans.append(
                    Span(
                        definers[0],
                        definers[-1],
                        "sdata",
                        f"{name} (.sdata) reached through $gp by {self.name(definers[0])}..{self.name(definers[-1])}",
                    )
                )
            if s.section == "lcomm":
                every = sorted(self.users[name])
                if len(every) > 1:
                    self.spans.append(
                        Span(
                            every[0],
                            every[-1],
                            "lcomm",
                            f"{name} (.lcomm static) used by {self.name(every[0])}..{self.name(every[-1])}",
                        )
                    )

    def anonymous(self, name: str, s: Symbol) -> bool:
        """A jump table or a string literal (GCC puts one of up to 8 bytes in
        .sdata): it belongs to the module of the functions that use it."""
        if s.section not in ("rodata", "sdata"):
            return False
        return name.startswith("jtbl_") or (bool(s.text) and not s.words)

    def collect_order(self) -> None:
        """Add an `order` span between the owners of objects in inverted order.

        Owners: the $gp users of a .sdata variable, every user of a static
        and of an anonymous object.
        """
        for section in ("rodata", "sdata", "lcomm"):
            placed = []
            for name, s in sorted(self.symbols.items(), key=lambda kv: kv[1].address):
                if s.section != section:
                    continue
                if section == "sdata" and not self.anonymous(name, s):
                    owners = self.definers(name)
                elif section == "lcomm" or self.anonymous(name, s):
                    owners = sorted(self.users[name])
                else:
                    continue
                if owners:
                    placed.append((name, owners[0], owners[-1]))
            latest = None  # (name, highest owner so far)
            for name, lo, hi in placed:
                if latest is not None and lo < latest[1]:
                    self.spans.append(
                        Span(
                            lo,
                            latest[1],
                            "order",
                            f".{section} {latest[0]} (used by {self.name(latest[1])}) lies before {name} (used by {self.name(lo)})",
                        )
                    )
                if latest is None or hi > latest[1]:
                    latest = (name, hi)

    def collect_literals(self) -> None:
        for name, s in self.symbols.items():
            if not self.anonymous(name, s) or name.startswith("jtbl_"):
                continue
            users = sorted(self.users[name])
            if len(users) > 1:
                self.spans.append(
                    Span(
                        users[0],
                        users[-1],
                        "literal",
                        f"{name} {s.text[0][:30]} used by {', '.join(self.name(u) for u in users)}",
                    )
                )

    def collect_jump_tables(self) -> None:
        tables = []
        for name, s in sorted(self.symbols.items(), key=lambda kv: kv[1].address):
            if not name.startswith("jtbl_") or s.address >= DATA_START:
                continue
            users = sorted(self.users[name])
            if users:
                tables.append((s, users[0]))
        for (a, ua), (b, ub) in itertools.pairwise(tables):
            if a.address % 8 == b.address % 8 or ua == ub:
                continue
            lo, hi = sorted((ua, ub))
            self.cuts.append(
                Cut(
                    lo,
                    hi,
                    "jtbl",
                    f"{a.name} ({self.name(ua)}) at {a.address % 8} mod 8, {b.name} ({self.name(ub)}) at {b.address % 8} mod 8",
                )
            )

    def collect_text(self) -> None:
        after_gap: set[int] = set()
        for prev, f in itertools.pairwise(self.functions):
            if f.start - prev.end >= 16:
                after_gap.add(f.index)
                self.cuts.append(
                    Cut(
                        f.index - 1,
                        f.index,
                        "gap",
                        f"{f.start - prev.end} zero bytes between {prev.name} and {f.name}",
                    )
                )
        runs: list[list[Function]] = []
        for f in self.functions:
            if f.handwritten:
                if runs and runs[-1][-1].index == f.index - 1:
                    runs[-1].append(f)
                else:
                    runs.append([f])
        # A C module cannot put zeros in .text: the 4 KB block and the function
        # after it (func_800239D8, an empty `jr $ra`) start the assembly module
        # that follows.
        for run in runs:
            before = run[0].index - 1
            if before in after_gap:
                run.insert(0, self.functions[before])
        for run in runs:
            first, last = run[0], run[-1]
            label = first.name if first is last else f"{first.name}..{last.name}"
            if first.index > 0:
                self.cuts.append(
                    Cut(
                        first.index - 1,
                        first.index,
                        "asm",
                        f"{label} handwritten (an assembly module)",
                    )
                )
            if last.index + 1 < len(self.functions):
                self.cuts.append(
                    Cut(
                        last.index,
                        last.index + 1,
                        "asm",
                        f"{label} handwritten (an assembly module)",
                    )
                )
            if len(run) > 1:
                self.spans.append(
                    Span(first.index, last.index, "asm", f"{label} handwritten")
                )

    def collect(self) -> None:
        self.collect_gp()
        self.collect_order()
        self.collect_literals()
        self.collect_jump_tables()
        self.collect_text()
        self.cuts = minimal_cuts(self.cuts)
        self.spans = maximal_spans(self.spans)

    def forbidden(self) -> set[int]:
        """Gaps no module start may take: gap g is before function g."""
        gaps: set[int] = set()
        for s in self.spans:
            gaps.update(range(s.lo + 1, s.hi + 1))
        return gaps

    def contradictions(self) -> list[str]:
        forbidden = self.forbidden()
        out = []
        for c in self.cuts:
            if all(g in forbidden for g in range(c.lo + 1, c.hi + 1)):
                spans = [s for s in self.spans if s.lo < c.hi and c.lo < s.hi]
                out.append(
                    f"{c.kind}: {c.evidence}; spans: "
                    + "; ".join(s.evidence for s in spans)
                )
        return out

    def windows(self) -> list[tuple[int, int, list[Cut]]]:
        """Return (leftmost, rightmost, cuts) per module start, over the
        solutions with the fewest starts."""
        forbidden = self.forbidden()
        cuts = [
            c
            for c in self.cuts
            if any(g not in forbidden for g in range(c.lo + 1, c.hi + 1))
        ]

        def allowed(c: Cut) -> list[int]:
            return [g for g in range(c.lo + 1, c.hi + 1) if g not in forbidden]

        right: list[int] = []
        for c in sorted(cuts, key=lambda c: (max(allowed(c)), c.lo)):
            if not any(c.lo < g <= c.hi for g in right):
                right.append(max(allowed(c)))
        left: list[int] = []
        for c in sorted(cuts, key=lambda c: (-min(allowed(c)), -c.hi)):
            if not any(c.lo < g <= c.hi for g in left):
                left.append(min(allowed(c)))
        left.sort()
        right.sort()
        assert len(left) == len(right)
        out = []
        for lo, hi in zip(left, right):
            served = [
                c
                for c in cuts
                if c.lo < hi and lo <= c.hi and any(lo <= g <= hi for g in allowed(c))
            ]
            out.append((lo, hi, served))
        return out


def minimal_cuts(cuts: list[Cut]) -> list[Cut]:
    """Drop duplicates and every cut that contains a narrower one."""
    unique: dict[tuple[int, int], Cut] = {}
    rank = {"gap": 0, "asm": 1, "jtbl": 2, "gp": 3}
    for c in cuts:
        key = (c.lo, c.hi)
        if key not in unique or rank[c.kind] < rank[unique[key].kind]:
            unique[key] = c
    kept = []
    for c in unique.values():
        if not any(
            o is not c and c.lo <= o.lo and o.hi <= c.hi for o in unique.values()
        ):
            kept.append(c)
    return sorted(kept, key=lambda c: (c.lo, c.hi))


def maximal_spans(spans: list[Span]) -> list[Span]:
    """Drop every span another one of any kind contains (the first kept)."""
    spans = sorted(spans, key=lambda s: (s.lo, -s.hi))
    kept: list[Span] = []
    for s in spans:
        if s.lo == s.hi:
            continue
        if not any(k.lo <= s.lo and s.hi <= k.hi for k in kept):
            kept.append(s)
    return kept


def ghidra_names(directory: Path | None) -> dict[int, str]:
    if directory is None:
        return {}
    path = directory / "names.csv"
    if not path.exists():
        return {}
    names: dict[int, str] = {}
    with path.open(encoding="utf-8") as fh:
        for row in csv.DictReader(fh):
            if row["kind"] == "func" and row["ghidra_name"]:
                names[int(row["address"], 16)] = row["ghidra_name"]
    return names


def prefix(name: str) -> str:
    return name.split("_", 1)[0] if "_" in name else name


@dataclass
class Module:
    name: str
    first: str
    last: str
    path: str
    certainty: str
    evidence: str


def read_modules(path: Path) -> list[Module]:
    modules = []
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        fields = line.split(None, 5)
        if len(fields) < 5:
            raise SystemExit(
                f"{path}:{number}: expected `module first last file certainty evidence`"
            )
        while len(fields) < 6:
            fields.append("")
        modules.append(Module(*fields))
    return modules


def check(ev: Evidence, path: Path) -> int:
    modules = read_modules(path)
    errors: list[str] = []
    start_of: dict[int, Module] = {}
    expected = 0
    for m in modules:
        if m.certainty not in ("proven", "bounded", "open"):
            errors.append(f"{m.name}: certainty must be proven, bounded or open")
        for fn in (m.first, m.last):
            if fn not in ev.by_name:
                errors.append(f"{m.name}: {fn} is not a game function")
        if errors:
            continue
        first, last = ev.by_name[m.first].index, ev.by_name[m.last].index
        if first != expected:
            errors.append(f"{m.name} starts at {m.first}, expected {ev.name(expected)}")
        if last < first:
            errors.append(f"{m.name}: {m.last} comes before {m.first}")
        start_of[first] = m
        expected = last + 1
    if not errors and expected != len(ev.functions):
        errors.append(f"the last module ends before {ev.name(expected)}")
    names = [m.name for m in modules]
    if len(set(names)) != len(names):
        errors.append("a module name is used twice")
    paths = [m.path for m in modules]
    if len(set(paths)) != len(paths):
        errors.append("a file is used twice")
    if not errors:
        starts = set(start_of)
        for c in ev.cuts:
            if not any(c.lo < g <= c.hi for g in starts):
                errors.append(
                    f"no module starts in ({ev.name(c.lo)}, {ev.name(c.hi)}]: {c.kind} {c.evidence}"
                )
        for s in ev.spans:
            for g in range(s.lo + 1, s.hi + 1):
                if g in starts:
                    errors.append(
                        f"{start_of[g].name} starts inside a {s.kind} span: {s.evidence}"
                    )
        for lo, hi, _ in ev.windows():
            if lo == hi and lo not in starts:
                errors.append(f"proven start {ev.name(lo)} is not a module start")
    for e in errors:
        print(f"error: {e}")
    if errors:
        return 1
    print(f"{len(modules)} modules, {len(ev.functions)} game functions: OK")
    return 0


EXTERN_RE = re.compile(r"^extern\s+(.+?)\s*;\s*$")


def module_headers() -> list[Path]:
    """Return the headers of the game modules (include/<module>.h), which
    hold the data a retired unit shares with the others."""
    names = {Path(m.path).stem for m in read_modules(GAME_MODULES)}
    return [p for p in sorted((ROOT / "include").glob("*.h")) if p.stem in names]


def extern_declarations() -> dict[str, tuple[str, Path]]:
    """Return name -> (declaration without `extern`, header) of globals.h and
    the module headers."""
    out: dict[str, tuple[str, Path]] = {}
    for header in [GLOBALS_H, *module_headers()]:
        for line in header.read_text(encoding="utf-8").splitlines():
            if m := EXTERN_RE.match(line):
                decl = m.group(1)
                if n := re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*$", decl):
                    out.setdefault(n.group(1), (decl, header))
    return out


SCALARS = {
    "s8": ("<b", 1),
    "u8": ("<B", 1),
    "char": ("<b", 1),
    "s16": ("<h", 2),
    "u16": ("<H", 2),
    "s32": ("<i", 4),
    "u32": ("<I", 4),
    "int": ("<i", 4),
}


def initializer(decl: str, s: Symbol) -> str | None:
    """Return a C initializer for a small .sdata variable, or None."""
    base = re.sub(r"\b(volatile|const|static)\b", "", decl).strip()
    m = re.match(r"(\w+)\s*(\*?)\s*\w+\s*((?:\[\d*\])?)$", base)
    if m is None:
        return None
    ctype, pointer, array = m.groups()
    data = rom_bytes(s.address, max(s.size, 4))
    if pointer:
        word = struct.unpack("<I", data[:4])[0]
        return "0" if word == 0 else f"(void*)0x{word:08X}"
    if ctype not in SCALARS:
        return None
    fmt, width = SCALARS[ctype]
    if array:
        count = int(array[1:-1]) if array != "[]" else s.size // width
        values = [
            struct.unpack(fmt, data[k * width : (k + 1) * width])[0]
            for k in range(count)
        ]
        return "{" + ", ".join(str(v) for v in values) + "}"
    return str(struct.unpack(fmt, data[:width])[0])


def candidate(ev: Evidence, first: str, last: str) -> str:
    """Return a unit that includes the function files of a range and defines
    the small data the range reaches through $gp."""
    lo, hi = ev.by_name[first].index, ev.by_name[last].index
    block = ev.functions[lo : hi + 1]
    decls = extern_declarations()
    defined: list[Symbol] = []
    for name, users in ev.users.items():
        if name not in ev.symbols:
            continue
        if any(i in users and users[i] & {"gp", "gpla"} for i in range(lo, hi + 1)):
            defined.append(ev.symbols[name])
    defined.sort(key=lambda s: s.address)
    headers = ["types.h", "decomp.h", "functions.h", "globals.h"]
    for s in defined:
        if s.name in decls:
            header = decls[s.name][1].name
            if header not in headers:
                headers.append(header)
    lines = [
        "// Candidate unit (scripts/module_bounds.py candidate): temporary.",
        *(f'#include "{h}"' for h in headers),
        "",
    ]
    for s in defined:
        if s.name not in decls:
            lines.append(
                f"// {s.name}: no declaration in globals.h or a module header"
                " (a function file defines it?)"
            )
            continue
        decl = decls[s.name][0]
        if s.section == "sdata":
            init = initializer(decl, s)
            if init is None:
                lines.append(f"// {s.name}: no initializer generated")
                lines.append(f"{decl};")
            else:
                lines.append(f"{decl} = {init};")
        elif s.section == "lcomm":
            lines.append(f"static {decl};")
        else:
            lines.append(f"{decl};")
    lines.append("")
    for f in block:
        if f.handwritten:
            lines.append(f'INCLUDE_ASM("asm/nonmatchings/main", {f.name});')
        elif (FUNCTION_SRC / f"{f.name}.c").exists():
            lines.append(f'#include "../functions/{f.name}.c"')
        else:
            lines.append(f"// {f.name}: in a retired unit")
    return "\n".join(lines) + "\n"


def test(ev: Evidence, path: Path, only: list[str]) -> int:
    """Run `make match-unit` on each C module: its own file if it exists,
    otherwise a candidate unit, removed afterwards."""
    results = []
    for m in read_modules(path):
        if only and m.name not in only:
            continue
        if not m.path.endswith(".c"):
            results.append((m.name, "skipped (assembly)"))
            continue
        if (ROOT / "src" / m.path).exists():
            unit = m.path[: -len(".c")]
        else:
            unit = f"game/candidate_{m.name}"
            (ROOT / "src" / f"{unit}.c").write_text(candidate(ev, m.first, m.last))
        try:
            out = subprocess.run(
                ["make", "--no-print-directory", "match-unit", f"UNIT={unit}"],
                cwd=ROOT,
                capture_output=True,
                text=True,
                check=False,
            )
        finally:
            if unit.startswith("game/candidate_"):
                (ROOT / "src" / f"{unit}.c").unlink()
                for leftover in (ROOT / "build" / "units").glob(f"{unit}.*"):
                    leftover.unlink()
        lines = out.stdout.splitlines()
        verdict = next((l for l in lines if l.startswith(f"{unit}: ")), None)
        if verdict is None:
            verdict = "build failed: " + " | ".join(
                (out.stderr or out.stdout).strip().splitlines()[-3:]
            )
        else:
            verdict = verdict.split(": ", 1)[1]
            bad = [
                l.split(":")[0]
                for l in lines
                if l.endswith(": MISMATCH") and not l.startswith(unit)
            ]
            if bad:
                verdict += " in " + ", ".join(bad)
        results.append((m.name, verdict))
        print(f"{m.name:<16} {verdict}", flush=True)
    failed = [r for r in results if not r[1].startswith(("MATCH", "skipped"))]
    print(
        f"{len(results) - len(failed)} of {len(results)} modules match or are skipped"
    )
    return 1 if failed else 0


def report_sdk(ev: Evidence) -> None:
    """Print the padding between library functions, which should end at an
    object start, and the data each object uses alone or shares."""
    functions = read_functions(sdk=True)
    objects = sdk_objects()
    starts = {s: o for s, _, o in objects}
    ostarts = [s for s, _, _ in objects]

    def object_of(address: int) -> str:
        if address < SDK_START:
            return "GAME"
        i = bisect.bisect_right(ostarts, address) - 1
        return objects[i][2] if i >= 0 else "?"

    runs = [
        (prev.end, f.start)
        for prev, f in itertools.pairwise(functions)
        if f.start > prev.end and prev.end >= SDK_START
    ]
    at_start = sum(1 for _, end in runs if end in starts)
    print(
        f"# {len(runs)} runs of words between library functions, "
        f"{at_start} end at an object start"
    )
    for begin, end in runs:
        if end not in starts:
            print(
                f"  {begin:08X}-{end:08X} {end - begin:>4} bytes inside {object_of(begin)}"
            )
    print(
        f"# {sum(1 for s, _, _ in objects if s not in {e for _, e in runs})} "
        "objects start right after the previous one (nothing to pad)"
    )

    users: dict[str, set[str]] = defaultdict(set)
    for f in functions:
        for r in f.refs:
            if r.symbol in ev.symbols:
                users[r.symbol].add(object_of(f.start))
    own: dict[str, list[Symbol]] = defaultdict(list)
    shared: dict[str, list[tuple[Symbol, set[str]]]] = defaultdict(list)
    for name, objs in users.items():
        s = ev.symbols[name]
        sdk = objs - {"GAME"}
        if not sdk:
            continue
        if len(objs) == 1:
            own[next(iter(objs))].append(s)
        else:
            for o in sdk:
                shared[o].append((s, objs - {o}))
    print("# data per object: own (used by that object alone), shared")
    for start, end, obj in objects:
        mine = sorted(own.get(obj, []), key=lambda s: s.address)
        theirs = shared.get(obj, [])
        if not mine and not theirs:
            continue
        print(f"{obj} {start:08X}-{end:08X}")
        for s in mine:
            print(f"   own   {s.address:08X} {s.section:<6} {s.name:<14} {s.size:>5}")
        for s, others in sorted(theirs, key=lambda t: t[0].address):
            print(
                f"   share {s.address:08X} {s.section:<6} {s.name:<14} with {', '.join(sorted(others))}"
            )


def report_symbols(ev: Evidence) -> None:
    for name, s in sorted(ev.symbols.items(), key=lambda kv: kv[1].address):
        users = ev.users.get(name)
        if not users or not ev.small(s):
            continue
        modes = ", ".join(
            f"{ev.name(i)}:{'/'.join(sorted(m))}" for i, m in sorted(users.items())
        )
        print(f"{s.address:08X} {s.section:<6} {name:<16} {s.size:>4} {modes}")


def report_constraints(ev: Evidence) -> None:
    print("# cuts: a module starts in (A, B]")
    for c in ev.cuts:
        n = c.hi - c.lo
        print(f"({ev.name(c.lo)}, {ev.name(c.hi)}] n={n:<3} {c.kind:<5} {c.evidence}")
    print("# spans: one module")
    for s in sorted(ev.spans, key=lambda s: (s.lo, s.hi)):
        print(f"[{ev.name(s.lo)}, {ev.name(s.hi)}] {s.kind:<7} {s.evidence}")
    bad = ev.contradictions()
    print(f"# contradictions: {len(bad)}")
    for b in bad:
        print(b)


def references(ev: Evidence) -> dict[str, list[str]]:
    """Return function -> the functions that call it and the data labels
    that hold its address (handler tables)."""
    refs: dict[str, list[str]] = defaultdict(list)
    for f in ev.functions:
        taken = [r.symbol for r in f.refs if r.symbol in ev.by_name]
        for callee in dict.fromkeys(f.calls + taken):
            refs[callee].append(f.name)
    at = {f.start: f.name for f in ev.functions}
    for name, s in ev.symbols.items():
        for w in dict.fromkeys(s.words):
            target = w.split("+")[0].strip() if isinstance(w, str) else at.get(w)
            if target in ev.by_name:
                refs[target].append(name)
    return refs


def report_map(ev: Evidence, ghidra: dict[int, str]) -> None:
    refs = references(ev)
    windows = ev.windows()
    proven = sum(1 for lo, hi, _ in windows if lo == hi)
    print(
        f"# {len(ev.functions)} game functions; {len(windows) + 1} modules at least; "
        f"{proven} starts proven, {len(windows) - proven} in a window"
    )
    for k, (lo, hi, served) in enumerate(windows):
        size = hi - lo + 1
        tag = "proven" if lo == hi else f"window of {size}"
        print(f"start {k + 2}: {ev.name(lo)}..{ev.name(hi)} ({tag})")
        for c in served[:4]:
            print(f"    {c.kind}: {c.evidence}")
        if len(served) > 4:
            print(f"    ... {len(served) - 4} more")
        if lo != hi:
            for g in range(lo - 1, hi + 1):
                f = ev.functions[g]
                by = refs.get(f.name, [])
                shown = ", ".join(by[:3]) + (f" +{len(by) - 3}" if len(by) > 3 else "")
                print(
                    f"      {f.name:<16} {f.end - f.start:>5}  {ghidra.get(f.start, ''):<32} {shown}"
                )


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n\n", 1)[0])
    ap.add_argument(
        "command",
        choices=("symbols", "constraints", "map", "check", "candidate", "test", "sdk"),
    )
    ap.add_argument("args", nargs="*")
    ap.add_argument(
        "--ghidra",
        type=Path,
        help="map: directory with names.csv (columns address, kind, ghidra_name)",
    )
    args = ap.parse_args(argv)
    ev = Evidence()
    if args.command == "symbols":
        report_symbols(ev)
    elif args.command == "constraints":
        report_constraints(ev)
    elif args.command == "map":
        report_map(ev, ghidra_names(args.ghidra))
    elif args.command == "check":
        return check(ev, Path(args.args[0]) if args.args else GAME_MODULES)
    elif args.command == "sdk":
        report_sdk(ev)
    elif args.command == "test":
        path = Path(args.args[0]) if args.args else GAME_MODULES
        return test(ev, path, args.args[1:])
    elif args.command == "candidate":
        if len(args.args) != 2:
            ap.error("candidate FIRST LAST")
        sys.stdout.write(candidate(ev, *args.args))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
