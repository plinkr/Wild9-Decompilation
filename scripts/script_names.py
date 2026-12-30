"""The names the C gives to what the bytecode scripts use.

Everything is read from src/game/ and include/ when it is asked for: the tables
(s_ScriptOpcodes, s_EntityVars, s_ScriptNatives, s_ActorClassNames, ...), the
members of ScriptGlobalVars, the enums and defines, and which constants a
handler compares an operand with. A rename in the C is a rename in the output;
a table, struct or function that is not where this file looks for it stops the
tool with its name.

A module of scripts/script_disasm.py.
"""

from __future__ import annotations

import ast
import operator
import re
from functools import cache
from typing import NamedTuple

from layout import ROOT

GAME = ROOT / "src" / "game"
INCLUDE = ROOT / "include"

COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.DOTALL)
DEFINE_RE = re.compile(r"^#define[ \t]+(\w+)[ \t]+(\S.*)$", re.MULTILINE)
ENUM_RE = re.compile(r"\benum(?:\s+\w+)?\s*\{([^}]*)\}")
FUNCTION_RE = re.compile(
    r"^(?:static\s+)?(?:inline\s+)?\w+\*?\s+(\w+)\(([^;{}]*)\)\s*\{\n(.*?)^\}",
    re.MULTILINE | re.DOTALL,
)
# A one line body: `s32 ScriptOpNop(ScriptCtx* ctx) { return 1; }`.
SHORT_FUNCTION_RE = re.compile(
    r"^(?:static\s+)?(?:inline\s+)?\w+\*?\s+(\w+)\(([^;{}]*)\)\s*\{([^\n]*)\}$",
    re.MULTILINE,
)
MEMBER_RE = re.compile(
    r"^\s*([\w ]+?)\s*(\**)\s*(\w+)((?:\[\w+\])*);\s*/\* (0x[0-9A-F]+) \*/",
    re.MULTILINE,
)
OPERATORS = {
    ast.BitOr: operator.or_,
    ast.BitAnd: operator.and_,
    ast.LShift: operator.lshift,
    ast.RShift: operator.rshift,
    ast.Add: operator.add,
    ast.Sub: operator.sub,
    ast.Mult: operator.mul,
}


class Function(NamedTuple):
    path: str
    parameters: str
    body: str


class Member(NamedTuple):
    offset: int
    type: str
    name: str
    length: int  # elements of an array, 0 for a plain member

    @property
    def is_padding(self) -> bool:
        # Not `padStatus` nor `padPresentTimer`.
        return re.fullmatch(r"pad[0-9A-F]*", self.name) is not None


@cache
def source(name: str) -> str:
    """Return the text of a file of include/ (.h) or src/game/ (.c)."""
    path = (INCLUDE if name.endswith(".h") else GAME) / name
    if not path.is_file():
        raise SystemExit(f"No {path.relative_to(ROOT)}: the names come from it.")
    return path.read_text(encoding="utf-8")


def evaluate(text: str, known: dict[str, int]) -> int | None:
    """Return the value of a constant expression, None when it is not one."""
    text = re.sub(r"\b(0[xX][0-9A-Fa-f]+|\d+)[uUlL]+\b", r"\1", text.strip())
    try:
        tree = ast.parse(text, mode="eval")
    except SyntaxError:
        return None

    def value(node: ast.AST) -> int | None:
        if isinstance(node, ast.Constant) and isinstance(node.value, int):
            return node.value
        if isinstance(node, ast.Name):
            return known.get(node.id)
        if isinstance(node, ast.UnaryOp) and isinstance(
            node.op, (ast.USub, ast.Invert)
        ):
            inner = value(node.operand)
            if inner is None:
                return None
            return -inner if isinstance(node.op, ast.USub) else ~inner
        if isinstance(node, ast.BinOp) and type(node.op) in OPERATORS:
            left, right = value(node.left), value(node.right)
            if left is None or right is None:
                return None
            return OPERATORS[type(node.op)](left, right)
        return None

    return value(tree.body)


@cache
def constants() -> dict[str, int]:
    """Return every numeric define and enumerator of include/ and src/game/."""
    result: dict[str, int] = {}
    for path in [*sorted(INCLUDE.glob("*.h")), *sorted(GAME.glob("*.c"))]:
        text = source(path.name)
        text = COMMENT_RE.sub("", text.replace("\\\n", " "))
        for name, body in DEFINE_RE.findall(text):
            if (number := evaluate(body, result)) is not None:
                result[name] = number
        for body in ENUM_RE.findall(text):
            following = 0
            for item in filter(None, (part.strip() for part in body.split(","))):
                name, _, expression = item.partition("=")
                number = evaluate(expression, result) if expression else following
                if number is None:
                    raise SystemExit(f"include/: cannot read the enumerator '{item}'.")
                result[name.strip()] = number
                following = number + 1
    return result


@cache
def family(pattern: str) -> dict[int, str]:
    """Return value -> name of the constants whose whole name matches."""
    found: dict[int, str] = {}
    for name, number in constants().items():
        if re.fullmatch(pattern, name):
            found.setdefault(number & 0xFFFFFFFF, name)
    if not found:
        raise SystemExit(f"No constant of include/ or src/game/ matches '{pattern}'.")
    return found


@cache
def functions() -> dict[str, Function]:
    """Return the functions the game units define, without their comments."""
    result: dict[str, Function] = {}
    for path in sorted(GAME.glob("*.c")):
        text = COMMENT_RE.sub("", source(path.name))
        for regex in (FUNCTION_RE, SHORT_FUNCTION_RE):
            for name, parameters, body in regex.findall(text):
                result.setdefault(name, Function(path.name, parameters, body))
    return result


def function(name: str) -> Function:
    if name not in functions():
        raise SystemExit(f"No function {name} in src/game/.")
    return functions()[name]


@cache
def initializer(name: str, file: str) -> str:
    """Return what is between the braces of an array's initializer."""
    text = COMMENT_RE.sub("", source(file))
    m = re.search(
        rf"\b{name}(?:\[\w*\])+\)?(?:\([^)]*\))?\s*=\s*\{{(.*?)\}};", text, re.DOTALL
    )
    if m is None:
        raise SystemExit(f"No table {name} in src/game/{file}.")
    return m.group(1)


@cache
def members(struct: str, file: str = "decomp.h") -> list[Member]:
    """Return the members of a struct, by the offsets in its comments."""
    text = source(file)
    end = re.search(rf"^\}} {struct};", text, re.MULTILINE)
    start = text.rfind("\ntypedef struct", 0, end.start()) if end else -1
    if end is None or start < 0:
        raise SystemExit(f"No struct {struct} in include/{file}.")
    result: list[Member] = []
    for type_, stars, name, sizes, offset in MEMBER_RE.findall(
        text[start : end.start()]
    ):
        count = 0
        if sizes:
            count = evaluate(sizes[1:].split("]")[0], constants()) or 0
        result.append(Member(int(offset, 16), type_.split()[-1] + stars, name, count))
    return result


@cache
def opcodes() -> list[tuple[str, int]]:
    """Return (handler, size) of each opcode: s_ScriptOpcodes."""
    rows = re.findall(
        r"\{\s*(\w+),\s*(\d+)\s*\}", initializer("s_ScriptOpcodes", "script.c")
    )
    return [(handler, int(size)) for handler, size in rows]


def opcode_name(opcode: int) -> str:
    return opcodes()[opcode][0].removeprefix("ScriptOp")


@cache
def entity_vars() -> list[str]:
    """Return the member of EntityData of each entity variable: s_EntityVars."""
    return re.findall(r"ENTITY_VAR\(([^)]+)\)", initializer("s_EntityVars", "script.c"))


@cache
def natives() -> list[str]:
    return re.findall(r"\w+", initializer("s_ScriptNatives", "script_native.c"))


@cache
def ride_routines() -> list[str]:
    return re.findall(r"\w+", initializer("s_RideRoutines", "ride.c"))


@cache
def class_names() -> list[str]:
    return re.findall(r'"([^"]*)"', initializer("s_ActorClassNames", "cdd.c"))


def class_name(class_id: int) -> str:
    """Return a class's name, or its number when the game has none for it."""
    names = class_names()
    if 0 <= class_id < len(names) and names[class_id]:
        return names[class_id]
    return f"class_{class_id:02X}"


@cache
def remove_modes() -> list[str]:
    """Return the ENTITY_* of each mode of ScriptOpRemove."""
    return [
        row.strip() for row in initializer("s_ScriptRemoveFlags", "script.c").split(",")
    ]


@cache
def global_words() -> dict[int, str]:
    """Return the member of ScriptGlobalVars at each word that has one."""
    words: dict[int, str] = {}
    for member in members("ScriptGlobalVars"):
        if member.is_padding:
            continue
        if member.type == "BgLayer":
            layer = members("BgLayer")
            size = max(m.offset + 4 * max(m.length // 4, 1) for m in layer)
            for i in range(member.length):
                for part in layer:
                    if not part.is_padding:
                        offset = member.offset + i * size + part.offset
                        words[offset // 4] = f"{member.name}[{i}].{part.name}"
        else:
            words[member.offset // 4] = member.name
    return words


@cache
def record_scripts() -> dict[int, str]:
    """Return the offsets of a VcibRecord that start a script, and their names.

    The first, scriptEntry, is the main thread's; the others are the events'.
    """
    found = {m.offset: m.name for m in members("VcibRecord") if "cript" in m.name}
    if 0 not in found or len(found) < 2:
        raise SystemExit("include/decomp.h: VcibRecord has no script offsets.")
    return {k: "main" if k == 0 else v.removesuffix("Script") for k, v in found.items()}


@cache
def level_blocks() -> dict[int, list[int]]:
    """Return the W9.CDD blocks each level can load, with every language's.

    The numbers are those of the American and European discs.
    """
    languages: dict[int, list[int]] = {}
    for part in function("LevelLoad").body.split("level->blocks[i] ==")[1:]:
        copies = [int(n) for n in re.findall(r"offsets, (\d+)\)", part)]
        if copies:
            languages[int(part.split(")")[0])] = copies
    rows = re.findall(r"\{\{([-\d, \n]+)\}", initializer("s_LevelTable", "level.c"))
    if not languages or not rows:
        raise SystemExit("src/game/level.c: cannot read the blocks of the levels.")
    result: dict[int, list[int]] = {}
    for level, row in enumerate(rows):
        blocks = [int(n) for n in row.split(",") if int(n)]
        if blocks:
            result[level] = [n for b in blocks for n in languages.get(b, [b])]
    return result


def switch_cases(body: str, variable: str) -> dict[int, tuple[str, str]]:
    """Return the cases of `switch (variable ...)`: value -> (label, code)."""
    found: dict[int, tuple[str, str]] = {}
    for m in re.finditer(r"\bswitch \(", body):
        # The expression, to its closing parenthesis, then the block.
        end = closing(body, m.end() - 1, "()")
        if not re.search(rf"\b{re.escape(variable)}\b", body[m.end() : end]):
            continue
        block = body[end + 1 : closing(body, body.index("{", end), "{}")]
        while nested := re.search(r"\bswitch \(", block):
            stop = closing(block, block.index("{", nested.start()), "{}")
            block = block[: nested.start()] + block[stop + 1 :]
        parts = re.split(r"\bcase ([^:]+):", block)
        for label, code in zip(parts[1::2], parts[2::2]):
            number = evaluate(label, constants())
            if number is not None:
                found[number] = (label.strip(), code)
    return found


def closing(text: str, start: int, pair: str) -> int:
    """Return the index of the bracket that closes the one at `start`."""
    depth = 0
    for i in range(start, len(text)):
        depth += (text[i] == pair[0]) - (text[i] == pair[1])
        if depth == 0:
            return i
    raise SystemExit(f"Unbalanced '{pair}' in the C that was being read.")


@cache
def tests(name: str, variable: str) -> dict[int, str]:
    """Return the constants a function compares a variable with: value -> name.

    Those of its `switch` and of `variable == NAME`. A `case` without a name
    (the fields of ScriptOpSetSpriteParam) gives the member it writes or reads.
    """
    body = function(name).body
    found: dict[int, str] = {}
    for number, (label, code) in switch_cases(body, variable).items():
        if not label.lstrip("-").isdigit():
            found[number] = label
        elif (m := re.search(r"([\w.>\[\]-]+) = (?:FIXED\()?value\b", code)) or (
            m := re.search(r"\bvalue = ([\w.>\[\]-]+)", code)
        ):
            found[number] = m.group(1).split("->", 1)[-1]
    for label in re.findall(
        rf"(?<![.>\w]){re.escape(variable)} [!=]= ([A-Z]\w+)", body
    ):
        if label in constants():
            found.setdefault(constants()[label], label)
    return found


@cache
def flag_bits(name: str, variable: str) -> dict[int, str]:
    """Return the constants a function masks a variable with: bit -> name."""
    body = function(name).body
    found: dict[int, str] = {}
    for label in re.findall(rf"(?<![.>\w]){re.escape(variable)} & ([A-Z]\w+)", body):
        if label in constants():
            found.setdefault(constants()[label], label)
    return found


@cache
def registers_used(name: str) -> tuple[int, ...]:
    """Return the registers a native names: `ctx->regs[n]`."""
    return tuple(
        sorted({int(n) for n in re.findall(r"ctx->regs\[(\d+)\]", function(name).body)})
    )


WRITE_RE = re.compile(
    r"ctx->regs\[((?:[^\[\]]|\[\w+\])+)\] (?:[-+*/%&|^]|<<|>>)?= |&ctx->regs\[(\w+)\]"
)


@cache
def registers_written(name: str) -> tuple[str, ...]:
    """Return the register numbers a function stores to, as the C writes them.

    With those of the functions it hands its `ctx` to.
    """
    found: set[str] = set()
    todo, seen = [name], set()
    while todo:
        current = todo.pop()
        body = functions()[current].body if current in functions() else ""
        found.update(a or b for a, b in WRITE_RE.findall(body))
        for callee in re.findall(r"\b(\w+)\(ctx\b", body):
            if callee not in seen and callee != current:
                seen.add(callee)
                todo.append(callee)
    return tuple(sorted(found))
