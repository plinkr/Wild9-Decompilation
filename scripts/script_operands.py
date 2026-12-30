"""The operands of the 188 script opcodes, read in each handler of script.c.

OPERANDS gives, for each opcode, the operands its handler reads: their type
(width and sign after the handler's own conversion), their name (the handler's
variable, when it has one) and their kind, what the value is. The numbers here
are the bytecode's format; every name comes from script_names at run time. An
operand whose meaning the C does not say is a plain number.

`contrast` compares the table with the handlers: the types and the names of
what each one reads from the stream, in order.

A module of scripts/script_disasm.py.
"""

from __future__ import annotations

import re
from collections.abc import Callable
from typing import NamedTuple

import script_names as names

# Kinds of operand. A kind only says how to write the value.
NUMBER = "number"
UNUSED = "unused"
SIGNED = "signed"  # an unsigned halfword that is stored in a signed member
TEST = "test"  # one of the constants the handler compares it with
REG = "reg"
SELECT = "select"  # ScriptSelectEntity's selector
VAR = "var"  # index of s_EntityVars
GLOBAL = "global"  # word of g_ScriptGlobals
CLASS = "class"
LIST = "list"
SOUND = "sound"
SHEET = "sheet"
NATIVE = "native"
RIDE = "ride"
CODE = "code"  # offset in the class's VC_A
DATA = "data"  # the same, of what is not code
STATE = "state"
REMOVE = "remove"
BY_VAR = "by var"  # as the entity variable beside it
BY_GLOBAL = "by global"

SIZES = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4}

# Families of constants, by the prefix include/ gives them.
AXES = r"AXIS_\w+"
BUTTONS = r"BUTTON_(?!DPAD)\w+|PRESSED_(?!ANY)\w+"
BOXES = r"BOX_(?!POINTS)\w+"
ANIM_FLAGS = r"ANIM_\w+"
EDGE_MODES = r"SCRIPT_EDGE_\w+"
TURN_MODES = r"PROPS_TURN_(?!MODE)\w+"
SPRITE_FLAGS = r"SPRITE_(?!FRAME|TABLE)\w+"
PROPS = r"PROPS_(?!TURN_(?!MODE)|CONTACTS)\w+"
# Those of which a value can have several.
BIT_FAMILIES = (AXES, BUTTONS, ANIM_FLAGS, PROPS, SPRITE_FLAGS)

Values = dict[str, int]


class Operand(NamedTuple):
    type: str
    name: str
    # One of the kinds above, or a family: its constants, one or several bits.
    kind: str = NUMBER
    # The number's own bits when flags go over it; the flags' names are the
    # constants the handler masks the variable with.
    low: int = 0
    # The bit that turns the number into a register's.
    reg: int = 0
    # Function and variable whose tests name the value, when not its own.
    tests: str = ""
    # The kind when it depends on the other operands.
    pick: Callable[[Values], str] | None = None


def field(type_: str) -> Callable[..., Operand]:
    def make(name: str, kind: str = NUMBER, **more: object) -> Operand:
        return Operand(type_, name, kind, **more)  # type: ignore[arg-type]

    return make


u8, s8, u16, s16, u32, s32 = (field(t) for t in SIZES)
UNUSED_BYTE = u8("", UNUSED)
UNUSED_HALF = u16("", UNUSED)


def when(name: str, bit: int, kind: str = REG, other: str = NUMBER):
    """The kind for an operand that a bit of another one changes."""
    return lambda values: kind if values[name] & bit else other


def if_target_value(values: Values) -> str:
    op = values["op"]
    if op in (0xE, 0x16):
        return LIST
    if op in (0xF, 0x17):
        return CLASS
    return NUMBER if op in (0xC, 0xD, 0x1B, 0x1C) else UNUSED


def spawn_point_value(values: Values) -> str:
    kinds = {1: NUMBER, 2: CLASS, 3: SIGNED, 4: SIGNED, 5: SIGNED, 6: SIGNED}
    return {**kinds, 7: REG, 8: REG}.get(values["mode"], UNUSED)


def global_value(values: Values) -> str:
    return BY_GLOBAL if values["op"] in (1, 4) else REG


def sprite_value(values: Values) -> str:
    if values["mode"] & 0x80:
        return REG
    return NUMBER if values["mode"] else SPRITE_FLAGS


VALUE = (s16("value"),)
INDEX = (u8("index", REG),)
DST_SRC = (u8("dst", REG), u8("src", REG))
INDEX_IMM = (u8("index", REG), s32("value"))
FIND = (s8("variant"), s16("list", LIST), s16("classId", CLASS))
WHICH = u8("which", SELECT)
FIELD = u8("field", VAR)
COMPARE = u8("op", TEST, tests="ScriptCompare.op")
BIT_OP = u8("op", TEST, tests="EntityVarBitOp.op")


def rotation(function: str) -> tuple[Operand, Operand, Operand]:
    return (
        u8("which", TEST, tests=f"{function}.which"),
        s16("value"),
        u8("index", REG),
    )


ROT_SET, ROT_ADD, ROT_SPIN, ROT_TURN = (
    rotation(f"EntityRot{verb}") for verb in ("Set", "Add", "Spin", "Turn")
)

OPERANDS: dict[int, tuple[Operand, ...]] = {
    0x00: FIND,
    0x01: (),
    0x02: (u8("op", TEST), s16("value")),
    0x03: VALUE,
    0x04: (u8("kind", TEST), u8("flags", TEST, low=0x7F, tests=".op"), s16("value")),
    # The sprite of an entity drawn as one takes the same bytes as a slot, a
    # test and a register (SPRITE_ANIM).
    0x05: (
        u16("request", reg=0x4000),
        u16("slopeNeg", reg=0x4000),
        u16("slopePos", reg=0x4000),
    ),
    0x06: INDEX,
    0x07: (u8("mode", TEST), u8("path"), s16("point")),
    0x08: (u8("op", TEST), UNUSED_BYTE, UNUSED_BYTE, UNUSED_BYTE),
    0x09: VALUE,
    0x0A: (s16("slopeSpeedNeg"), s16("slopeSpeedPos")),
    0x0B: VALUE,
    0x0C: VALUE,
    0x0D: VALUE,
    0x0E: ROT_SET[:2],
    0x0F: ROT_SET[::2],
    0x10: ROT_ADD[:2],
    0x11: ROT_ADD[::2],
    0x12: ROT_SPIN[:2],
    0x13: ROT_SPIN[::2],
    0x14: ROT_TURN[:2],
    0x15: ROT_TURN[::2],
    0x16: (),
    0x17: (u8("op", TEST), s16("value")),
    0x18: (s16("count"), u16("range")),
    0x19: (),
    0x1A: (u16("offset", CODE),),
    0x1B: (u16("offset", CODE),),
    0x1C: (),
    0x1D: (s8("index", REG),),
    0x1E: (s8("index", REG),),
    0x1F: VALUE,
    0x20: VALUE,
    0x21: VALUE,
    0x22: (s16("value"), s16("max")),
    0x23: VALUE,
    0x24: VALUE,
    0x25: VALUE,
    0x26: VALUE,
    0x27: (
        u16("id", pick=when("flags", 0x10, REG, SOUND)),
        u8("flags", low=0x0F, pick=when("flags", 0x40, UNUSED, REG)),
        u8("volumeIndex", REG),
    ),
    0x28: (
        u16("id", pick=when("flags", 0x10, REG, SOUND)),
        s8("flags", REG, low=0x0F),
        u8("volumeIndex", REG),
        u8("pitch", REG),
    ),
    0x29: (s8("op", TEST), s8("index", pick=lambda v: REG if v["op"] == 5 else UNUSED)),
    0x2A: (s8("mode", TURN_MODES), s16("value")),
    0x2B: (u8("op", TEST), s16("value")),
    0x2C: (u8("op", TEST),),
    0x2D: (u8("animFlags", ANIM_FLAGS),),
    0x2E: (s8("mode", REMOVE),),
    0x2F: (),
    0x30: (u8("mode", EDGE_MODES), u8("value", REG)),
    0x31: (u8("port", low=0x01), s32("mask", BUTTONS)),
    0x32: (u8("op", TEST), s16("value", pick=if_target_value)),
    0x33: (u8("value"),),
    0x34: VALUE,
    0x35: (s16("factor"),),
    0x36: VALUE,
    0x37: VALUE,
    0x38: (u8("kind", TEST), u8("op", TEST), s16("value")),
    0x39: VALUE,
    0x3A: (s16("factor"),),
    0x3B: (s16("classId", CLASS), s16("variant")),
    0x3C: (u8("kind", TEST),),
    0x3D: (u8("expect"), u8("value")),
    0x3E: (u16("native", NATIVE),),
    0x3F: (u8("count", low=0x7F),),
    0x40: (s16("factor"), s16("rate")),
    0x41: (
        u8("mode", TEST),
        u8("index", pick=lambda v: REG if v["mode"] == 7 else UNUSED),
    ),
    0x42: (u8("expect"), u8("value")),
    0x43: (u8("mode", TEST), s16("value")),
    0x44: (u32("mask", PROPS), u8("set")),
    0x45: (u8("expect"), u8("value")),
    0x46: (u8("which", TEST), u16("offset", CODE)),
    0x47: (u8("mask", AXES), s16("factor"), s16("rate")),
    0x48: (u8("min"), u8("max")),
    0x49: (u8("op", TEST), u8("value", STATE)),
    0x4A: (u8("visible"),),
    0x4B: (WHICH, FIELD, u8("dst", REG)),
    0x4C: (WHICH, FIELD, s32("value", BY_VAR)),
    0x4D: (WHICH, FIELD, u8("index", REG)),
    0x4E: (WHICH, FIELD, s32("value")),
    0x4F: (WHICH, FIELD, u8("index", REG)),
    0x50: (WHICH, BIT_OP, FIELD, s32("value", BY_VAR)),
    0x51: (WHICH, BIT_OP, FIELD, u8("index", REG)),
    0x52: (WHICH, FIELD, u8("op", TEST), s32("value", BY_VAR)),
    0x53: (WHICH, FIELD, u8("mode", TEST), s32("mask", BY_VAR)),
    0x54: (u8("mode", TEST, tests=".ScriptReadU8"),),
    0x55: (u8("op", TEST, low=0x0F), s16("value", pick=when("op", 0x80))),
    0x56: (
        u8("type", BOXES),
        u8("id"),
        s16("vx"),
        s16("vy"),
        s16("vz"),
        s16("halfX"),
        s16("halfY"),
    ),
    0x57: (u8("list", LIST),),
    0x58: (u8("mode", TEST, low=0x7F), s8("value", pick=when("mode", 0x80))),
    0x59: (
        u8("op", TEST),
        u16("index", pick=lambda v: REG if v["op"] >= 3 else GLOBAL),
        s32("value", pick=global_value),
    ),
    0x5A: (u8("mode", TEST), u16("id")),
    0x5B: DST_SRC,
    0x5C: INDEX_IMM,
    0x5D: DST_SRC,
    0x5E: INDEX_IMM,
    0x5F: DST_SRC,
    0x60: INDEX_IMM,
    0x61: DST_SRC,
    0x62: INDEX_IMM,
    0x63: DST_SRC,
    0x64: INDEX_IMM,
    0x65: DST_SRC,
    0x66: INDEX_IMM,
    0x67: INDEX,
    0x68: INDEX,
    0x69: DST_SRC,
    0x6A: INDEX_IMM,
    0x6B: (u8("left", REG), COMPARE, u8("right", REG)),
    0x6C: (u8("index", REG), COMPARE, s32("value")),
    0x6D: (u8("src", REG), u8("dst", REG)),
    0x6E: (s8("part"), WHICH, u8("mode", TEST)),
    0x6F: (u8("mode", TEST), u16("offset", pick=when("mode", 1, UNUSED, CODE))),
    0x70: (u8("mode", TEST), u16("value", pick=spawn_point_value)),
    0x71: (s16("factor"),),
    0x72: (u8("axis", TEST), s32("value")),
    0x73: (u8("axis", TEST), u8("padAxis", TEST)),
    0x74: (
        u8("index"),
        u8("flags", AXES, low=0x7F),
        u16("value", pick=when("flags", 0x80)),
    ),
    0x75: (s16("rise"), s16("spread"), s16("gravityScale"), u16("glowScale")),
    0x76: (s16("depth"), WHICH),
    0x77: (
        u8("flags", SELECT, low=0x7F),
        s16("value", pick=when("flags", 0x80, NUMBER, SELECT)),
    ),
    0x78: (),
    0x79: (u16("count"),),
    0x7A: (
        s16("offset[0]"),
        s16("offset[1]"),
        s16("offset[2]"),
        s16("range[0]"),
        s16("range[1]"),
        s16("range[2]"),
        UNUSED_HALF,
        u8("count"),
        u8("slot", SHEET),
    ),
    0x7B: (
        s16("base[0]"),
        s16("base[1]"),
        s16("base[2]"),
        s16("range[0]"),
        s16("range[1]"),
        s16("speed"),
        u8("count"),
        u8("slot", SHEET),
        u8("scaleMin"),
        u8("scaleMax"),
    ),
    0x7C: (
        s16("base[0]"),
        s16("base[1]"),
        s16("base[2]"),
        s16("range[0]"),
        s16("range[1]"),
        UNUSED_HALF,
        u8("count"),
        u8("slot", SHEET),
    ),
    0x7D: (u8("index"), u8("mode", TEST)),
    0x7E: INDEX,
    0x7F: INDEX,
    0x80: INDEX,
    0x81: INDEX,
    0x82: (),
    0x83: (UNUSED_BYTE,),
    0x84: (
        u8("indirect"),
        u16("index", pick=when("indirect", 0xFF, REG, GLOBAL)),
        COMPARE,
        s32("value", BY_GLOBAL),
    ),
    0x85: (s16("delta"),),
    0x86: (u8("op", REG, low=0x0F),),
    0x87: (u8("mode", TEST, low=0x7F), s32("value", pick=sprite_value)),
    0x88: (
        u8("which", TEST),
        u8("index", pick=lambda v: REG if v["which"] == 8 else UNUSED),
    ),
    0x89: (u8("which", SELECT, low=0x7F),),
    0x8A: DST_SRC,
    0x8B: INDEX_IMM,
    0x8C: DST_SRC,
    0x8D: INDEX_IMM,
    0x8E: DST_SRC,
    0x8F: INDEX_IMM,
    0x90: DST_SRC,
    0x91: INDEX_IMM,
    0x92: DST_SRC,
    0x93: INDEX_IMM,
    0x94: DST_SRC,
    0x95: (),
    0x96: (),
    0x97: (u8("flags", REG, low=0x7F),),
    0x98: (u16("routine", RIDE),),
    0x99: (),
    0x9A: (u8("flags", SELECT, low=0x7F),),
    0x9B: (),
    0x9C: (),
    0x9D: FIND,
    0x9E: (
        u8("flags", TEST, low=0x3F),
        s8("index"),
        s16("value", pick=when("flags", 0x40)),
    ),
    0x9F: (u8("field", TEST, low=0x7F), u8("dst", REG)),
    0xA0: (WHICH, u8("dst", REG)),
    0xA1: (u8("dst", REG), u8("y", REG), u8("x", REG)),
    0xA2: (u8("dst", REG, low=0x7F),),
    0xA3: INDEX,
    0xA4: (),
    0xA5: (u8("count"), u8("mode", REG, low=0x7F)),
    0xA6: (u8("index", REG), u8("mode", TEST), s32("mask")),
    0xA7: (u16("index", GLOBAL, reg=0x8000), u8("mode", TEST), s32("mask", BY_GLOBAL)),
    0xA8: FIND,
    0xA9: (),
    0xAA: (u8("mode", EDGE_MODES), u8("step", REG)),
    0xAB: (),
    0xAC: FIND,
    0xAD: INDEX,
    0xAE: (u8("which", SELECT, low=0x7F),),
    0xAF: (
        s8("part"),
        s8("xIndex", REG),
        s8("yIndex", REG),
        s8("zIndex", REG),
        s8("which", SELECT),
    ),
    0xB0: (u8("axis", TEST), s8("index", REG)),
    0xB1: INDEX,
    0xB2: (s8("distIndex", REG), s8("heightIndex", REG), UNUSED_BYTE),
    0xB3: (u8("dst", REG),),
    0xB4: (
        u8("mode", TEST),
        u8("index", pick=lambda v: UNUSED if v["mode"] == 4 else REG),
    ),
    0xB5: (u8("surface"),),
    0xB6: INDEX,
    0xB7: (u8("mode", TEST), UNUSED_BYTE, u8("index", REG)),
    0xB8: (
        u8("type", BOXES),
        u8("id"),
        UNUSED_BYTE,
        u8("widthIndex", REG),
        u8("heightIndex", REG),
    ),
    0xB9: (s8("which", SELECT),),
    0xBA: (
        u8("port", low=0x7F),
        u8("motor"),
        u8("frames", pick=when("port", 0x80)),
        u8("strength", pick=when("port", 0x80)),
    ),
    0xBB: INDEX,
}

# ScriptOpSetAnim on an entity drawn as a sprite (ENTITY_KIND_SPRITE).
SPRITE_ANIM = (
    u16("index", pick=lambda v: UNUSED if v["indirect"] else SHEET),
    u16("indirect"),
    u16("indexReg", pick=lambda v: REG if v["indirect"] else UNUSED),
)

RANDOM_BRANCH = 0x3F
SWITCH = 0xA5
STRING = 0x82
CALL_NATIVE = 0x3E
CALL_RIDE = 0x98
# What follows the operands above once per `count` (the low 7 bits of
# RANDOM_BRANCH's). With a count of 0, RANDOM_BRANCH reads one chance and no
# offset.
REPEATED = {
    RANDOM_BRANCH: (u8("chance"), u16("offset", CODE)),
    SWITCH: (u16("offset", CODE),),
}

# Natives that read more of the stream. PARTICLE reads its offset only for the
# commands (its register 4) of PARTICLE_WITH_EMITTER.
NATIVE_PARTICLE = 41
PARTICLE_WITH_EMITTER = (5, 6, 7)
NATIVE_STREAM = {
    34: (s8("fade"), u8("life"), u8("scale"), u8("scaleStep")),
    NATIVE_PARTICLE: (u16("emitter", DATA),),
}

# Kinds of the registers the natives name (script_native.c), for those that are
# more than a number. "text" is an offset in the VC_A, and "table" that of the
# offsets FreefallTrackSetLists walks.
TEXT = "text"
TABLE = "table"
WEAPONS = r"WEAPON_(?!COUNT)\w+"
ORBIT = r"ORBIT_\w+"
PARTICLE_COMMANDS = r"PARTICLE_CMD_\w+"
EMIT_FIELDS = r"EMIT_[A-Z]\w*"
NATIVE_REGISTERS: dict[int, dict[int, str]] = {
    14: {4: WEAPONS},
    18: {4: SELECT, 5: SELECT},
    19: {5: SHEET},
    22: {5: SHEET},
    25: {5: SHEET},
    35: {7: TEXT},
    37: {4: SELECT, 5: SELECT},
    38: {4: SELECT},
    40: {4: ORBIT},
    NATIVE_PARTICLE: {4: PARTICLE_COMMANDS},
    43: {5: SHEET},
    48: {0: SHEET, 7: TEXT},
    49: {4: TEXT, 5: SHEET},
    50: {4: SELECT, 5: SELECT, 6: BOXES},
    51: {4: CLASS},
    54: {4: CLASS},
}
RIDE_REGISTERS: dict[int, dict[int, str]] = {11: {4: TABLE}}
# Registers each command of native 41 reads besides 4, and the commands whose
# register 5 is an EMIT_*.
PARTICLE_REGISTERS = {
    0: (5, 6, 7),
    1: (5, 6),
    2: (5, 6),
    3: (5,),
    4: (5,),
    6: (5, 6),
    7: (5, 6),
}
PARTICLE_FIELD_COMMANDS = (1, 2, 6, 7)

# The operations on the bits of a register, and whether they clear them.
MASKS = {0x62: True, 0x64: False, 0x66: False, 0xA6: False}

# What the entity variables (by index of s_EntityVars) and the globals (by word)
# hold, when it is more than a number: a kind or a family, and the width of the
# flags. LEVELS leaves out the flags and entries of a level.
LEVELS = r"LEVEL_(?!FLAG_|ENTRY_|RESULT_|COUNT)\w+"
VAR_VALUES: dict[int, tuple[str, int]] = {
    0x00: (PROPS, 32),
    0x01: (r"GRAB_\w+", 16),
    0x16: (STATE, 0),
    0x34: (r"ROT_\w+", 16),
    0x35: (r"ROT_\w+", 16),
    0x36: (r"ROT_\w+", 16),
    0x5E: (LIST, 0),
    0x60: (CLASS, 0),
    0x61: (r"PATH_STATE_\w+", 16),
    0x64: (PROPS, 32),
    0x65: (r"ENTITY_(?!KIND_|EVENT_|LIST_)\w+", 16),
    0x7A: (CLASS, 0),
    0x7D: (r"PATH_STATE_\w+", 16),
    0x7E: (r"EDGE_\w+", 32),
}
GLOBAL_VALUES: dict[int, tuple[str, int]] = {
    0x001: (LEVELS, 0),
    0x00C: (r"IRIS_\w+", 0),
    0x00D: (LEVELS, 0),
    0x011: (r"PAD_STATUS_\w+", 0),
    0x012: (r"LEVEL_RESULT_\w+", 0),
    0x014: (r"STAGE_\w+", 0),
    0x019: (r"LANGUAGE_\w+", 0),
    0x032: (r"LEVEL_FLAG_\w+", 32),
    0x0C2: (r"PAUSE_(?:MENU|REQUESTED)", 32),
    0x0C8: (CLASS, 0),
    0x0CA: (r"CAMERA_NO_\w+", 32),
    0x0CB: (r"DEBUG_\w+", 32),
    0x0CD: (SHEET, 0),
    0x0CE: (r"LAYER_\w+", 0),
    0x0CF: (r"BG_\w+", 32),
    0x0D8: (SHEET, 0),
    0x0D9: (r"LAYER_\w+", 0),
    0x0DA: (r"BG_\w+", 32),
    0x0E3: (SHEET, 0),
    0x0E4: (r"LAYER_\w+", 0),
    0x0E5: (r"BG_\w+", 32),
    0x13E: (WEAPONS, 0),
}
# The names of EntityData.unk160's words in the classes that have them.
VAR_WORDS = range(0x43, 0x4F)
CLASS_WORDS = {
    "WEX": r"WEX_VAR_\w+",
    "WEAPON_GRABBER": r"RIG_VAR_\w+",
    "GEAR": r"GEAR_VAR_\w+",
    "BEAST": r"MOUNT_VAR_\w+",
    "GOODBIKE": r"MOUNT_VAR_\w+",
    "HENRY": r"MOUNT_VAR_\w+",
    "GEARGUY": r"GEARGUY_VAR_\w+",
    "MIDBOSS": r"MIDBOSS_VAR_\w+",
    "HAND": r"HAND_VAR_\w+",
    "BLASTARM": r"BLASTARM_VAR_\w+",
    "LASER": r"LASER_VAR_\w+",
    "PROPGUY": r"PROPGUY_VAR_\w+",
}
PLAYER_CLASS = "WEX"
CLASS_STATES = {"WEX": r"WEX_STATE_\w+|STATE_LIFTED"}

# The registers an instruction stores to, from its operands by name.
WRITES: dict[int, Callable[[Values], tuple[int, ...]]] = {
    0x27: lambda v: () if v["flags"] & 0x40 else (v["flags"] & 0x0F,),
    0x59: lambda v: (v["value"],) if v["op"] in (0, 3) else (),
    0x86: lambda v: () if v["op"] & 0x80 else (v["op"] & 0x0F,),
    0x97: lambda v: (v["flags"] & 0x7F,),
    0x9C: lambda v: (4, 5),
    0xA2: lambda v: (v["dst"] & 0x7F,),
    0xAF: lambda v: (v["xIndex"], v["yIndex"], v["zIndex"]),
    0xB4: lambda v: () if v["mode"] == 4 else (v["index"],),
}
WRITES |= {
    op: lambda v: (v["dst"] if "dst" in v else v["index"],)
    for op in (
        *(0x06, 0x1D, 0x4B, *range(0x5B, 0x6B), 0x6D, *range(0x8A, 0x95)),
        *(0x9F, 0xA0, 0xA1, 0xB1, 0xB3, 0xBB),
    )
}


def operand_tests(opcode: int, operand: Operand) -> dict[int, str]:
    """Return the constants that name an operand's values in its handler."""
    handler = names.opcodes()[opcode][0]
    owner, _, variable = operand.tests.rpartition(".")
    return names.tests(owner or handler, variable or operand.name)


def operand_flags(opcode: int, operand: Operand) -> dict[int, str]:
    return names.flag_bits(names.opcodes()[opcode][0], operand.name)


class Read(NamedTuple):
    type: str  # "" for bytes the handler jumps over
    name: str


READ_RE = re.compile(
    r"SCRIPT_READ8\((?P<macro>[\w.]+)\)|ScriptRead(?P<reader>[US](?:8|16|32))\(\)"
    + r"|(?P<peek>\*g_ScriptPc\b(?!\+)|g_ScriptPc\[0\])"
    + r"|(?P<step>\bg_ScriptPc(?:\+\+| \+= (?P<count>\d+)))"
)


def declared(body: str, name: str) -> str:
    """Return the type of a local, or of the member it is stored in."""
    base = re.escape(re.sub(r"\[\w+\]$", "", name))
    if m := re.search(rf"\b([us](?:8|16|32)) {base}\b(?:\[\d+\])?\s*[=;]", body):
        return m.group(1)
    leaf = re.split(r"\.|->", name)[-1]
    for struct in ("EntityData", "EntityProps", "KxpsBox"):
        for member in names.members(struct):
            if leaf == member.name and leaf != name:
                return member.type
    return ""


def handler_reads(function: str) -> list[Read]:
    """Return what a function reads from the stream, in the order of its code."""
    body = names.function(function).body
    found: list[Read] = []
    peeked: Read | None = None
    for m in READ_RE.finditer(body):
        start = max(body.rfind(c, 0, m.start()) for c in ";{}") + 1
        end = body.find(";", m.end())
        # The name is the variable's that gets the value as it is read: not in
        # `value = ctx->regs[ScriptReadU8()]` nor in a product.
        *targets, before = body[start : m.start()].split(" = ")
        alone = not re.search(
            r"[a-z]\w", (before + body[m.end() : end]).replace("s8", "")
        )
        name = m["macro"] or (targets[-1].split()[-1] if targets and alone else "")
        if "regs[" in name:
            name = ""
        if m["step"]:
            count = int(m["count"] or 1)
            if peeked:
                count -= SIZES[peeked.type]
                found.append(peeked)
                peeked = None
            found += [Read("", "")] * count
            continue
        kind = "u8"
        if m["reader"]:
            kind = m["reader"].lower()
        elif m["peek"] and "[0]" in m["peek"]:
            kind, name = "u16", ""
        elif m["peek"] and "(s8)" in body[start : m.start()]:
            kind = "s8"
        # A variable no wider than the read gives its own sign to the value.
        local = declared(body, name) if name else ""
        if local and SIZES[local] <= SIZES[kind]:
            kind = local
        if m["peek"]:
            peeked = Read(kind, name)
        else:
            found.append(Read(kind, name))
    return found


def matches(operands: tuple[Operand, ...], reads: list[Read]) -> bool:
    expected: list[tuple[str, str]] = []
    for operand in operands:
        if operand.kind == UNUSED:
            expected += [("", "")] * SIZES[operand.type]
        else:
            expected.append((operand.type, operand.name))
    if len(expected) != len(reads):
        return False
    for (type_, name), read in zip(expected, reads):
        same = type_ == read.type or (type_[1:] == "32" and read.type[1:] == "32")
        leaf = re.split(r"\.|->", read.name)[-1]
        if not same or (read.name and name not in (leaf, leaf.split("[")[0])):
            return False
    return True


def expected_reads(opcode: int) -> tuple[Operand, ...]:
    """Return the operands in the order the handler's code has its reads."""
    operands = OPERANDS[opcode]
    if opcode == 0x05:  # one branch for a model and one for a sprite
        return operands + SPRITE_ANIM
    if opcode == RANDOM_BRANCH:  # the lone chance, then the loop
        return operands + (REPEATED[opcode][0],) + REPEATED[opcode]
    return operands + REPEATED.get(opcode, ())


def length(opcode: int) -> int:
    """Return the bytes of an instruction with its opcode, without what repeats."""
    return 1 + sum(SIZES[operand.type] for operand in OPERANDS[opcode])


def contrast() -> list[str]:
    """Compare the table with the handlers; return the differences."""
    errors: list[str] = []
    count = len(names.opcodes())
    if sorted(OPERANDS) != list(range(count)):
        errors.append(f"the table has {len(OPERANDS)} opcodes, s_ScriptOpcodes {count}")
    readers = [
        (names.opcodes()[op][0], expected_reads(op)) for op in OPERANDS if op != STRING
    ]
    for native, operands in NATIVE_STREAM.items():
        repeat = len(PARTICLE_WITH_EMITTER) if native == NATIVE_PARTICLE else 1
        readers.append((names.natives()[native], operands * repeat))
    for op, (handler, _) in enumerate(names.opcodes()):
        if op in OPERANDS and op not in (CALL_NATIVE, CALL_RIDE):
            if bool(names.registers_written(handler)) != (op in WRITES):
                errors.append(f"{handler}: WRITES and the code differ on its registers")
            for operand in OPERANDS[op]:
                if operand.kind == TEST and not operand_tests(op, operand):
                    errors.append(
                        f"{handler}: compares '{operand.name}' with no constant"
                    )
    for function, operands in readers:
        if function in (names.opcodes()[op][0] for op in (CALL_NATIVE, CALL_RIDE)):
            operands = tuple(operand._replace(name="") for operand in operands)
        reads = handler_reads(function)
        if not matches(operands, reads):
            table = [(o.type if o.kind != UNUSED else "-", o.name) for o in operands]
            errors.append(
                f"{function}: the table has {table}, the code reads {list(map(tuple, reads))}"
            )
    return errors
