# Wild 9 decompilation style guide

## Types

Use the types from `include/types.h` (`u8`, `s8`, `u16`, `s16`, `u32`, `s32`) instead of `short`, `int` and their `signed`/`unsigned` forms. `char` stays for text (`char* name`, `extern char D_800683E8[]`). The declarations of Sony's PsyQ libraries in `include/psyq/` use the same types; their public types keep Sony's names (`RECT`, `DRAWENV`, `CdlLOC`).

`types.h` has no `bool`: a function that returns 0 or 1 returns `s32`.

Write structs as `typedef`s.

### Typed members, never fixed offsets

Reach every field through a typed member, never through a cast and an offset. A function that is byte exact only with a fixed offset is not matched.

```c
s32 r = *(s32*)((u8*)obj + 0x58); // wrong
s32 r = obj->unk58;               // right
```

`M2C_FIELD`, `*(T*)((u8*)p + 0x10)` and a constant index into a `void*` or `s32*` (`((s32*)obj)[4]`) all break the rule, and `// !FAKE:` does not excuse them. Indexing an array or walking a buffer (`p[i]`, `*p++`) is not a fixed offset.

There are two exceptions:

- `include/prim.h` has macros that store one word or halfword over adjacent members of a PsyQ primitive (colour, texture coordinates with CLUT or texture page, screen position), whose layout stays Sony's. Use them; never write that cast in a `.c` file.
- `D_8007AAF0` in `StCdInterrupt` stays Sony's `volatile u16*` view of the stream sector header, indexed `[0]` to `[4]`: through a `StHEADER` member the match is lost. Do not copy that form to other objects.

A cast at a use site usually means a wrong declaration: fix the member, the global or the prototype instead.

`make validate` (`scripts/validate_source.py`) rejects these forms in the function files and the C units; `make promote` runs it on the function first.

### Declaring a type

- Declare each type once. Before adding one, search `include/` and the functions that use the same pointer or global, and extend the existing type.
- Game types live in `include/decomp.h`, or in the header of the retired game unit that owns them (`include/<module>.h`); Sony's in `include/psyq/`. Never in a `.c` file.
- One member per line, each with its hex offset comment (`/* 0x10 */`). The load and store instructions (`lb`, `lbu`, `lh`, `lhu`, `lw`) give the width and signedness.
- Name an unknown member `unkXX` and an unknown range `u8 padXX[n]`, after its hex offset. Name a type after its global or function (`D_8007C788_Pad`) until its meaning is known.

## Naming

Give a name only on evidence: a string in the binary, a PsyQ symbol, an upstream source, or behaviour you verified. Without it keep the placeholders: `func_XXXXXXXX` for functions, `D_XXXXXXXX` for globals, `unkXX` for members, and the hex mask for a flag. A wrong name costs more than no name.

A name of the Ghidra project or of another tool is a candidate, not evidence: it enters the tree once checked against the matched C, with one line saying why. Rename with `scripts/rename_symbols.py` (see "Naming" in `README.md`), which writes `symbols/slus_004.25.txt` and refuses a row without that line. The Sony library functions carry their PsyQ names.

Once the meaning is known:

| Type                 | Style                | Example                           |
| -------------------- | -------------------- | --------------------------------- |
| Local variables      | camelCase            | `scrollX`                         |
| Global variables     | g_PascalCase         | `g_ScriptPc`                      |
| Static variables[^1] | s_PascalCase         | `s_PadActAlign`                   |
| Struct members       | camelCase            | `kxpsCount`                       |
| Struct types         | PascalCase           | `ScriptOpcode`                    |
| Enum types           | PascalCase           | `EntitySteps`                     |
| Enum values          | SCREAMING_SNAKE_CASE | `ENTITY_STEP_0`                   |
| Defines and macros   | SCREAMING_SNAKE_CASE | `SET_BG_COLOR()`, `IS_BAD_PTR(p)` |
| Functions            | PascalCase           | `ScriptThreadRun`                 |
| Files                | snake_case           | `include_asm.h`                   |

[^1]: Including statics inside a function.

The example for enum types only shows the form: the game's enums are anonymous so far (`EMIT_*` in `include/script_native.h`, `SCRIPT_CMP_*` in `include/script.h`, `SELECT_*` in `include/world.h`).

The script opcode handlers follow one scheme, described at the top of `include/script.h`: `ScriptOp` and the action, verb first, with no opcode number (`ScriptOpSetTarget`); `ScriptOpIf` for a test that skips the next instruction; the store first for the operations on one store, with `Imm` or `Reg` for the operand (`ScriptOpRegAddImm`).

Rename an identifier built from a placeholder with it: once `D_8007782C` is `g_ScriptPc`, its macro `D_8007782C_READ8` becomes `SCRIPT_READ8`, and a type `D_X_Node` or a helper `func_X_inline` follows when its global or function is named.

Prefer clear names to short ones.

## Formatting

`make format` applies the repository's `.clang-format` to every `.c` and `.h` file under `src/` and `include/`:

- 4-space indent, no tabs;
- `case` labels at the same indent as their `switch`;
- 80-column limit;
- opening braces on the same line (`if (x) {`);
- the pointer on the type (`s32* var`, not `s32 *var`).

It also adds the SPDX line to any of those files that lacks it, and sorts the declarations in `include/functions.h` and `include/globals.h` by address, dropping duplicates.

clang-format does not enforce these:

- A blank line between declarations and code.
- Initialize a variable in its declaration when the match allows it:

  ```c
  s32 var = 0;

  func();
  ```

- A blank line between `switch` cases.

## Numbers

Use decimal for timers, colours and alpha, and usually for array indexes and sizes.

Use hexadecimal for addresses, bit masks (`& 0x80`), struct offset comments and angles.

## Conditionals and loops

- Always brace conditional and loop bodies, even one-line ones.
- Parenthesize each operand of `&&` or `||` that contains a comparison or a bitwise operator (`(a == b) && !flag`).
- Do not write `== 0` or `!= 0` for flag tests and functions used as booleans.
- Prefer `if`/`else` to an early `return`, except for validation at the top of a function that would otherwise indent the whole body:

  ```c
  if (cond) {
      foo();
  } else {
      bar();
  }
  ```

  rather than

  ```c
  if (cond) {
      foo();
      return;
  }
  bar();
  ```

- Blank lines around a conditional or loop block often help it read.

## Arrays

- Avoid hardcoded array sizes where the declaration can provide them.
- clang-format can lay out initializers oddly; try with and without a trailing comma and keep the clearer one.

## Comments

Names and structure say what the code does. A comment says why, and only when the code cannot. Keep comments short and specific.

- A function whose name does not say what it does (a `func_XXXXXXXX`, for example) may have a one or two line description above its definition. Leave it out when the body is as clear.
- Explain any construction that looks odd but is needed for the match, so that nobody "simplifies" it. Name the instruction or register effect it produces.
- Mark a fake with `// !FAKE:` and say what it fixes; it is open work, not a finished match.
- Mark a bug of the original with `//! @bug` and describe it; continuation lines start with `//!`.
- In the sorted block of `functions.h` and `globals.h`, comment a declaration only with a `//` comment at the end of its line: `make format` stops on any other text between two declarations.
- Code ported from another project keeps its attribution below the SPDX line (`// Ported from <project> <path> (<license>, <copyright>), derived from Sony's PsyQ libraries.`) and is listed in `THIRD_PARTY_NOTICES.md`.

If you are not sure what something does, leave it unnamed and mention the doubt in the pull request.

## Functions

A decompiled function lives in its translation unit (below); `src/functions/<function>.c` holds one only until a unit takes it, and `func_800239D8` is the one left. `src/main.c` lists the units and that file in link order.

The files under `src/game/` and `src/sdk/<library>/` are translation units, one per original module or library object, with the object's data. They are C, or assembly (`.s`) when the original was: a header comment says what the file is, `glabel`/`endlabel` delimit each function and `dlabel`/`enddlabel` each datum (`include/macro.inc`), a branch label is `.L<function>_<n>` unless an upstream source names it, and every address inside the executable is a symbol. A new unit first includes its functions' files from `src/functions/`. Once it matches as a whole, the files are retired: from then on the unit is where its functions are written, and `make match-unit` checks them (`README.md`, "Translation units"). In a retired unit:

- The function bodies are in ROM order, and `src/main.c` has one `INCLUDE_UNIT` line in place of the functions.
- Data only its own functions use is `static`. A common in the original stays a tentative definition.
- A function is `static` only with evidence, such as an inlined copy.
- A helper the original inlined is a `static inline` defined before its first use. If the ROM also has its out-of-line copy and nothing calls it, it is a public `inline` function: GCC 2.8.1 emits that copy at the end of the file (`Approach` and `ClampAbs` in `src/game/physics.c`).
- A game unit declares the data and functions other modules use in its header, `include/<module>.h`.

If the original compiled a function with different flags, declare them in its file with a `// CFLAGS: <flags>` line (see "Per-function compiler flags" in `README.md`). Do not work around a missing flag with inline assembly or other tricks in the C.

## Matching

Matching is byte-oriented: do not change code for style when the change alters the generated assembly. Register allocation, small-data usage, expression order and explicit temporaries can all affect a match.
