#!/usr/bin/env python3
"""Write the bytecode scripts of W9.CDD as text, with the names of the C.

docs/SCRIPTS.md describes the bytecode and the listings.

Commands:
    list          the classes, with their blocks and their distinct copies
    class NAME    one class on the standard output; `--block N` picks the
                  copy that block loads
    all           every class, a file each, in `--output` (build/scripts,
                  which git ignores: the text is game data)
    find          the instructions with an opcode (`--op`), an entity variable
                  (`--var`), a global (`--global`) or a native (`--native`),
                  by name or number, or with a value (`--value`); two or more
                  must hold together, and `--context N` adds the lines around
    check         the tests below; the exit status is 1 if one fails

The names come from src/game/ and include/ at each run (script_names.py), the
operands from script_operands.py and what is code from script_walk.py.

`check` tests that every walk stays in code and reads no text as code, that no
instruction is inside what another one points to, that the operands are what
each handler reads and that the bytes of the written lines give each VC_A back.
`--lengths REFS.PY` also compares the opcode lengths with those of
Wild9-Map-Exporter's src/w9map/audio/refs.py.
"""

from __future__ import annotations

import argparse
import ast
import re
import struct
import sys
from collections import Counter, defaultdict
from collections.abc import Iterable, Iterator
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
from typing import NamedTuple

import script_names as names
import script_operands as ops
from layout import ROOT
from script_walk import (
    END_MARK,
    EVENT,
    MAIN,
    NO_OFFSET,
    OWN,
    REGISTERS,
    SPRITE,
    Instruction,
    Value,
    Walk,
)

OUTPUT = ROOT / "build" / "scripts"

CHUNK_HEADER = 12
RECORD_SIZE = 0x48  # VcibRecord
SOUND_BANK_HEADER = 0xC  # SoundBank up to `sounds`
SOUND_SIZE = 0x30  # Sound: `id` first, `name` last
SOUND_NAME = 0x1C
EMITTER_SIZE = 0x198  # ParticleEmitter
EMITTER_PARAMS = 32
SEGMENT_SIZE = 0x1C  # FreefallSegment

BYTES = r"[0-9A-F]{2}(?:\*\d+)?(?: [0-9A-F]{2}(?:\*\d+)?)*"
LINE_RE = re.compile(rf"^  ([0-9A-F]{{4}})  .* ; (?:({BYTES})|\[({BYTES})\]\*(\d+))$")
TEXT_RE = re.compile(rb"[A-Z !?.,']{7,}")


class Chunk(NamedTuple):
    tag: str
    records: int
    payload: bytes


class Script(NamedTuple):
    """A class of a block, with its VC_A and its VcibRecords."""

    block: int
    class_id: int
    code: bytes
    records: bytes


class Archive:
    """W9.CDD, by the block offsets of W9.IDX."""

    def __init__(self, cdd: Path, idx: Path):
        for path in (cdd, idx):
            if not path.is_file():
                raise SystemExit(f"No {path}.")
        index = idx.read_bytes()
        self.data = cdd.read_bytes()
        self.count = int.from_bytes(index[:4], "little")
        if not 0 < self.count < len(index) // 4 - 1:
            raise SystemExit(f"{idx}: not a W9.IDX.")
        self.offsets = struct.unpack_from(f"<{self.count + 1}I", index, 4)
        if self.offsets[-1] != len(self.data):
            raise SystemExit(f"{idx}: its offsets are not those of {cdd}.")

    def chunks(self, block: int) -> list[Chunk]:
        """Return the chunks of a block; none for one that is not made of them."""
        found: list[Chunk] = []
        position, end = self.offsets[block - 1], self.offsets[block]
        while position + CHUNK_HEADER <= end:
            tag, count, size = struct.unpack_from("<III", self.data, position)
            name = tag.to_bytes(4, "big").decode("latin-1")
            if name == "EXIT":
                return found
            if not re.fullmatch(r"[A-Z0-9_]{4}", name) or size < CHUNK_HEADER:
                break
            payload = self.data[position + CHUNK_HEADER : position + size]
            found.append(Chunk(name, count & 0xFFFF, payload))
            position += size
        return []

    def scripts(self) -> list[Script]:
        """Return the scripts of every block. A class starts at its ENT2."""
        found: list[Script] = []
        for block in range(1, self.count + 1):
            class_id, code = -1, b""
            for chunk in self.chunks(block):
                if chunk.tag == "ENT2":
                    class_id, code = int.from_bytes(chunk.payload[2:4], "little"), b""
                elif chunk.tag == "VC_A":
                    code = chunk.payload
                elif chunk.tag == "VCIB" and code:
                    records = chunk.payload[: chunk.records * RECORD_SIZE]
                    found.append(Script(block, class_id, code, records))
        return found

    def levels(self) -> dict[int, list[int]]:
        """Return the levels that load each block.

        Empty for a disc whose blocks s_LevelTable does not number.
        """
        table = names.level_blocks()
        if max(max(blocks) for blocks in table.values()) != self.count:
            return {}
        found: dict[int, list[int]] = defaultdict(list)
        for level, blocks in table.items():
            for block in blocks:
                found[block].append(level)
        return found

    def samples(self) -> dict[int, dict[int, str]]:
        """Return the name of each sound in the bank of each level."""
        found: dict[int, dict[int, str]] = defaultdict(dict)
        levels = self.levels()
        for block in levels:
            for chunk in self.chunks(block):
                if chunk.tag != "SNBH":
                    continue
                count = int.from_bytes(chunk.payload[4:8], "little")
                for i in range(count):
                    at = SOUND_BANK_HEADER + i * SOUND_SIZE
                    sound = chunk.payload[at : at + SOUND_SIZE]
                    name = sound[SOUND_NAME:].split(b"\0")[0].decode("latin-1")
                    for level in levels[block]:
                        found[level].setdefault(
                            int.from_bytes(sound[:2], "little"), name
                        )
        return found


class Entry(NamedTuple):
    address: int
    name: str  # main, or the event's
    variant: int

    @property
    def thread(self) -> str:
        return MAIN if self.name == "main" else EVENT


class Copy(NamedTuple):
    """The equal copies of a class: one VC_A, in these blocks."""

    class_id: int
    code: bytes
    blocks: tuple[int, ...]
    records: tuple[bytes, ...]  # of each block

    def entries(self) -> list[Entry]:
        found: dict[Entry, None] = {}
        for records in self.records:
            for variant in range(len(records) // RECORD_SIZE):
                for offset, name in names.record_scripts().items():
                    at = variant * RECORD_SIZE + offset
                    address = int.from_bytes(records[at : at + 2], "little")
                    if address != (NO_OFFSET if name == "main" else 0):
                        found[Entry(address, name, variant)] = None
        return list(found)


def copies(scripts: Iterable[Script]) -> list[Copy]:
    groups: dict[tuple[int, bytes], list[Script]] = defaultdict(list)
    for script in scripts:
        groups[script.class_id, script.code].append(script)
    return [
        Copy(*key, tuple(s.block for s in group), tuple(s.records for s in group))
        for key, group in sorted(
            groups.items(), key=lambda item: (item[0][0], item[1][0].block)
        )
    ]


def walk(copy: Copy) -> Walk:
    return Walk(copy.code, {(entry.address, entry.thread) for entry in copy.entries()})


def walk_all(found: list[Copy]) -> list[Walk]:
    if len(found) < 8:
        return [walk(copy) for copy in found]
    with ProcessPoolExecutor() as pool:
        return list(pool.map(walk, found, chunksize=4))


class Term(NamedTuple):
    """An operand as written, with what `find` looks for."""

    text: str
    kind: str
    value: int


class Line(NamedTuple):
    text: str
    address: int = -1  # -1: a comment, with no bytes
    data: bytes = b""
    opcode: int = -1
    terms: tuple[Term, ...] = ()

    def __str__(self) -> str:
        if self.address < 0:
            return self.text
        return f"  {self.address:04X}  {self.text:<60} ; {hex_bytes(self.data)}"


class Datum(NamedTuple):
    """What an instruction points to."""

    address: int
    kind: str  # emitter, text, bytes, table, list or segment
    end: int


def hex_bytes(data: bytes) -> str:
    """Write bytes in hex.

    Eight or more equal ones are `00*8`, and equal emitter parameters `[...]*2`.
    """
    if len(data) > 12 and data == data[:12] * (len(data) // 12) and any(data):
        return f"[{hex_bytes(data[:12])}]*{len(data) // 12}"
    parts: list[str] = []
    for m in re.finditer(rb"(.)\1*", data, re.DOTALL):
        run = len(m.group())
        parts += [f"{m[1][0]:02X}*{run}"] if run >= 8 else [f"{m[1][0]:02X}"] * run
    return " ".join(parts)


def number(value: int) -> str:
    if abs(value) < 256:
        return str(value)
    return f"{value} ({'-' if value < 0 else ''}0x{abs(value):X})"


def printable(char: int) -> bool:
    """Whether a byte is a character of the game's texts, which are Latin-1."""
    return 0x20 <= char < 0x7F or char >= 0xA0


def mask_text(value: int, keep: bool = False) -> str:
    """Write a mask in hex; one that an `and` keeps, as what it clears."""
    clear = ~value & 0xFFFFFFFF
    if keep and clear.bit_count() < 16:
        return f"~0x{clear:X}"
    return f"0x{value & 0xFFFFFFFF:X}"


def quoted(data: bytes, text: bool = True) -> str:
    """Write bytes as a string, what is not printable as `.`.

    Those that are not known to be text, only with their ASCII characters.
    """
    shown = (printable(c) and (text or c < 0x7F) for c in data)
    return '"' + "".join(chr(c) if ok else "." for c, ok in zip(data, shown)) + '"'


def ranges(values: Iterable[int]) -> str:
    """Write numbers as `0-3, 7`."""
    parts: list[list[int]] = []
    for value in sorted(set(values)):
        if parts and value == parts[-1][1] + 1:
            parts[-1][1] = value
        else:
            parts.append([value, value])
    return ", ".join(str(a) if a == b else f"{a}-{b}" for a, b in parts)


def bit_names(value: int, pattern: str) -> str:
    """Write a mask with the names of its bits; what has none, in hex."""
    left = value & 0xFFFFFFFF
    found: list[str] = []
    for bits, name in sorted(names.family(pattern).items()):
        if bits and left & bits == bits:
            found.append(name)
            left &= ~bits
    if left or not found:
        found.append(f"0x{left:X}")
    return " | ".join(found)


def register(index: int) -> str:
    if 0 <= index < REGISTERS:
        return f"r{index}"
    # Past the registers a handler reads the rest of the thread.
    offset = 8 + index * 4
    for member in names.members("ScriptCtx"):
        if member.offset == offset and index >= REGISTERS:
            return f"r{index} (ScriptCtx.{member.name})"
    return f"r{index} (outside ScriptCtx)"


class Listing:
    """The text of one copy of a class."""

    def __init__(self, copy: Copy, walk: Walk, samples: list[dict[int, str]]):
        self.copy = copy
        self.walk = walk
        self.samples = samples
        self.name = names.class_name(copy.class_id)
        self.code = copy.code
        self.context: dict[int, tuple[list[Value], int, int]] = {}
        for (address, _), state in sorted(walk.states.items()):
            regs, entity, drawn = self.context.get(address, (list(state.regs), 0, 0))
            regs = [
                None if a is None or b is None else a | b
                for a, b in zip(regs, state.regs)
            ]
            self.context[address] = (regs, entity | state.entity, drawn | state.drawn)
        # cited: address of what is pointed to -> the instructions that do.
        # pointers: address of a RegSetImm -> what its value points to.
        self.cited: dict[int, set[int]] = defaultdict(set)
        self.pointers: dict[int, set[int]] = defaultdict(set)
        self.data: dict[int, Datum] = {}
        self.find_data()
        self.reached = self.find_reach()

    def find_data(self) -> None:
        for address, ins in self.walk.instructions.items():
            regs = self.context[address][0]
            value = ins.named()
            if ins.opcode == 0x6D and value["src"] < REGISTERS:
                self.cite(address, regs[value["src"]], "bytes")
            elif ins.opcode in (ops.CALL_NATIVE, ops.CALL_RIDE):
                if "emitter" in value:
                    self.add(address, value["emitter"], "emitter")
                for index, kind in native_registers(ins).items():
                    if kind in (ops.TEXT, ops.TABLE):
                        self.cite(address, regs[index], kind)

    def cite(self, address: int, value: Value, kind: str) -> None:
        for constant in value or ():
            if not constant.is_return and self.add(address, constant.value, kind):
                self.pointers[constant.site].add(constant.value)

    def add(self, source: int, address: int, kind: str) -> bool:
        """Note what is at an offset, with what it points to in turn."""
        end = len(self.code) - len(END_MARK)
        if not 0 <= address < end:
            return False
        self.cited[address].add(source)
        if address in self.data:
            return True
        size = 1
        if kind == "emitter":
            size = EMITTER_SIZE
        elif kind in ("text", "bytes"):
            # Bytes read one at a time are a string when they end as one.
            stop = self.code.find(b"\0", address, end)
            string = self.code[address:stop] if stop >= 0 else b""
            if kind == "text" or (stop >= 0 and all(map(printable, string))):
                kind, size = "text", len(string) + 1
        elif kind in ("table", "list"):
            size = 4
            while any(self.code[address + size - 4 : address + size]):
                size += 4
        elif kind == "segment":
            size = SEGMENT_SIZE
        if address + size > end:
            return False
        self.data[address] = Datum(address, kind, address + size)
        words = (
            struct.unpack_from(f"<{size // 4}i", self.code, address)
            if size >= 4
            else ()
        )
        if kind in ("table", "list"):
            for word in words[:-1]:
                self.add(address, word, "list" if kind == "table" else "segment")
        elif kind == "emitter":
            mode = words[EMITTER_PARAMS * 3] & names.constants()["EMITTER_ARG_MODE"]
            if mode == names.constants()["EMITTER_ARG_EMITTER"]:
                self.add(address, address + words[-1], "emitter")
        return True

    def find_reach(self) -> dict[int, str]:
        """Say which threads and events run each instruction, by variant."""
        who: dict[int, dict[str, set[int]]] = defaultdict(lambda: defaultdict(set))
        walks: dict[tuple[int, str], set[tuple[int, str]]] = {}
        for entry in self.copy.entries():
            key = (entry.address, entry.thread)
            if key not in walks:
                walks[key] = self.walk.reach(*key)
            for address, thread in walks[key]:
                name = (
                    entry.name
                    if thread in (MAIN, EVENT) and thread == entry.thread
                    else thread
                )
                who[address][name].add(entry.variant)
        return {
            address: ", ".join(
                f"{name} {ranges(v)}" for name, v in sorted(found.items())
            )
            for address, found in who.items()
        }

    def label(self, address: int) -> str:
        if address in self.data:
            return f"D{address:04X}"
        return f"L{address:04X}"

    def pointer(self, address: int) -> str:
        """Write an offset of what is not code, with the start of a string."""
        if address not in self.data:
            return f"0x{address:X}"
        datum = self.data[address]
        text = self.code[address : datum.end - 1]
        if datum.kind != "text":
            return self.label(address)
        return f"{self.label(address)} {quoted(text[:24])}{'...' if len(text) > 24 else ''}"

    def sound(self, value: int) -> str:
        index = value & names.constants()["SOUND_INDEX_MASK"]
        found = dict.fromkeys(bank[index] for bank in self.samples if index in bank)
        return f"sound {value}" + (f" '{'|'.join(found)}'" if found else "")

    def state_name(self, value: int, own: bool) -> str:
        pattern = ops.CLASS_STATES.get(self.name) if own else None
        known = names.family(pattern).get(value) if pattern else None
        return known or number(value)

    def variable(self, index: int, class_name: str) -> str:
        """Write an entity variable, unk160 with the index its class gives it."""
        table = names.entity_vars()
        if index >= len(table):
            return f"variable {index} (past s_EntityVars)"
        if index in ops.VAR_WORDS and class_name in ops.CLASS_WORDS:
            word = names.family(ops.CLASS_WORDS[class_name]).get(
                index - ops.VAR_WORDS[0]
            )
            if word:
                return table[index].split("[")[0] + f"[{word}]"
        return table[index]

    def member_value(
        self, value: int, known: tuple[str, int] | None, mask: bool, keep: bool
    ) -> str:
        """Write a value as what the variable or global beside it holds.

        `mask`: the instruction uses its bits; `keep`: as an `and`.
        """
        if known is None or (mask and not known[1]):
            return mask_text(value, keep) if mask else number(value)
        kind, width = known
        if not width:
            return self.value_text(kind, value)
        bits = (1 << width) - 1
        clear = ~value & bits
        # An `and` that clears a few bits reads better as those.
        if keep and clear.bit_count() < width // 2:
            return f"~({bit_names(clear, kind)})" if clear else "~0"
        return bit_names(value & bits if value >> width in (0, -1) else value, kind)

    def constant(self, value: int, pattern: str) -> str:
        return names.family(pattern).get(value & 0xFFFFFFFF) or number(value)

    def value_text(self, kind: str, value: int) -> str:
        """Write a value that needs nothing else to be read."""
        if kind == ops.NUMBER:
            return number(value)
        if kind == ops.SELECT:
            return self.constant(value, r"SELECT_\w+")
        if kind == ops.GLOBAL:
            word = names.global_words().get(value)
            return f"vars.{word}" if word else f"words[0x{value:X}]"
        if kind == ops.CLASS:
            if value < 0:
                return "any class"
            known = value < len(names.class_names()) and names.class_names()[value]
            return f"class {known or number(value)}"
        if kind == ops.LIST:
            if value < 0:
                return "any list"
            return names.family(r"LIST_\w+").get(value) or f"list {value}"
        if kind == ops.SOUND:
            return self.sound(value)
        if kind == ops.SHEET:
            return names.family(r"SHEET_\w+").get(value) or f"sheet {value}"
        if kind in (ops.NATIVE, ops.RIDE):
            table = names.natives() if kind == ops.NATIVE else names.ride_routines()
            known = value < len(table) and table[value]
            return known or f"{kind} {value} (past the table)"
        if kind in (ops.DATA, ops.TEXT, ops.TABLE):
            return self.pointer(value)
        if kind == ops.REMOVE:
            modes = names.remove_modes()
            known = 0 <= value < len(modes) and modes[value]
            return known or f"mode {value} (past s_ScriptRemoveFlags)"
        return self.constant(value, kind)

    def write(
        self, ins: Instruction, operand: ops.Operand, value: int, values: ops.Values
    ) -> Term:
        """Write one operand; `values` has them all by name."""
        kind = operand.pick(values) if operand.pick else operand.kind
        named = f"{operand.name}=" if operand.name else ""
        if operand.reg and value & operand.reg:
            index = value & (operand.reg - 1)
            text = named + register(index) if kind == ops.NUMBER else register(index)
            return Term(text, ops.REG, index)
        low, over = value, []
        if operand.low:
            low = value & operand.low
            flags = ops.operand_flags(ins.opcode, operand)
            above = value & ~operand.low & 0xFF
            over = [flags[bit] for bit in sorted(flags) if above & bit]
            if above & ~sum(flags):
                over.append(f"0x{above & ~sum(flags):X}")
        if kind == ops.UNUSED:
            text = f"{named}{low} (unused)" if low else ""
        else:
            text = self.operand_text(ins, operand, kind, low, values, named)
        return Term(" | ".join(filter(None, [text, *over])), kind, low)

    def operand_text(
        self,
        ins: Instruction,
        operand: ops.Operand,
        kind: str,
        value: int,
        values: ops.Values,
        named: str,
    ) -> str:
        """Write an operand without its flags, by the ones beside it."""
        op = ins.opcode
        own = self.context[ins.address][1] == OWN and values.get("which", 0) == 0
        if kind in (ops.TEST, ops.REG, ops.REMOVE) and (
            test := ops.operand_tests(op, operand).get(value)
        ):
            return test
        if op in ops.MASKS and operand.name in ("value", "mask"):
            return named + mask_text(value, ops.MASKS[op])
        if kind in (ops.TEST, ops.NUMBER):
            return named + number(value)
        if kind == ops.SIGNED:
            return named + number(value - 0x10000 if value >> 15 else value)
        if kind == ops.REG:
            # -1 is no register in the handlers that take a signed one.
            return f"{named}-1" if value < 0 else register(value)
        if kind == ops.VAR:
            player = values.get("which") == names.constants()["SELECT_PLAYER"]
            of = self.name if own else ops.PLAYER_CLASS if player else ""
            return self.variable(value, of)
        if kind == ops.CODE:
            return self.target(ins, value)
        if kind == ops.STATE:
            return self.state_name(value, own and values["op"] < 3)
        if kind == ops.BY_VAR:
            known = ops.VAR_VALUES.get(values["field"])
            if known and known[0] == ops.STATE:
                return named + self.state_name(value, own)
            keep = op == 0x50 and values["op"] == names.constants()["SCRIPT_BIT_AND"]
            return named + self.member_value(value, known, op in (0x50, 0x53), keep)
        if kind == ops.BY_GLOBAL:
            # The word is only known when no register gives it.
            fixed = not values.get("indirect") and (op != 0x59 or values["op"] == 1)
            known = ops.GLOBAL_VALUES.get(values["index"]) if fixed else None
            return named + self.member_value(value, known, op == 0xA7, False)
        if kind in ops.BIT_FAMILIES:
            return bit_names(value, kind) if value else f"{named}0"
        return self.value_text(kind, value)

    def target(self, ins: Instruction, offset: int) -> str:
        if offset == NO_OFFSET:
            return "none"
        if ins.opcode == 0x46 and self.context[ins.address][1] != OWN:
            # The thread is another entity's, and so is the VC_A of the offset.
            return f"0x{offset:04X} in the script of that entity"
        return self.label(offset)

    def terms(self, ins: Instruction) -> tuple[Term, ...]:
        operands = ins.operands
        if ins.opcode == 0x05 and self.context[ins.address][2] == SPRITE:
            operands = ops.SPRITE_ANIM
        values = {o.name: v for o, v in zip(operands, ins.values)}
        found = [self.write(ins, o, v, values) for o, v in zip(operands, ins.values)]
        if ins.opcode == ops.STRING:
            text = self.code[ins.address + 1 : ins.address + ins.size - 1]
            found.append(Term(quoted(text), ops.TEXT, 0))
        if ins.opcode in (0x4C, 0x5C) and ins.address in self.pointers:
            for address in sorted(self.pointers[ins.address]):
                found.append(Term(self.pointer(address), ops.DATA, address))
        if ins.opcode in (ops.CALL_NATIVE, ops.CALL_RIDE):
            found += self.native_terms(ins)
        return tuple(term for term in found if term.text)

    def native_terms(self, ins: Instruction) -> Iterator[Term]:
        """Write the registers a native reads that are known at the call."""
        regs = self.context[ins.address][0]
        for index, kind in native_registers(ins, regs[4]).items():
            value = regs[index]
            if not value or any(c.is_return for c in value) or len(value) > 6:
                continue
            texts: list[str] = []
            for constant in sorted(value):
                if kind == ops.EMIT_FIELDS:
                    text = self.constant(constant.value & 0xFF, kind)
                    if part := constant.value >> 24:
                        text += "." + ("base", "range", "step")[min(part, 2)]
                else:
                    text = self.value_text(kind, constant.value)
                texts.append(text if constant.exact else f"{text} + ?")
            yield Term(
                f"r{index}={' or '.join(dict.fromkeys(texts))}",
                kind,
                min(value).value,
            )

    def lines(self) -> list[Line]:
        """Return the listing: every byte of the VC_A once, in order."""
        found = list(self.header())
        labels = self.labels()
        ends = len(self.code) - len(END_MARK)
        address, reached = 0, ""
        starts = sorted({*self.walk.instructions, *self.data})
        position = 0
        while address < ends:
            while position < len(starts) and starts[position] < address:
                position += 1
            following = starts[position] if position < len(starts) else ends
            if address in self.walk.instructions:
                ins = self.walk.instructions[address]
                if address in labels:
                    found.append(Line(f"L{address:04X}:{labels[address]}"))
                if self.reached.get(address, "") != reached:
                    reached = self.reached.get(address, "")
                    found.append(Line(f"    ; run by {reached}"))
                if address in self.data:
                    sources = ", ".join(f"{a:04X}" for a in sorted(self.cited[address]))
                    found.append(
                        Line(
                            f"    ; also read as {self.data[address].kind} by {sources}"
                        )
                    )
                size = ins.size
                for start in range(address + 1, address + size):
                    if start in self.walk.instructions:
                        found.append(self.overlap(self.walk.instructions[start]))
                    if start in self.data:
                        found.append(
                            Line(
                                f"    ; {start:04X} is also read as {self.data[start].kind}"
                            )
                        )
                terms = self.terms(ins)
                text = f"{names.opcode_name(ins.opcode):<24} {', '.join(t.text for t in terms)}"
                data = self.code[address : address + size]
                found.append(Line(text.rstrip(), address, data, ins.opcode, terms))
                address += size
                reached = reached if address in self.walk.instructions else ""
            elif address in self.data:
                stop = min(
                    [
                        self.data[address].end,
                        *(
                            a
                            for a in self.walk.instructions
                            if address < a < self.data[address].end
                        ),
                    ]
                )
                stop = min([stop, *(a for a in self.data if address < a < stop)])
                found += self.datum(self.data[address], stop)
                address = stop
            else:
                found += self.unreferenced(address, min(following, ends))
                address = min(following, ends)
        found.append(Line("the end mark", ends, self.code[ends:]))
        return found

    def overlap(self, ins: Instruction) -> Line:
        text = ", ".join(t.text for t in self.terms(ins))
        name = names.opcode_name(ins.opcode)
        return Line(
            f"    ; {ins.address:04X} also runs, inside the next one: {name} {text}"
        )

    def header(self) -> Iterator[Line]:
        yield Line(f"; {self.name}, class 0x{self.copy.class_id:02X}")
        yield Line(f"; blocks {ranges(self.copy.blocks)}, {len(self.code)} bytes")
        groups: dict[bytes, list[int]] = defaultdict(list)
        for block, records in zip(self.copy.blocks, self.copy.records):
            groups[records].append(block)
        for records, blocks in groups.items():
            if len(groups) > 1:
                yield Line(f"; in blocks {ranges(blocks)}:")
            for variant in range(len(records) // RECORD_SIZE):
                record = records[variant * RECORD_SIZE :][:RECORD_SIZE]
                yield Line(f"; variant {variant}: {self.record(record)}")

    def record(self, record: bytes) -> str:
        """Write a VcibRecord: its scripts, then the other members not 0."""
        scripts = names.record_scripts()
        first: list[str] = []
        rest: list[str] = []
        for member in names.members("VcibRecord"):
            if member.is_padding:
                continue
            size = ops.SIZES[member.type]
            raw = record[member.offset : member.offset + size]
            value = int.from_bytes(raw, "little", signed=member.type[0] == "s")
            if member.offset in scripts:
                if value != (NO_OFFSET if member.offset == 0 else 0):
                    first.append(f"{scripts[member.offset]} {self.label(value)}")
            elif member.name == "list":
                rest.append(self.value_text(ops.LIST, value))
            elif member.name == "grabFlags" and value:
                rest.append(f"grabFlags {bit_names(value, 'GRAB_.*')}")
            elif value:
                rest.append(f"{member.name} {number(value)}")
        return "; ".join([", ".join(first) or "no script", ", ".join(rest)])

    def labels(self) -> dict[int, str]:
        """Return what goes after each label: who enters it and from where."""
        found: dict[int, dict[str, set[int]]] = defaultdict(lambda: defaultdict(set))
        for entry in self.copy.entries():
            found[entry.address][entry.name].add(entry.variant)
        sources: dict[int, dict[str, set[int]]] = defaultdict(lambda: defaultdict(set))
        verbs = {"jump": "goto", "call": "gosub", "start": "started", "loop": "loop"}
        for (address, _), edges in self.walk.edges.items():
            for edge in edges:
                if edge.kind in verbs:
                    sources[edge.address][verbs[edge.kind]].add(address)
        result: dict[int, str] = {}
        for address in {*found, *sources}:
            parts = [
                f"{name} of variant {ranges(v)}" for name, v in found[address].items()
            ]
            for verb, at in sorted(sources[address].items()):
                shown = ", ".join(f"{a:04X}" for a in sorted(at)[:8])
                parts.append(
                    f"{verb} from {shown}{f' and {len(at) - 8} more' if len(at) > 8 else ''}"
                )
            result[address] = "  ; " + "; ".join(parts)
        return result

    def datum(self, datum: Datum, stop: int) -> Iterator[Line]:
        address = datum.address
        sources = sorted(self.cited[address])
        shown = ", ".join(f"{a:04X}" for a in sources[:8])
        more = f" and {len(sources) - 8} more" if len(sources) > 8 else ""
        kinds = {
            "emitter": "ParticleEmitter",
            "text": "text",
            "bytes": "bytes read one at a time",
            "table": "table of segment lists",
            "list": "list of segments",
            "segment": "FreefallSegment",
        }
        yield Line(f"D{address:04X}:  ; {kinds[datum.kind]}, from {shown}{more}")
        data = self.code[address:stop]
        if stop < datum.end:
            yield Line(
                f"    ; {datum.end - stop} of its {datum.end - address} bytes are also what follows"
            )
            yield from self.raw(address, stop)
        elif datum.kind == "emitter":
            yield from self.emitter(address, data)
        elif datum.kind == "text":
            yield Line(quoted(data[:-1]), address, data)
        elif datum.kind == "segment":
            members = names.members("FreefallSegment", "ride.h")
            fields = zip(members, struct.unpack(f"<{len(members)}h", data))
            text = ", ".join(f"{m.name}={v}" for m, v in fields if v)
            yield Line(text, address, data)
        elif datum.kind in ("table", "list"):
            words = struct.unpack(f"<{len(data) // 4}i", data)
            for i, word in enumerate(words):
                text = self.label(word) if word else "end"
                yield Line(text, address + i * 4, data[i * 4 : i * 4 + 4])
        else:
            yield from self.raw(address, stop)

    def emitter(self, address: int, data: bytes) -> Iterator[Line]:
        members = {
            m.name: m
            for m in names.members("ParticleEmitter", "script_native.h")
            if m.offset >= EMITTER_PARAMS * 12
        }
        value = {
            name: int.from_bytes(
                data[m.offset : m.offset + ops.SIZES[m.type]],
                "little",
                signed=m.type[0] == "s",
            )
            for name, m in members.items()
            if m.type in ops.SIZES
        }
        yield from self.emitter_params(address, data, value["enable"], value["random"])
        updates = re.findall(
            r"\w+", names.initializer("s_ParticleUpdates", "script_native.c")
        )
        for name, member in members.items():
            size = ops.SIZES[member.type] * max(member.length, 1)
            raw = data[member.offset : member.offset + size]
            if member.is_padding:
                text = "padding"
            elif name == "flags":
                mode = value[name] & names.constants()["EMITTER_ARG_MODE"]
                kept = value[name] & ~names.constants()["EMITTER_ARG_MODE"]
                parts = (
                    [bit_names(kept, r"PARTICLE_(?!CMD_|PRIORITY|RESERVE)\w+")]
                    if kept
                    else []
                )
                parts += (
                    [self.constant(mode, r"EMITTER_ARG_(?!MODE)\w+")] if mode else []
                )
                text = f"{name}={' | '.join(parts) or 0}"
            elif name == "anim":
                text = f"{name}={self.value_text(ops.SHEET, value[name])}"
            elif name == "update":
                known = 0 <= value[name] < len(updates)
                text = f"{name}={updates[value[name]] if known else value[name]}"
            elif name == "spriteFlags":
                text = f"{name}=" + (
                    bit_names(value[name], ops.SPRITE_FLAGS) if value[name] else "0"
                )
            elif name in ("enable", "random"):
                text = f"{name}=0x{value[name] & 0xFFFFFFFF:08X}"
            elif (
                name == "arg"
                and address + value[name] in self.data
                and address in self.cited[address + value[name]]
            ):
                text = f"{name}={self.label(address + value[name])}, {number(value[name])} from here"
            else:
                text = f"{name}={number(value[name])}"
            yield Line(text, address + member.offset, raw)

    def shared(self) -> list[int]:
        """Return the instructions inside what another one points to."""
        return [
            address
            for address in sorted(self.walk.instructions)
            if any(datum.address <= address < datum.end for datum in self.data.values())
        ]

    def sizes(self) -> Counter[str]:
        """Return how many bytes are code and how many each kind of data."""
        kinds: Counter[str] = Counter()
        covered = bytearray(len(self.code))
        for ins in self.walk.instructions.values():
            covered[ins.address : ins.address + ins.size] = b"\1" * ins.size
        kinds["code"] = sum(covered)
        for datum in sorted(self.data.values()):
            new = covered[datum.address : datum.end].count(0)
            kinds[datum.kind] += new
            covered[datum.address : datum.end] = b"\1" * (datum.end - datum.address)
        kinds["end mark"] = len(END_MARK)
        kinds["unreferenced"] = covered.count(0) - len(END_MARK)
        return kinds

    def emitter_params(
        self, address: int, data: bytes, enable: int, random: int
    ) -> Iterator[Line]:
        fields = names.family(ops.EMIT_FIELDS)
        known = names.constants()
        # The launch and the cone go by one bit each, and the count has none.
        enable |= 1 << known["EMIT_NUM"]
        groups = (
            ("EMIT_LAUNCHVEL", "EMIT_LAUNCHXROT", "EMIT_LAUNCHZROT"),
            ("EMIT_CONESIZE", "EMIT_CONEXROT", "EMIT_CONEZROT"),
        )
        for bit, *others in groups:
            for name in others:
                enable &= ~(1 << known[name])
                enable |= (enable >> known[bit] & 1) << known[name]
        i = 0
        while i < EMITTER_PARAMS:
            start, param = i, data[i * 12 : i * 12 + 12]
            values = struct.unpack("<3i", param)
            i += 1
            if not enable >> start & 1:
                while (
                    i < EMITTER_PARAMS
                    and not enable >> i & 1
                    and data[i * 12 : i * 12 + 12] == param
                ):
                    i += 1
            text = (
                fields[start]
                if i == start + 1
                else f"{fields[start]} to {fields[i - 1]}"
            )
            if random >> start & 1 and enable >> start & 1:
                text += ": base={}, range={}, step={} (random)".format(
                    *map(number, values)
                )
            else:
                text += f": {number(values[0])}"
                if values[1] or values[2] not in (0, 1):
                    text += f" (range={number(values[1])}, step={number(values[2])}, not random)"
            text += "" if enable >> start & 1 else " (not enabled)"
            yield Line(text, address + start * 12, data[start * 12 : i * 12])

    def unreferenced(self, start: int, stop: int) -> Iterator[Line]:
        if start == 0 and self.code[0] == 0:
            yield Line("offset 0, which in a record is no script", 0, self.code[:1])
            start = 1
        if (
            start < stop
            and not any(self.code[start:stop])
            and stop - start < 4
            and stop == len(self.code) - 4
        ):
            yield Line("padding", start, self.code[start:stop])
        elif start < stop:
            yield Line(
                f"    ; {stop - start} bytes, unreferenced: no instruction found points here"
            )
            yield from self.raw(start, stop)

    def raw(self, start: int, stop: int) -> Iterator[Line]:
        for address in range(start, stop, 16):
            data = self.code[address : min(address + 16, stop)]
            yield Line(quoted(data, False), address, data)


def native_registers(ins: Instruction, commands: Value = None) -> dict[int, str]:
    """Return the registers a native reads, with their kinds.

    `commands` is what register 4 can have, for native 41.
    """
    index = ins.values[0]
    table = names.natives() if ins.opcode == ops.CALL_NATIVE else names.ride_routines()
    if index >= len(table):
        return {}
    kinds = (
        ops.NATIVE_REGISTERS if ins.opcode == ops.CALL_NATIVE else ops.RIDE_REGISTERS
    )
    if ins.opcode == ops.CALL_NATIVE and index == ops.NATIVE_PARTICLE and commands:
        known = {c.value & 0xFF for c in commands}
        read = {4: kinds[index][4]}
        for command in known:
            read |= dict.fromkeys(ops.PARTICLE_REGISTERS.get(command, ()), ops.NUMBER)
        if known <= set(ops.PARTICLE_FIELD_COMMANDS):
            read[5] = ops.EMIT_FIELDS
        return read
    return {
        i: kinds.get(index, {}).get(i, ops.NUMBER)
        for i in {*names.registers_used(table[index]), *kinds.get(index, {})}
    }


def rebuild(lines: Iterable[str]) -> bytes:
    """Join the bytes of the written lines."""
    data = bytearray()
    for line in lines:
        if m := LINE_RE.match(line):
            if int(m[1], 16) != len(data):
                raise ValueError(f"line {line!r} is at {len(data):04X}")
            written = bytearray()
            for part in (m[2] or m[3]).split():
                byte, _, run = part.partition("*")
                written += bytes([int(byte, 16)]) * int(run or 1)
            data += written * int(m[4] or 1)
    return bytes(data)


class Disc:
    """The scripts of a disc, walked."""

    def __init__(self, archive: Archive, only: str = "", block: int = 0):
        self.archive = archive
        self.levels = archive.levels()
        self.samples = archive.samples()
        self.scripts = archive.scripts()
        self.copies = [
            copy
            for copy in copies(self.scripts)
            if (not only or names.class_name(copy.class_id) == only)
            and (not block or block in copy.blocks)
        ]
        self.walks = walk_all(self.copies)

    def listing(self, copy: Copy, walk: Walk) -> Listing:
        levels = {
            level for block in copy.blocks for level in self.levels.get(block, [])
        }
        banks = [
            self.samples[level] for level in sorted(levels) if level in self.samples
        ]
        return Listing(copy, walk, banks)

    def listings(self) -> Iterator[Listing]:
        for copy, walk in zip(self.copies, self.walks):
            yield self.listing(copy, walk)

    def title(self, copy: Copy) -> list[str]:
        """Say which of its class's copies this is, and in which levels."""
        same = [c for c in copies(self.scripts) if c.class_id == copy.class_id]
        levels = {
            level for block in copy.blocks for level in self.levels.get(block, [])
        }
        where = f", levels {ranges(levels)}" if levels else ""
        return [f"; copy {same.index(copy) + 1} of {len(same)}{where}"]


def show_list(disc: Disc) -> None:
    counts = Counter(copy.class_id for copy in disc.copies)
    for copy in disc.copies:
        name = names.class_name(copy.class_id)
        variants = max(len(records) // RECORD_SIZE for records in copy.records)
        print(
            f"{copy.class_id:02X}  {name:<16} {len(copy.code):6} bytes  {variants:3} variants"
            + f"  blocks {ranges(copy.blocks)}"
            + (
                f"  ({counts[copy.class_id]} copies)"
                if counts[copy.class_id] > 1
                else ""
            )
        )


def write_copy(disc: Disc, listing: Listing) -> str:
    lines = [str(line) for line in listing.lines()]
    return "\n".join([lines[0], *disc.title(listing.copy), *lines[1:]]) + "\n"


def write_all(disc: Disc, output: Path) -> None:
    output.mkdir(parents=True, exist_ok=True)
    files: dict[str, list[str]] = defaultdict(list)
    for listing in disc.listings():
        files[listing.name].append(write_copy(disc, listing))
    for name, parts in files.items():
        (output / f"{name}.txt").write_text("\n\n".join(parts), encoding="utf-8")
    print(f"{len(files)} classes, {sum(map(len, files.values()))} copies in {output}")


def matcher(args: argparse.Namespace):
    """Return the test of `find` on a line."""

    def index(text: str, table: list[str]) -> set[int]:
        """The indices a name or a number stands for."""
        text = text.removeprefix("vars.")
        try:
            return {int(text, 0)}
        except ValueError:
            pass
        found = set()
        for i, name in enumerate(table):
            leaf = name.split(".")[-1]
            if text in (name, leaf, name.split("[")[0], leaf.split("[")[0]):
                found.add(i)
        if not found:
            raise SystemExit(f"Nothing is called '{text}' there.")
        return found

    handlers = [name for name, _ in names.opcodes()]
    if args.op and not args.op[0].isdigit() and args.op not in handlers:
        args.op = f"ScriptOp{args.op}"
    opcodes = index(args.op, handlers) if args.op else None
    wanted: list[tuple[tuple[str, ...], set[int]]] = []
    if args.var:
        wanted.append(((ops.VAR,), index(args.var, names.entity_vars())))
    if args.global_:
        words = names.global_words()
        table = [words.get(i, "") for i in range(max(words) + 1)]
        wanted.append(((ops.GLOBAL,), index(args.global_, table)))
    if args.native:
        wanted.append(((ops.NATIVE,), index(args.native, names.natives())))
    if args.value is not None:
        wanted.append(((), {args.value, args.value - (1 << 32)}))
    if opcodes is None and not wanted:
        raise SystemExit("find: give --op, --var, --global, --native or --value.")

    def test(line: Line) -> bool:
        if line.opcode < 0 or (opcodes is not None and line.opcode not in opcodes):
            return False
        return all(
            any(
                (not kinds or t.kind in kinds) and t.value in values for t in line.terms
            )
            for kinds, values in wanted
        )

    return test


def find(disc: Disc, args: argparse.Namespace) -> None:
    test = matcher(args)
    total = 0
    for listing in disc.listings():
        lines = listing.lines()
        hits = [i for i, line in enumerate(lines) if test(line)]
        if not hits:
            continue
        total += len(hits)
        print(f"== {listing.name}, blocks {ranges(listing.copy.blocks)}")
        shown = -1
        for i in hits:
            first = max(shown + 1, i - args.context)
            if args.context and shown >= 0 and first > shown + 1:
                print("  --")
            for k in range(first, min(len(lines), i + args.context + 1)):
                print(f"{'>' if k in hits and args.context else ' '}{lines[k]}")
                shown = k
    print(f"{total} found")


def check(disc: Disc, lengths: Path | None) -> bool:
    """Run the tests and print their figures; return whether all hold."""
    errors: list[str] = []

    def report(title: str, wrong: list[str], figures: str) -> None:
        print(f"{'FAIL' if wrong else 'ok':<5} {title}: {figures}")
        for text in wrong[:10]:
            print(f"      {text}")
        errors.extend(wrong)

    # The walks: one for each class, block and entry.
    wrong: list[str] = []
    texts: list[str] = []
    walks: dict[tuple[int, int], Walk] = {}
    total = distinct = covered = size = 0
    for number_, (copy, walk) in enumerate(zip(disc.copies, disc.walks)):
        name = names.class_name(copy.class_id)
        entries = {(entry.address, entry.thread) for entry in copy.entries()}
        distinct += len(entries)
        total += len(entries) * len(copy.blocks)
        walks[copy.class_id, number_] = walk
        wrong += [
            f"{name}: {f.address:04X}, from {f.source:04X}, is not code"
            for f in walk.faults
        ]
        wrong += [f"{name}: {address:04X} {note}" for address, note in walk.notes]
        if not copy.code.endswith(END_MARK) or copy.code.count(END_MARK) > 1:
            wrong.append(f"{name}: the end mark is not at the end")
        run = {
            at
            for ins in walk.instructions.values()
            if ins.opcode != ops.STRING
            for at in range(ins.address, ins.address + ins.size)
        }
        covered += len(run)
        size += len(copy.code)
        for m in TEXT_RE.finditer(copy.code):
            if 2 * sum(at in run for at in range(*m.span())) > len(m.group()):
                texts.append(f"{name}: {m.start():04X} {quoted(m.group())}")
    chunks = len(disc.scripts)
    report(
        "walks in code",
        wrong,
        f"{chunks} VC_A, {total} walks ({distinct} distinct), {len(wrong)} into data",
    )
    report("texts read as code", texts, f"{len(texts)}")
    print(f"      {covered} of {size} bytes are code ({100 * covered / size:.1f}%)")

    wrong = ops.contrast()
    opcodes = names.opcodes()
    # Two natives read past the size of a call, which makes it one of these.
    longer = [
        op
        for op in ops.OPERANDS
        if ops.length(op) != opcodes[op][1] or op == ops.CALL_NATIVE
    ]
    report("operands as the handlers read them", wrong, f"{len(ops.OPERANDS)} opcodes")
    print(
        f"      size in s_ScriptOpcodes not what is read: {', '.join(f'0x{op:02X}' for op in longer)}"
    )
    if lengths is not None:
        wrong = compare_lengths(lengths)
        report(
            "opcode lengths of the executables",
            wrong,
            f"{len(ops.OPERANDS)} opcodes, {lengths.name}",
        )

    # The bytes, from the text itself, and what is both code and data.
    wrong = []
    both: list[str] = []
    kinds: Counter[str] = Counter()
    for listing in disc.listings():
        both += [
            f"{listing.name}: {address:04X} is code and data"
            for address in listing.shared()
        ]
        text = write_copy(disc, listing).splitlines()
        try:
            same = rebuild(text) == listing.code
        except ValueError as error:
            same = False
            print(f"      {listing.name}: {error}")
        if not same:
            wrong.append(
                f"{listing.name}, blocks {ranges(listing.copy.blocks)}: other bytes"
            )
        kinds.update(listing.sizes())
    report("code read as data", both, f"{len(both)}")
    report("bytes of the listings", wrong, f"{len(disc.copies)} copies, {size} bytes")
    print(
        "      " + ", ".join(f"{kind} {count}" for kind, count in kinds.most_common())
    )
    return not errors


def compare_lengths(path: Path) -> list[str]:
    """Compare with OP_LENGTHS and HANDLER_LENGTHS of Map-Exporter's refs.py."""
    tables: dict[str, object] = {}
    for node in ast.parse(path.read_text(encoding="utf-8")).body:
        if (
            isinstance(node, ast.AnnAssign)
            and isinstance(node.target, ast.Name)
            and node.value
            and node.target.id in ("OP_LENGTHS", "HANDLER_LENGTHS")
        ):
            tables[node.target.id] = ast.literal_eval(node.value)
    table, handlers = tables.get("OP_LENGTHS"), tables.get("HANDLER_LENGTHS")
    if not isinstance(table, tuple) or not isinstance(handlers, dict):
        raise SystemExit(f"{path}: no OP_LENGTHS or HANDLER_LENGTHS.")
    wrong: list[str] = []
    for op, (handler, size) in enumerate(names.opcodes()):
        if size != table[op]:
            wrong.append(f"{handler}: size {size}, {table[op]} in the executables")
        # Of variable length: 0xA5 is 3 and 2 per case, 0x3F and 0x82 have
        # their shortest form in the table. 0xA9, given 0, has no operand.
        known = {ops.SWITCH: 3, 0xA9: 1, ops.RANDOM_BRANCH: 2, ops.STRING: 1}
        read = handlers.get(op, known.get(op, table[op]))
        if ops.length(op) != read:
            wrong.append(
                f"{handler}: {ops.length(op)} bytes, {read} in the executables"
            )
    return wrong


def main() -> int:
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("cdd", type=Path, help="W9.CDD")
    ap.add_argument("idx", type=Path, help="W9.IDX")
    commands = ap.add_subparsers(dest="command", required=True)
    commands.add_parser("list", help="list the classes and their copies")
    one = commands.add_parser("class", help="write one class")
    one.add_argument("name")
    one.add_argument("--block", type=int, default=0, help="only the copy of this block")
    every = commands.add_parser("all", help="write every class, a file each")
    every.add_argument("--output", type=Path, default=OUTPUT)
    look = commands.add_parser("find", help="find instructions by what they use")
    look.add_argument("--op", help="handler (with or without ScriptOp) or number")
    look.add_argument("--var", help="member of EntityData or index of s_EntityVars")
    look.add_argument(
        "--global", dest="global_", help="member of ScriptGlobalVars or word"
    )
    look.add_argument("--native", help="function or index of s_ScriptNatives")
    look.add_argument("--value", type=lambda text: int(text, 0), help="any operand")
    look.add_argument("--class", dest="name", default="", help="only in this class")
    look.add_argument(
        "--context", type=int, default=0, metavar="N", help="lines around"
    )
    test = commands.add_parser("check", help="run the tests")
    test.add_argument(
        "--lengths",
        type=Path,
        metavar="REFS.PY",
        help="also compare the opcode lengths",
    )
    args = ap.parse_args()

    only = getattr(args, "name", "").upper()
    if only and only not in names.class_names() and not only.startswith("CLASS_"):
        raise SystemExit(f"No class {only} in s_ActorClassNames.")
    disc = Disc(Archive(args.cdd, args.idx), only, getattr(args, "block", 0))
    if only and not disc.copies:
        raise SystemExit(f"This disc has no script of class {only} there.")
    if args.command == "list":
        show_list(disc)
    elif args.command == "class":
        print(
            "\n\n".join(write_copy(disc, listing) for listing in disc.listings()),
            end="",
        )
    elif args.command == "all":
        write_all(disc, args.output)
    elif args.command == "find":
        find(disc, args)
    else:
        return 0 if check(disc, args.lengths) else 1
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except BrokenPipeError:
        sys.stderr.close()
