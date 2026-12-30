# Scripts

Most of what the actors and the menus do is bytecode in `W9.CDD`. This page describes the bytecode and `scripts/script_disasm.py`, which writes it as text.

The interpreter is `src/game/script.c`. The handler of each opcode reads its own operands; `scripts/script_operands.py` lists them for the disassembler.

## Where the scripts are

The scripts of a class are in two chunks of its block:

- `VC_A` has the code and the data of all of them. It ends with the word `0x24681357`.
- `VCIB` has one `VcibRecord` per variant. The record gives the offsets in the `VC_A` where the variant's scripts start: `scriptEntry` for the main thread (`0xFFFF`: none) and one offset for each event (0: none).

As 0 is no script for an event, a `VC_A` starts with a byte that nothing runs.

Code and data are mixed. The only way to tell them apart is to follow the code from the offsets of the records.

## Threads and events

A thread is a `ScriptCtx`: 15 registers, one loop, one pending call and the entity it acts on. That entity is the thread's own until `ScriptOpSetEntity` changes it.

Once per logic frame, `EntityRunScriptThreads` runs the threads of each entity in this order: `mainThread`, `thread1`, `thread0`, then the extra threads.

- `ScriptOpStartOrEndThread` creates an extra thread with `SCRIPT_START_THREAD`. The thread is freed when it ends.
- `ScriptOpRestartThread` starts one of the entity's own three threads at an offset, or stops it with the offset `0xFFFF`.

An event (a collision box, a death, a removal) runs its script at once (`EntityFireEvent`). The script uses a copy of the main thread's registers, which is copied back when it stops.

A subroutine cannot call another one, unless `ScriptOpSaveReturn` first moves the return address to a register.

## What stops a thread

These end the thread's turn for the frame:

- A wait: `ScriptOpWait`, `ScriptOpWaitRandom`, and `ScriptOpWaitUntil` while its condition does not hold. An event's script is never resumed, so its first wait ends it.
- `ScriptOpRemove`, in every mode but `SCRIPT_REMOVE_NO_RESPAWN_ONLY`. If it removes the thread's own entity, the instructions after it never run.
- A search for a target (`ScriptOpTargetNearest`, `ScriptOpTargetFirst`, `ScriptOpTargetNearest3d`, `ScriptOpTargetRandom`) whose list or class is out of range.

These end the thread:

- `SCRIPT_END_THREAD`;
- a return without a call;
- a call inside a call;
- the end of a loop without its start.

`ScriptOpRestartThread` on the thread that runs it goes on at the new offset, in the same turn.

## Instructions

An instruction is an opcode byte and its operands, little endian and not aligned. An operand can be a number, a register, an entity variable (an index of `s_EntityVars`), a word of `g_ScriptGlobals`, a class, a list, an offset in the `VC_A` or a constant of `include/script.h`. Many operands are bytes whose top bit changes what the rest means, as `SCRIPT_REG` does.

A test runs the next instruction if it holds and skips it if not. An `if` with a longer body is a test, `ScriptOpSkipNext` and a jump over the body:

```text
IfRegImm    r8, SCRIPT_CMP_EQ, value=0    ; r8 == 0: run SkipNext, which skips the jump
SkipNext
Goto        L0040                         ; r8 != 0: over the body
```

The skip adds the size in `s_ScriptOpcodes`. For eleven opcodes the handler reads another number of bytes; `check` lists them.

Opcode 0x3E calls a native by its number. Natives 34 and 41 read more operands after the number, and native 41 only for some of the commands in register 4.

## The disassembler

`scripts/script_disasm.py` needs Python 3.10 or later, with no packages, and the `W9.CDD` and `W9.IDX` of a disc:

```sh
S="python3 scripts/script_disasm.py path/to/W9.CDD path/to/W9.IDX"
$S list                                     # classes, blocks and copies
$S class WEX --block 37                     # one class, or one of its copies
$S all                                      # a file per class in build/scripts/
$S find --global rigSwinging --context 4    # also --op, --var, --native, --value, --class
$S check                                    # the tests
```

`--help` lists the options, also after a command (`$S find --help`).

The two files and the output are game data: do not commit them.

The names come from `src/game/` and `include/` at each run. A rename there changes the output, and a table the tool cannot find stops it.

### Reading a listing

- Equal copies of a class are written once, with their blocks.
- The header lists the variants. Each part says which threads or events run it, by variant (`run by main 0-2`).
- A label is `L` and its offset, or `D` for data.
- Data is written as what the instruction that points to it reads: a `ParticleEmitter`, a text or a table. The rest is bytes marked `unreferenced`; some of it is code that nothing reaches.
- `r4=...` after a native is what the register can hold at that call. `+ ?` means that something not known was added.
- A plain number is a value whose meaning the C does not say, such as a clip or the `props.state` of most classes.
- A sound has the name of its sample in the levels that load the block. The Japanese disc numbers its blocks otherwise, so it has none.
- Every line ends in its bytes, so the text holds the whole `VC_A`. `00*8` is eight bytes `00`, and `[...]*3` a group three times.

### What `check` tests

`check` fails, with exit status 1, if:

- a walk leaves the code or reads data as code;
- `scripts/script_operands.py` is not what the handlers read;
- the bytes of the text are not those of the disc.

It tests the type of an operand and its variable in the handler, not the meaning given to it. The three releases pass.
