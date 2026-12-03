# Wild 9 decompilation style guide

## Types

Use the types from `include/types.h` (`u8`, `s8`, `u16`, `s16`, `u32`, `s32`) instead of `char`, `short`, `int` and their `signed`/`unsigned` forms. Declarations of Sony's PsyQ libraries in `include/psyq/` keep Sony's own types.

`types.h` has no `bool`: a function that returns 0 or 1 returns `s32`.

Write structs as `typedef`s.

### Typed members, never fixed offsets

Reach every field through a typed member, never through a cast and an offset:

```c
s32 r = *(s32*)((u8*)obj + 0x58); // wrong
s32 r = obj->unk58;               // right
```

`M2C_FIELD`, `*(T*)((u8*)p + 0x10)` and a constant index into a `void*` or `s32*` (`((s32*)obj)[4]`) all break the rule, and `// !FAKE:` does not excuse them. Indexing an array or walking a buffer (`p[i]`, `*p++`) is not a fixed offset. The one exception is `include/prim.h`, whose helpers store a word or halfword over byte members of a PsyQ primitive; use those helpers instead of writing the cast.

A cast at a use site usually means a wrong declaration: fix the member, the global or the prototype instead.

### Declaring a type

- Declare each type once. Before adding one, search `include/` and the functions that use the same pointer or global, and extend the existing type.
- Game types live in `include/decomp.h`, Sony's in `include/psyq/`, never in a `.c` file.
- One member per line, each with its hex offset comment (`/* 0x10 */`). The load and store instructions (`lb`, `lbu`, `lh`, `lhu`, `lw`) give the width and signedness.
- Name an unknown member `unkXX` and an unknown range `u8 padXX[n]`, after its hex offset. Name a type after its global or function (`D_80077B14_Node`) until its meaning is known.

## Naming

Give a name only on evidence: a string in the binary, a PsyQ symbol, an upstream source, or behaviour you verified. Without it keep the placeholders: `func_XXXXXXXX` for functions, `D_XXXXXXXX` for globals, `unkXX` for members, and the hex mask for a flag. A wrong name costs more than no name.

A function keeps its `func_XXXXXXXX` name until `symbols/slus_004.25.txt` names it (see "Matching" in `README.md`); the Sony library functions carry their PsyQ names.

Once the meaning is known:

| Type                 | Style                | Example                  |
| -------------------- | -------------------- | ------------------------ |
| Local variables      | camelCase            | `entityRotation`         |
| Global variables     | g_PascalCase         | `g_SettingsSoundMode`    |
| Static variables[^1] | s_PascalCase         | `s_ZeroVec`              |
| Struct members       | camelCase            | `hitboxWidth`            |
| Struct types         | PascalCase           | `RoomHeader`             |
| Enum types           | PascalCase           | `EntitySteps`            |
| Enum values          | SCREAMING_SNAKE_CASE | `ENTITY_STEP_0`          |
| Defines and macros   | SCREAMING_SNAKE_CASE | `PAD_UP`, `GET_PLAYER(x)`|
| Functions            | PascalCase           | `UpdateAccel`            |
| Files                | snake_case           | `include_asm.h`          |

[^1]: Including statics inside a function.

Prefer clear names to short ones.

## Formatting

`make format` applies the repository's `.clang-format`:

- 4-space indent, no tabs;
- `case` labels at the same indent as their `switch`;
- 80-column limit;
- opening braces on the same line (`if (x) {`);
- the pointer on the type (`s32* var`, not `s32 *var`).

It also adds the SPDX line to any C file or header that lacks it and sorts the declarations in `functions.h` and `globals.h`.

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

Use hexadecimal for addresses, bit masks (`& 0x80`), struct offset comments and angles (the code itself mixes round hex, round decimal and degrees).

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

- A function whose name does not say what it does (most are still `func_XXXXXXXX`) may have a one or two line description above its definition. Leave it out when the body is as clear.
- Explain any construction that looks odd but is needed for the match, so that nobody "simplifies" it. Name the instruction or register effect it produces.
- Mark a fake with `// !FAKE:` and say what it fixes; it is open work, not a finished match.
- Mark a bug of the original with `//! @bug` and describe it.
- Code ported from another project keeps its attribution after the SPDX line (`// Ported from <project> <path> (<license>, <copyright>), ...`) and is listed in `THIRD_PARTY_NOTICES.md`.

If you are not sure what something does, leave it unnamed and mention the doubt in the pull request.

## Functions

Each decompiled function lives in `src/functions/<function>.c`. `src/main.c` includes the matched functions in original address order; unmatched functions stay as `INCLUDE_ASM` entries at the same position.

If the original compiled a function with different flags, declare them in its file with a `// CFLAGS: <flags>` line (see "Per-function compiler flags" in `README.md`). Do not work around a missing flag with inline assembly or other tricks in the C.

## Matching

Matching is byte-oriented: do not change code for style when the change alters the generated assembly. Register allocation, small-data usage, expression order and explicit temporaries can all affect a match.
