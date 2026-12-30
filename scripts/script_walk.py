"""Which bytes of a class's VC_A run, on which thread and with what in registers.

A VC_A mixes code and data, so its instructions are found by following it from
the entries of the class's VcibRecords with the rules of src/game/script.c:

- SCRIPT_END_THREAD never uses its offset; a NULL pc ends a thread, and so do
  a return or a loop's end without its start, and a call inside a call.
- ScriptOpRemove ends the run in every mode but SCRIPT_REMOVE_NO_RESPAWN_ONLY,
  and for good when it is the thread's own entity that goes.
- An event's script ends at its first wait: EntityFireEvent never resumes it.
- The searches for a target return 0 with a list or a class out of range.
- ScriptOpRestartThread on the thread that runs it goes on at the new place.
- A test that fails skips the next instruction by its size in s_ScriptOpcodes,
  which for eleven opcodes is not what the handler reads.

The registers are followed too, as sets of the constants that can be in them:
they say how long native 41 is and what the offsets kept in them point to.

A module of scripts/script_disasm.py.
"""

from __future__ import annotations

from collections import defaultdict
from functools import cache
from typing import NamedTuple

import script_names as names
from script_operands import (
    CALL_NATIVE,
    CALL_RIDE,
    NATIVE_PARTICLE,
    NATIVE_STREAM,
    OPERANDS,
    PARTICLE_WITH_EMITTER,
    RANDOM_BRANCH,
    REPEATED,
    SIZES,
    STRING,
    SWITCH,
    VAR_WORDS,
    WRITES,
    Operand,
)

# The word that ends every VC_A.
END_MARK = (0x24681357).to_bytes(4, "little")
NO_OFFSET = 0xFFFF
REGISTERS = 15

# Threads: ScriptOpRestartThread's numbers, those of EntityAddScriptThread and
# an event's, on EntityFireEvent's stack.
THREADS = {0: "thread0", 1: "thread1", 2: "main"}
MAIN = "main"
EXTRA = "extra"
EVENT = "event"

# `ScriptCtx.entity` and what it is drawn as: bits, as both can be possible.
OWN, OTHER = 1, 2
MODEL, SPRITE = 1, 2

NO_RETURN = -1
LOST_RETURN = -2


class Constant(NamedTuple):
    """A value a register can have, and the RegSetImm it comes from."""

    value: int
    site: int
    exact: bool = True  # else `value` plus something not known
    is_return: bool = False


Value = frozenset[Constant] | None  # None: anything


class State(NamedTuple):
    regs: tuple[Value, ...]
    returns: frozenset[int]
    loops: frozenset[int]
    entity: int
    saved: int  # what SCRIPT_ENTITY_SAVE kept, 0 when nothing did
    drawn: int
    # Bits of what has changed since the pending call: a register, or one of
    # the three members above. The rest is the caller's when the call returns.
    changed: int = 0


ENTITY_BIT, SAVED_BIT, DRAWN_BIT = (1 << (REGISTERS + i) for i in range(3))


class Instruction(NamedTuple):
    address: int
    opcode: int
    size: int
    values: tuple[int, ...]

    @property
    def operands(self) -> tuple[Operand, ...]:
        first = OPERANDS[self.opcode]
        more = len(self.values) - len(first)
        if not more:
            return first
        if self.opcode == CALL_NATIVE:
            return first + NATIVE_STREAM[self.values[0]]
        repeated = REPEATED[self.opcode]
        return first + (repeated * more)[:more]

    def named(self) -> dict[str, int]:
        return {o.name: v for o, v in zip(self.operands, self.values)}


class Edge(NamedTuple):
    kind: str  # next, skip, jump, call, after, loop, start, return
    address: int
    thread: str


class Fault(NamedTuple):
    address: int
    source: int
    thread: str


@cache
def skips(opcode: int) -> bool:
    """Whether the handler can skip the instruction that follows."""
    return "ScriptSkipInstruction()" in names.function(names.opcodes()[opcode][0]).body


@cache
def native_writes(opcode: int, index: int) -> tuple[int, ...] | None:
    """Return the registers a native stores to; None when any may be one."""
    table = names.natives() if opcode == CALL_NATIVE else names.ride_routines()
    if index >= len(table):
        return ()
    found: list[int] = []
    for expression in names.registers_written(table[index]):
        number = names.evaluate(expression, names.constants())
        if number is None:
            return None
        found.append(number)
    return tuple(found)


def read(code: bytes, address: int, operand: Operand) -> int:
    size = SIZES[operand.type]
    if address + size > len(code):
        raise IndexError(address)
    return int.from_bytes(
        code[address : address + size], "little", signed=operand.type[0] == "s"
    )


def decode(code: bytes, address: int, commands: frozenset[int] | None) -> Instruction:
    """Read the instruction at an address.

    `commands` is what register 4 can have, for native 41.
    """
    opcode = code[address]
    values: list[int] = []
    pc = address + 1

    def take(more: tuple[Operand, ...]) -> None:
        nonlocal pc
        for operand in more:
            values.append(read(code, pc, operand))
            pc += SIZES[operand.type]

    take(OPERANDS[opcode])
    more: tuple[Operand, ...] = ()
    if opcode == RANDOM_BRANCH and values[0] == 0:
        more = REPEATED[opcode][:1]
    elif opcode in REPEATED:
        more = REPEATED[opcode] * (
            values[0] & (0x7F if opcode == RANDOM_BRANCH else 0xFF)
        )
    elif opcode == CALL_NATIVE and values[0] in NATIVE_STREAM:
        with_stream = commands is not None and commands & set(PARTICLE_WITH_EMITTER)
        if values[0] != NATIVE_PARTICLE or with_stream:
            more = NATIVE_STREAM[values[0]]
    take(more)
    if opcode == STRING:
        pc = code.index(0, pc) + 1
    return Instruction(address, opcode, pc - address, tuple(values))


def widen(constants: set[Constant]) -> Value:
    """Keep a set small: a register that a loop steps becomes start plus something."""
    sites: dict[tuple[int, bool], list[Constant]] = defaultdict(list)
    for constant in constants:
        sites[constant.site, constant.is_return].append(constant)
    kept: set[Constant] = set()
    for (_, is_return), group in sites.items():
        if is_return:
            kept.update(group)
            continue
        if len(group) > 4 or (len(group) > 1 and any(not c.exact for c in group)):
            first = min(group, key=lambda c: (c.exact, c.value))
            group = [first._replace(exact=False)]
        kept.update(group)
    return frozenset(kept) if len(kept) <= 96 else None


def join_values(a: Value, b: Value) -> Value:
    if a is None or b is None:
        return None
    return a if a == b else widen({*a, *b})


def signed(value: int) -> int:
    value &= 0xFFFFFFFF
    return value - (1 << 32) if value >> 31 else value


def add(a: Constant, b: Constant, sign: int) -> Constant:
    """Add two constants. The offset is the larger one: the other is an index."""
    offset = a if abs(a.value) >= abs(b.value) else b
    if a.exact and b.exact:
        return offset._replace(value=signed(a.value + sign * b.value))
    # What is not known stays so: the value does not move, or a loop would step
    # it for ever.
    return offset._replace(exact=False)


def arithmetic(opcode: int, left: Value, right: Value) -> Value:
    """The result of a Reg operation that leaves something of an offset."""
    if left is None and right is None:
        return None
    if opcode in (0x5D, 0x5E, 0x5F, 0x60):
        sign = 1 if opcode < 0x5F else -1
        if left is None or right is None:
            known = left if right is None else right
            if known is None or (left is None and sign < 0):
                return None
            return widen({c._replace(exact=False) for c in known})
        return widen({add(a, b, sign) for a in left for b in right})
    if left is None or right is None:
        return None
    if any(not c.exact for c in (*left, *right)):
        return None
    operations = {
        0x61: lambda a, b: a & b,
        0x63: lambda a, b: a | b,
        0x65: lambda a, b: a ^ b,
        0x8A: lambda a, b: a * b,
        0x90: lambda a, b: a >> (b & 31),
        0x92: lambda a, b: a << (b & 31),
    }
    # Each has its Imm form after its Reg one.
    operation = operations.get(opcode if opcode in operations else opcode - 1)
    if operation is None:
        return None
    return widen(
        {
            a._replace(value=signed(operation(a.value, b.value)))
            for a in left
            for b in right
        }
    )


def merge(
    states: dict[tuple[int, str], State], key: tuple[int, str], state: State
) -> bool:
    """Join a state with those already at its place; return whether it adds any."""
    old = states.get(key)
    if old is not None:
        state = State(
            tuple(map(join_values, old.regs, state.regs)),
            old.returns | state.returns,
            old.loops | state.loops,
            old.entity | state.entity,
            old.saved if old.saved == state.saved else OWN | OTHER,
            old.drawn | state.drawn,
            old.changed | state.changed,
        )
        if state == old:
            return False
    states[key] = state
    return True


class Walk:
    """The walk of one VC_A from every entry of its records."""

    def __init__(self, code: bytes, entries: set[tuple[int, str]]):
        self.code = code
        self.end = len(code) - len(END_MARK) if code.endswith(END_MARK) else len(code)
        self.entries = entries
        self.instructions: dict[int, Instruction] = {}
        self.states: dict[tuple[int, str], State] = {}
        self.edges: dict[tuple[int, str], set[Edge]] = {}
        self.faults: set[Fault] = set()
        self.notes: set[tuple[int, str]] = set()
        # What an event leaves in the main thread's registers, and what the
        # class's entities can be drawn as: known only after a first pass.
        self.event_writes: set[int] = set()
        self.drawn = MODEL
        # The constants the class puts in its own unk160, where some keep the
        # offset of a text.
        self.variables: dict[int, set[Constant]] = defaultdict(set)
        while True:
            before = (set(self.event_writes), self.drawn, self.stored())
            self.follow()
            if (self.event_writes, self.drawn, self.stored()) == before:
                break

    def stored(self) -> int:
        return sum(map(len, self.variables.values()))

    def follow(self) -> None:
        self.instructions, self.states, self.edges = {}, {}, {}
        self.faults, self.notes = set(), set()
        self.todo: list[tuple[int, str]] = []
        # By the address after a call: the caller's state and the subroutine's.
        self.callers: dict[tuple[int, str], State] = {}
        self.results: dict[tuple[int, str], State] = {}
        for address, thread in self.entries:
            self.enter(address, thread, self.start(MODEL if thread == MAIN else 0), -1)
        while self.todo:
            key = self.todo.pop()
            self.step(*key, self.states[key])

    def start(self, drawn: int = 0) -> State:
        """A thread's state at an entry: nothing known but its own entity."""
        none = frozenset({NO_RETURN})
        return State((None,) * REGISTERS, none, none, OWN, 0, drawn or self.drawn)

    def enter(self, address: int, thread: str, state: State, source: int) -> None:
        if not 0 <= address < self.end or self.code[address] >= len(OPERANDS):
            self.faults.add(Fault(address, source, thread))
            return
        if merge(self.states, (address, thread), state):
            self.todo.append((address, thread))

    def resume(self, key: tuple[int, str], source: int) -> None:
        """Go on after a call, with what the subroutine changed."""
        if key not in self.callers or key not in self.results:
            return
        caller, result = self.callers[key], self.results[key]
        changed = result.changed
        regs = (
            new if changed >> i & 1 else old
            for i, (old, new) in enumerate(zip(caller.regs, result.regs))
        )
        state = caller._replace(
            regs=tuple(regs),
            returns=result.returns,
            loops=result.loops,
            entity=result.entity if changed & ENTITY_BIT else caller.entity,
            saved=result.saved if changed & SAVED_BIT else caller.saved,
            drawn=result.drawn if changed & DRAWN_BIT else caller.drawn,
            changed=caller.changed | changed,
        )
        self.enter(*key, state, source)

    def step(self, address: int, thread: str, state: State) -> None:
        command = state.regs[4]
        commands = None
        if command and all(c.exact for c in command):
            commands = frozenset(c.value & 0xFF for c in command)
        try:
            ins = decode(self.code, address, commands)
        except (IndexError, ValueError):
            self.faults.add(Fault(address, address, thread))
            return
        old = self.instructions.get(address)
        if old is not None and old.size != ins.size:
            self.notes.add((address, "two sizes: register 4 is not always the same"))
        self.instructions[address] = ins
        edges = self.edges[address, thread] = set()

        def go(kind: str, target: int, new: State, on: str = thread) -> None:
            edges.add(Edge(kind, target, on))
            self.enter(target, on, new, address)

        after = self.after(ins, thread, state)
        following = address + ins.size
        value = ins.named()
        op = ins.opcode
        none = frozenset({NO_RETURN})
        jump = "jump"

        def call(target: int) -> None:
            # A call while another is pending ends the thread.
            if NO_RETURN in state.returns:
                fresh = after._replace(returns=frozenset({following}), changed=0)
                go("call", target, fresh)
                if merge(self.callers, (following, thread), after):
                    self.resume((following, thread), address)

        if op == 0x1A:
            go(jump, value["offset"], after)
        elif op == 0x1B:
            call(value["offset"])
        elif op == 0x1C:
            for target in state.returns:
                if target == LOST_RETURN:
                    self.notes.add((address, "returns to an address that is not known"))
                elif target != NO_RETURN:
                    edges.add(Edge("return", target, thread))
                    if merge(
                        self.results, (target, thread), after._replace(returns=none)
                    ):
                        self.resume((target, thread), address)
        elif op == 0x18:
            go("next", following, after._replace(loops=frozenset({following})))
        elif op == 0x19:
            for target in state.loops - {NO_RETURN}:
                go("loop", target, after)
                go("next", following, after._replace(loops=none))
        elif op == 0x46:
            self.restart(value, thread, state, after, following, go)
        elif op == 0x6F:
            if value["mode"] == 0:
                fresh = self.start()._replace(entity=state.entity, drawn=state.drawn)
                go("start", value["offset"], fresh, EXTRA)
            if value["mode"] != 1:
                go("next", following, after)
        elif op == RANDOM_BRANCH and value["count"]:
            rows = list(zip(ins.values[1::2], ins.values[2::2]))
            for _, target in rows:
                if value["count"] & 0x80:
                    call(target)
                else:
                    go(jump, target, after)
            if max(chance for chance, _ in rows) < 0x7F:
                go("next", following, after)
        elif op == SWITCH:
            targets = ins.values[2:] or (value["mode"] << 8,)
            for target in targets:
                if value["mode"] & 0x80:
                    call(target)
                else:
                    go(jump, target, after)
        elif not self.ends(ins, value, thread, state):
            if op != 0xAB:
                go("next", following, after)
            if skips(op) and not (op == 0x49 and value["op"] == 0):
                self.skip(following, after, go)

    def skip(self, following: int, after: State, go) -> None:
        if following < self.end and self.code[following] < len(OPERANDS):
            size = names.opcodes()[self.code[following]][1]
            go("skip", following + size, after)

    def restart(self, value, thread, state, after, following, go) -> None:
        """ScriptOpRestartThread: on another entity the offset is not in this VC_A."""
        which, target = THREADS.get(value["which"]), value["offset"]
        same = state.entity & OWN and which == thread
        none = frozenset({NO_RETURN})
        if state.entity & OWN and which and target != NO_OFFSET:
            if same:
                go("jump", target, after._replace(returns=none, loops=none))
            else:
                go("start", target, self.start(), which)
        if not same or state.entity & OTHER:
            go("next", following, after)

    def ends(
        self, ins: Instruction, value: dict[str, int], thread: str, state: State
    ) -> bool:
        """Whether nothing after the instruction runs on this thread."""
        op = ins.opcode
        if op in (0x33, 0x48):
            return thread == EVENT
        if op == 0x2E and value["mode"] != 2:
            gone = value["mode"] in (0, 1) and not state.entity & OTHER
            return thread == EVENT or gone
        if op in (0x00, 0x9D, 0xA8, 0xAC):
            known = names.constants()
            return (
                value["list"] > known["ENTITY_LIST_COUNT"]
                or value["classId"] > known["ACTOR_CLASS_COUNT"]
            )
        return False

    def after(self, ins: Instruction, thread: str, state: State) -> State:
        """The state once the instruction has run."""
        op, value = ins.opcode, ins.named()
        regs = list(state.regs)
        changed = state.changed
        result: Value = None
        if op == 0x5C:
            result = frozenset({Constant(value["value"], ins.address)})
        elif op == 0x5B:
            result = regs[value["src"]] if value["src"] < REGISTERS else None
        elif op == 0x4B and value["which"] == 0 and state.entity == OWN:
            result = widen(self.variables.get(value["field"], set())) or None
        elif op == 0x1D:
            result = frozenset(
                Constant(r, ins.address, True, True) for r in state.returns
            )
        elif op in WRITES and (0x5D <= op <= 0x66 or 0x8A <= op <= 0x93):
            if "src" in value:
                left, right = value["dst"], regs[value["src"]]
            else:
                left = value["index"]
                right = frozenset({Constant(value["value"], ins.address)})
            result = arithmetic(op, regs[left], right)
        if (
            op == 0x4C
            and value["which"] == 0
            and state.entity == OWN
            and value["field"] in VAR_WORDS
        ):
            constant = Constant(value["value"], ins.address, False)
            self.variables[value["field"]].add(constant)
        if op in WRITES:
            written: tuple[int, ...] | None = WRITES[op](value)
        elif op in (CALL_NATIVE, CALL_RIDE):
            written = self.native_registers(op, ins.values[0], regs)
        else:
            written = ()
        for register in range(REGISTERS) if written is None else written:
            if 0 <= register < REGISTERS:
                regs[register] = result
                changed |= 1 << register
                if thread == EVENT:
                    self.event_writes.add(register)
        # An event can run at each wait, on the main thread's registers.
        if thread == MAIN and op in (0x2E, 0x33, 0x3C, 0x48):
            for register in self.event_writes:
                regs[register] = None
                changed |= 1 << register
        state = state._replace(regs=tuple(regs), changed=changed)
        if op == 0x1D:
            return state._replace(returns=frozenset({NO_RETURN}))
        if op == 0x1E:
            kept = regs[value["index"]]
            known = kept is not None and all(c.is_return for c in kept)
            returns = {c.value for c in kept or ()} if known else {LOST_RETURN}
            return state._replace(returns=frozenset(returns))
        if op == 0x54 and value["mode"] in (0, 1) and state.entity == OWN:
            drawn = SPRITE if value["mode"] else MODEL
            self.drawn |= drawn
            return state._replace(drawn=drawn, changed=changed | DRAWN_BIT)
        if op == 0x88 and value["which"] == 0:
            return state._replace(saved=state.entity, changed=changed | SAVED_BIT)
        if op == 0x88:
            entity = (state.saved or OWN | OTHER) if value["which"] == 1 else OTHER
            return state._replace(entity=entity, changed=changed | ENTITY_BIT)
        return state

    def native_registers(
        self, op: int, index: int, regs: list[Value]
    ) -> tuple[int, ...] | None:
        written = native_writes(op, index)
        if op == CALL_NATIVE and index == NATIVE_PARTICLE:
            # The commands that read a field put it in the register that
            # register 6 names.
            if regs[4] is not None and not {c.value & 0xFF for c in regs[4]} & {2, 7}:
                return ()
            return None if regs[6] is None else tuple(c.value for c in regs[6])
        return written

    def reach(self, address: int, thread: str) -> set[tuple[int, str]]:
        """What runs from an entry, each instruction with its thread.

        A call goes on after it when its subroutine returns there, so that two
        callers of one do not mix.
        """
        seen: set[tuple[int, str]] = set()
        todo = [(address, thread)]
        while todo:
            key = todo.pop()
            if key in seen or key not in self.edges:
                continue
            seen.add(key)
            for edge in self.edges[key]:
                if edge.kind != "return":
                    todo.append((edge.address, edge.thread))
                if edge.kind == "call":
                    ins = self.instructions[key[0]]
                    following = (ins.address + ins.size, key[1])
                    if following in self.returned():
                        todo.append(following)
        return seen

    def returned(self) -> set[tuple[int, str]]:
        """The addresses some return goes back to."""
        if not hasattr(self, "_returned"):
            self._returned = {
                (edge.address, edge.thread)
                for edges in self.edges.values()
                for edge in edges
                if edge.kind == "return"
            }
        return self._returned
