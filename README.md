# Wild 9 Decompilation

Matching decompilation of Wild 9 for the Sony PlayStation 1, NTSC-U executable `SLUS_004.25`

[![Code](https://bytematch.dev/plinkr/Wild9-Decompilation.svg?mode=shield&label=Code&measure=matched_code_percent)](https://bytematch.dev/plinkr/Wild9-Decompilation)
[![Functions](https://bytematch.dev/plinkr/Wild9-Decompilation.svg?mode=shield&label=Functions&measure=matched_functions)](https://bytematch.dev/plinkr/Wild9-Decompilation)

<img width="1800" height="841" alt="Wild 9" src="https://github.com/user-attachments/assets/8414f47b-1f38-42c5-b154-d4ccd9990c5a" />

## Overview

The project rewrites the Wild 9 executable (MIPS R3000A machine code) as C source that compiles to the same bytes as the original.

`src/main.c` lists the translation units in link order, one `INCLUDE_UNIT` line each, and the one function that still has its own file under `src/functions/`. The hand-written assembly of the original (`config/handwritten_functions.txt`) is assembly here too, in `.s` units; everything else is C. The executable holds three kinds of code, each built with its own toolchain (see [Pipelines](#pipelines)): the game, the Sony PsyQ 4.2 library and the library's LIBSN objects.

Two images are built and compared with `SLUS_004.25`:

- `make relink` links the translation units and the header, all from `src/`, into a new executable. This is the gate. The original is only needed to compare the result.
- `make build` patches each C function's bytes over an image assembled from the disassembly, as a per-function check.

What is not done yet:

- `make build` and the checks of one function or unit (`make match`, `make match-unit`, objdiff) still take the original addresses and the assembly to compare with from the disassembly.
- The boundaries of some modules, and the module of some variables (`src/game/shared.c`), are not known.
- A few functions keep a `// !FAKE:` workaround (`grep -rl '!FAKE' src` lists them).

Progress is published on [decomp.dev](https://decomp.dev/plinkr/Wild9-Decompilation) and [bytematch.dev](https://bytematch.dev/plinkr/Wild9-Decompilation). For a playable native PC recompilation, see [Wild 9 Recomp](https://github.com/plinkr/Wild9Recomp).

This repository is not a playable game. It contains no game executable or other copyrighted data; you need your own copy of the game to build it.

## Requirements

An x86_64 Linux host with:

```bash
# Debian or Ubuntu
sudo apt install git make python3 python3-venv curl binutils zstd perl diffutils clang-format

# Arch Linux, Manjaro or CachyOS
sudo pacman -S git make python curl binutils zstd perl diffutils clang
```

`curl`, `ar` (binutils) and `tar` with zstd fetch and unpack the toolchain, `perl` edits splat's linker script, `cmp` (diffutils) compares the images and `clang-format` serves `make format`. The compilers and the MIPS binutils themselves are downloaded into the tree by `make toolchain`; [docs/TOOLCHAIN.md](docs/TOOLCHAIN.md) installs them by hand.

`make promote`, `make objdiff-report` and the pre-commit hook also need `objdiff-cli` in `PATH`, from the [objdiff releases](https://github.com/encounter/objdiff/releases). Building and verifying do not.

The original executable, from your own NTSC-U copy of the game, goes to `iso/us/SLUS_004.25`:

```text
Size:    425984 bytes
SHA-1:   1dac75ee3a0ef5a62e025a85183076fa1a6cf824
SHA-256: ab280169ed52906589b8353a00c5cb4e9851da21d1023c98569de51958a44012
```

The Makefile only checks that the file exists; splat stops on a SHA-1 that differs from the one in `config/slus_004.25/splat.yaml`.

## Setup

```bash
git clone --recursive https://github.com/plinkr/Wild9-Decompilation.git
cd Wild9-Decompilation
make install
mkdir -p iso/us
cp /path/to/SLUS_004.25 iso/us/SLUS_004.25
make
make verify
make relink
```

`make verify` and `make relink` each end with `MATCH` when their image is identical to the original.

- `make install` creates `.venv` and installs the pinned `requirements.txt` (splat64, spimdisasm and the dependencies of asm-differ). Every rule runs its scripts with `.venv/bin/python`, except `make format` and `make sort-declarations`, which use `python3`.
- `make` installs the toolchain when it is missing (`make toolchain`), disassembles the executable (`make split`) and builds `build/SLUS_004.25` (`make build`).
- If you cloned without `--recursive`, run `make tools` to initialize the submodules. The build needs `tools/maspsx`, a fork that adds ASPSX `nop` placements; the others are decompilation aids.

`make toolchain` downloads GCC 2.8.1 PSX and GCC 2.7.2 PSX (`decompals/old-gcc` release `0.17`), the Cygnus GCC 2.7.2 snapshot `pre970318` (`sozud/psy-q-compilers` release `v1.0.0`) and the Ubuntu Noble packages of GNU binutils 2.42 for `mipsel-linux-gnu`, checks the SHA-256 of every download and extracts everything into `tools/toolchain/`. `make check-toolchain` reports which parts are present.

The Makefile puts the private binutils in `PATH` for its recipes; to use them in your shell, run `source scripts/binutils-env.sh`.

### Original executable

`scripts/extract_psx_exe.py` (run by hand) extracts the boot executable from a Redump-style `.cue`/`.bin` or a 2048-byte-sector ISO by following `SYSTEM.CNF`:

```bash
mkdir -p iso/us
python3 scripts/extract_psx_exe.py "/path/to/Wild 9 (USA).cue" iso/us/SLUS_004.25
sha1sum iso/us/SLUS_004.25
```

An executable extracted another way, for example with DuckStation's disc browser, works as well.

## Build

```bash
make split            # splat: asm/800.s, asm/header.s, asm/data/, linker/; then one file per function
make original-verify  # assemble the disassembly alone into build/SLUS_004.25.original and compare it
make build            # build/SLUS_004.25: the reference image with every C function patched in
make verify           # compare build/SLUS_004.25 with the original
make relink           # link build/relink/SLUS_004.25 from the units and compare it
make shift-test       # relink with padding inserted and check that every reference moved
make match-unit       # link each translation unit in its ROM range and compare it
```

`make split` runs splat on `config/slus_004.25/splat.yaml`, then `scripts/split_800_functions.py` writes each function to `asm/nonmatchings/main/<function>.s`. Their stamps are `build/.splat.stamp` and `build/.split-functions.stamp`: editing `splat.yaml` or `symbols/slus_004.25.txt` reruns both (see [Naming](#naming)). splat also rewrites `include/include_asm.h`; the recipe puts the repository's copy back.

`make original-verify` links the disassembly with no C. It proves the disassembly and the toolchain before any C is involved, and its ELF gives the per-function steps the original addresses.

`make build` copies that reference image and, for every function `src/main.c` includes as C, runs `make match` and writes the function's bytes at its ROM offset. The functions of a translation unit whose files are retired keep the reference bytes there: `make match-unit` and `make relink` check them.

`make relink` links the header (`src/header.s`) and the units in the order of `src/main.c`, which is the original link order. `scripts/link_units.py` writes the linker script: sections in that order, the alignment the original linker gave them, and the commons in the order of `config/commons.txt`. It reads neither the original nor its disassembly. The output is padded to a 2048-byte boundary and compared with the original.

`make shift-test` relinks with `SHIFT_BYTES` zero bytes (default 16) before `SHIFT_AT` (default `firstfile`; a symbol at the start of a unit's section, the first `config/unit_labels.txt` label of a unit, or a common) and checks that every symbol and reference after it moved, that every `%gp_rel` access still reaches its target and that the header follows. It lists the references the linker cannot move (`scripts/shift_test.py`). Use a multiple of 16: the sections of the Sony library and the `.bss` variables are aligned to 16, so a smaller shift does not move them all by the same amount.

Every C object depends on every header under `include/`, so a header change rebuilds every function on the next `make build`, `make verify` or `make relink`; `make match` rebuilds only its function. Nothing tracks the files of `tools/maspsx`: after changing maspsx, remove `build/functions/` and `build/units/`.

### Translation units

A translation unit is one source file per original object: `src/sdk/<library>/<object>` for the Sony library or `src/game/<module>` for the game, `.c` or, for the hand-written code, `.s`. `UNITS` in the `Makefile` is every unit of `src/main.c`. With a shorter list `make relink` takes the rest from the disassembly (`scripts/gen_link_script.py`): each unit then replaces the functions and data labels it defines, and the anonymous literals and jump tables (`jtbl_` labels) `config/unit_labels.txt` assigns to it. `src/sdk/` units build with the Sony library toolchain, `src/sdk/libsn/` units with LIBSN's and `src/game/` units with the game's.

A C unit defines its object's data and goes through two stages:

1. It includes its functions' files from `src/functions/`, which stay the per-function check (`make match`, `make verify`, the objdiff report). Its data is global: the function files still build on their own against the externs in `include/globals.h`.
2. Once it matches as a whole, its function files are retired: the unit holds the bodies in ROM order, the data only its functions use is `static` (a common stays a tentative definition) and leaves `globals.h`, a game unit's API (the data and functions other modules use) moves to `include/<module>.h` (`frame.h`, `lines.h`, `main.h`; `game/pad` has no header yet), and `src/main.c` has one `INCLUDE_UNIT("<unit>");` line in place of the functions. `make build` and `make verify` no longer cover them; `make match-unit` and `make relink` do, and objdiff counts the unit as one entry. Every unit is at this stage.

Four units are not original objects as far as is known: `game/shared` (the commons whose module is not known), `game/sine_table`, `game/zero_block` (a 4 KB gap in the code) and, by its boundaries, `game/blend`, which follows the one function file left.

A tentative definition (`s32 g_FileReadFlags;`) stays a common in the unit's object, as the original assembler left it: `scripts/prepare_function_asm.py` drops the storage maspsx gives it and emits `.comm`. Two units may define the same common (`g_FileReadFlags` in `game/cd` and `game/music`, which both reach it through `$gp`); `scripts/link_units.py` gives it one address, in the order of `config/commons.txt`, and `make match-unit` places it at its original address like an undefined symbol.

`make match-unit UNIT=game/pad` compiles the unit, links it alone at its ROM range (its `.text` where its first symbol lies in the original, each data section at the address of the symbols it defines, a section with no symbol at its jump tables or `unit_labels.txt` label) and compares its code and initialized data with the original, after checking that every function and data symbol lies at its original address. On a mismatch it prints a verdict and the first differing bytes for each function. Without `UNIT` it checks every unit. A unit of commons only (`game/shared`) has nothing to compare and prints `MATCH`; `make relink` checks it.

```bash
make match-unit UNIT=sdk/libetc/vmode  # one unit
make relink UNITS=                     # no unit: function files, and the assembly of retired units' functions
make relink UNITS="sdk/libetc/vmode"   # only the listed units
```

#### Module map

`config/game_modules.txt` divides the game code into its original modules: one line per module with its first and last function, its file, a certainty (`proven`, `bounded` or `open`) and the evidence. Its header defines the format. `config/sdk_objects.txt` lists the PsyQ objects of the library.

Nothing in the image names the game's modules. `scripts/module_bounds.py` derives their boundaries from what the image keeps: small data reached through `$gp` only in the module that defines it, the link order of `.sdata` and of the `.lcomm` statics, literals pooled per module, the alignment of jump tables, the handwritten code and the 4 KB zero block. Its docstring states each rule.

```bash
.venv/bin/python scripts/module_bounds.py map          # fewest module starts and the window of each
.venv/bin/python scripts/module_bounds.py constraints  # every constraint and its evidence
.venv/bin/python scripts/module_bounds.py check        # validate config/game_modules.txt
.venv/bin/python scripts/module_bounds.py test         # make match-unit on the unit of each module
.venv/bin/python scripts/module_bounds.py candidate FIRST LAST  # print a temporary unit for a range of functions
.venv/bin/python scripts/module_bounds.py sdk          # library padding and data per object
```

`candidate` is for a range whose functions still have their files in `src/functions/`, and `test` builds such a unit for a module that has none; every C module of the game has its unit now. A candidate unit includes those files and defines the small data they reach through `$gp`, declared as in `include/globals.h` or in the header of the retired module that holds it now (a common another module also defined, as `g_FileReadFlags` in `cd.h`). `test` cannot settle a boundary that is only `bounded` to a window of functions: a function that reaches no small data matches on either side.

## Matching

`make match-unit` checks a function inside its unit ([Translation units](#translation-units)). `make match` is for a function that has its own file under `src/functions/`, which only `func_800239D8` does: it builds the function and compares it, with its jump tables and the data its file defines, with the original:

```bash
make match FUNCTION=func_800239D8
```

```text
func_800239D8: MATCH
```

A mismatch prints `MISMATCH` and the first differing bytes: offset in the function counted from 1, original byte, built byte, in decimal. To compare instructions, disassemble the built object and read it next to `asm/nonmatchings/main/<function>.s`:

```bash
source scripts/binutils-env.sh
mipsel-linux-gnu-objdump -dr build/functions/func_800239D8.o
```

`make objdiff-config` writes `objdiff.json`, the project file of [objdiff](https://github.com/encounter/objdiff), which shows each function next to its target. `tools/m2c` gives a first draft to rewrite, not source to keep:

```bash
.venv/bin/python tools/m2c/m2c.py -t mipsel-gcc-c asm/nonmatchings/main/DrawSyncGpuTime.s
```

`tools/asm-differ` and `tools/decomp-permuter` are available as submodules; the repository does not configure them.

### Working on a function

1. Edit the function in its unit, `src/game/<module>.c` or `src/sdk/<library>/<object>.c`. Follow [docs/STYLE.md](docs/STYLE.md); shared declarations live in the headers (prototypes in `include/functions.h`, globals in `include/globals.h`, game types in `include/decomp.h`, the API of a retired game unit in `include/<module>.h`, Sony's in `include/psyq/`).
2. Run `make match-unit UNIT=<unit>` until it prints `MATCH` (`make match FUNCTION=<function>` for a function file).
3. Before committing, run:

   ```bash
   make format
   make check-prototypes
   make validate
   make verify
   make match-unit
   make relink
   ```

   `make format` applies `.clang-format`, adds the SPDX line where it is missing and sorts the declarations of `functions.h` and `globals.h`; it must not change the generated code. `make c` compiles `src/main.c` as one translation unit to check that the functions compile together; its object is not linked.

`make promote FUNCTION=<function>` is for a function `src/main.c` includes as `INCLUDE_ASM`; none is left. It matches the function file, checks it with `make validate`, replaces the `INCLUDE_ASM` line with `#include "functions/<function>.c"`, then runs `make check-prototypes`, `make c`, `make build`, `make verify`, `make relink` and `make objdiff-report`. If a step fails, it restores `src/main.c`.

`make validate` checks every function file and C translation unit against the source policy (`scripts/validate_source.py`): no inline assembly that emits instructions, no assembler directives, no fixed offsets and, in game code, no cast of a member's address to another type; a function file defines one function. `make validate FUNCTION=<function>` or `UNIT=<unit>` checks one. It reports the files listed in `VALIDATE_ACCEPTED` in the `Makefile` (a function, or a unit by its path under `src/`), whose instruction assembly the maintainer accepted, without failing; a function listed there stays accepted once its unit holds it, as long as the unit's instruction assembly lies in accepted functions only (`MemMove` in `game/cdd`). `make check-prototypes` compares the prototypes of `include/functions.h` and of the unit headers in `PROTOTYPE_HEADERS` (`Makefile`) with the definitions in `src/functions/` and in the units.

### Pipelines

`scripts/layout.py` decides which toolchain builds a function (`.venv/bin/python scripts/layout.py toolchain <function>` prints it): everything from `_bu_init` (`0x800571C4`) on is the Sony library, everything before it is game code, and the `LIBSN.LIB` objects of `config/sdk_objects.txt` (`PCopen` to `__do_global_dtors`, `PCread` to `_SN_write`) form a third class. `scripts/psyq_map.py map` (run by hand) lists the library's objects and function names from `tools/psx_psyq_signatures`; `map --objects > config/sdk_objects.txt` regenerates that file.

Game units:

```text
src/game/<module>.c
    -> cpp of GCC 2.8.1 PSX
    -> GCC 2.8.1 PSX, -O2 -G8 -fno-builtin
    -> scripts/prepare_function_asm.py: maspsx (ASPSX 2.67), one section per
       data object
    -> GNU as 2.42, -O1 -G0
    -> scripts/match_unit.py: link at the original address and compare
```

Sony library units:

```text
src/sdk/<library>/<object>.c
    -> cpp of GCC 2.8.1 PSX
    -> cc1 of GCC cygnus-2.7.2 pre970318, -O2 -G0 -fno-builtin
    -> scripts/prepare_sdk_asm.py: `move` as `addu`, `div`/`rem` expanded
       as the original assembler did
    -> GNU as 2.42 in reorder mode, -O2 -G0, no maspsx
    -> scripts/match_unit.py
```

LIBSN units (`sdk/libsn/read` and `sdk/libsn/write`, which hold `PCread` and `PCwrite`):

```text
src/sdk/libsn/<object>.c
    -> cpp of GCC 2.8.1 PSX
    -> cc1 of GCC 2.7.2 PSX, -O2 -G0 -fno-builtin
    -> scripts/prepare_function_asm.py and maspsx, no small data
    -> GNU as 2.42, -O1 -G0
    -> scripts/match_unit.py
```

In game code only the small data a file defines is reached through `$gp`, as in the original: a function file that needs `$gp` for a variable has to define it, or be built as part of its unit.

An assembly unit is only assembled, with the assembler flags of its directory. A function file under `src/functions/` goes through the steps of the toolchain its address selects, with `scripts/link_function.py` and `scripts/match_function.py` in place of `scripts/match_unit.py`.

GNU as pads each section of a Sony library unit to 16 bytes, which is the padding between the library's objects in the original. A function file of the library is assembled with `-no-pad-sections`, since it is compared alone.

Sony shipped the library prebuilt. Its compiler fills branch delay slots itself but leaves the `jr $ra` slot and global addressing to the assembler, so the library's `jr $ra` slots, `$at` addressing and load-delay `nop` placement differ from the game code. LIBSN is SN Systems' library, built like a game: the stock GCC 2.7.2 leaves empty a branch delay slot that the other two compilers fill, and ASPSX never fills the slot of `jr $ra`.

`-fno-builtin` keeps calls to the library's `memcpy`, `strcpy`, `strlen` and the like as calls.

### Naming

A symbol keeps its placeholder until there is evidence for a name ([docs/STYLE.md](docs/STYLE.md), "Naming"): `func_XXXXXXXX` for a function or an entry point, `D_XXXXXXXX` for a data object, a type named after its global or function (`D_8007C788_Pad`), `unkXX` for a member. The Sony library functions carry their PsyQ names.

`symbols/slus_004.25.txt` holds every name the image has, and splat writes them into the disassembly. A function is `type:func`, an entry point inside a function `type:label`, and a data object or a bss symbol has no type (splat accepts no data type there):

```text
ScriptThreadRun = 0x8003BDAC; // type:func
BlendKeyRotQuarter = 0x8002445C; // type:label
g_ScriptPc = 0x8007782C;
```

An entry point that C code takes the address of (`BlendKeyRotQuarter`, 0xC bytes into the hand-written `BlendKeyRotThreeQuarters`) is a `type:label` line even before it has a name: `scripts/split_800_functions.py` makes it a global label of its function's file. Every script finds an address from this file and from splat's output, never from a name's digits: a stale name fails `make match` instead of resolving to its old address. A function file that defined an object splat never labels would place it by the address in its name; none is left since the camera unit took `CameraSwayTick`'s tables.

Rename with one command, a batch at a time:

```bash
.venv/bin/python scripts/rename_symbols.py batch.csv --dry-run
.venv/bin/python scripts/rename_symbols.py batch.csv
```

The CSV has the columns `old,new,kind,evidence`, one row per name; `kind` is `func`, `label`, `data`, `type`, `member` (`Type.member`, when that member name is declared once) or `macro`. The script refuses a row without evidence, a new name already in the tree, `main` (a directory in every `asm/nonmatchings/main` path) and a batch that would leave the old name anywhere, including an identifier built from it (`D_8007782C_READ8` needs a row of its own). Then it writes `symbols/slus_004.25.txt`, moves `src/functions/<old>.c`, replaces the word in the files git tracks in `src/`, `include/`, `config/`, `docs/`, `scripts/`, the `Makefile` and this file (`git add` a new unit before renaming its symbols), formats the C it changed, splits again and checks that splat no longer writes the old name. Run the gates after each batch: `make relink`, `make relink UNITS=`, `make verify`, `make match-unit`, `make shift-test`, `make validate`, `make check-prototypes`.

`scripts/naming_report.py` prints how many game and library functions, `globals.h` externs, data the units define, and types and members of `decomp.h` and the game units' headers have a name.

### Per-function compiler flags

A function the original compiled with different flags declares them in its own C file, on a line of its own:

```c
// CFLAGS: <flag>
```

The flags apply to every build of the function's own object, `build/functions/<function>.o`, which `make match`, `make build`, `make verify` and `make relink` use. `src/main.c` (`make c`) and the translation units of `UNITS` compile whole and ignore them. Only flags listed in `FUNCTION_CFLAGS_ALLOWED` in the `Makefile` are accepted; any other stops the build.

No function uses a flag and the allowed list is empty. Add a flag only when the C is already right and the flag is the only remaining difference, verified by matching with and without it.

### Progress categories

`scripts/generate_objdiff_config.py` puts every function in the `main` category and in one of:

- `game`: game code, before `0x800571C4`.
- `sdk`: the Sony library, including LIBSN, from `_bu_init` (`0x800571C4`) on.

Functions listed in `config/handwritten_functions.txt` were hand-written assembly in the original (BIOS call stubs, vector jumps, GTE helpers with fixed registers, trapping arithmetic). Their source is the assembly of their unit (`src/<unit>.s`), which is also tagged `handwritten`; the script stops if one of them is in a C unit or has a file in `src/functions/`. Add a function there only when the assembly proves it cannot come from the compiler, with the reason on its line.

A translation unit whose function files are retired is one entry, `main/<unit>`: its base is the unit object and its target the assembly of its functions in ROM order, so each function still counts once. It counts as complete when `make relink` links it (it is in `UNITS`). A unit with data only has no entry. The functions that still have their own file are matched, not complete.

`make objdiff-report` writes `.decomp/report.json` and prints the totals of each category.

## Project structure

```text
src/main.c                   The translation units in link order (INCLUDE_UNIT)
src/header.s                 The PS-X EXE header
src/functions/               One C file per decompiled function not yet in a unit
src/sdk/, src/game/          Translation units: C, and assembly where the original was
include/                     types.h, decomp.h (game types), functions.h, globals.h,
                             game unit headers (frame.h, lines.h), helper headers
                             (gte.h, prim.h, rotate.h),
                             psyq/ (Sony's declarations),
                             include_asm.h and *.inc (written by splat)
config/
  commons.txt                The order of the commons (make relink)
  handwritten_functions.txt  Functions whose source is assembly, with the reason
  data_aliases.txt           Second names of data objects (make relink)
  game_modules.txt           The game's modules (scripts/module_bounds.py)
  sdk_objects.txt            The PsyQ objects (scripts/psyq_map.py map --objects)
  unit_labels.txt            Literals and jump tables a translation unit replaces
  slus_004.25/splat.yaml     splat configuration and expected SHA-1
  slus_004.25/toolchain.json Toolchains and flags, for reference (no rule reads it)
symbols/slus_004.25.txt      Names of functions, entry points and data objects
undefined_*_auto.txt         Symbol definitions written by splat
scripts/                     Build scripts; each one's docstring says what it does
tools/                       Submodules: maspsx, m2c, m2ctx, asm-differ,
                             decomp-permuter, mipsmatch, psx_psyq_signatures
docs/                        STYLE.md, TOOLCHAIN.md, REPOSITORY.md
.decomp/report.json          objdiff progress report
.githooks/pre-commit         Regenerates the report on commit
.github/workflows/           Validates the report and uploads it for decomp.dev
requirements.txt             Pinned Python dependencies
compile_flags.txt            Flags for clangd and clang-tidy
```

Generated and untracked:

```text
iso/us/SLUS_004.25           The original executable (you provide it)
asm/, linker/                Disassembly and splat's linker script (make split)
build/                       Build outputs (every build target)
objdiff.json                 objdiff project file (make objdiff-config)
.venv/                       Python environment (make install)
tools/toolchain/             Compilers and binutils (make toolchain)
config/slus_004.25/SLUS_004.25.sha1, .sha256   Checksums (make fingerprint)
```

## Other commands

`make help` lists the main targets. Not covered above:

```bash
make info              # print the PS-X EXE header (scripts/inspect_psx_exe.py)
make versions          # print the Python, splat and spimdisasm versions
make generate-includes # rewrite src/main.c with INCLUDE_ASM for every function: discards its list of units
make clean             # remove build/ and asm/nonmatchings/main/
make distclean         # also remove .venv
```

## Contributing

- Follow [docs/STYLE.md](docs/STYLE.md): typed members instead of fixed offsets, names only on evidence, `// !FAKE:` on every workaround.
- Write a function in its translation unit, in ROM order. `src/functions/` holds one file per function that no unit has taken yet.
- Run the commands of [Working on a function](#working-on-a-function) before opening a pull request; `make relink` must print `MATCH`.
- `.githooks/pre-commit` regenerates and stages `.decomp/report.json` when a commit touches `src/`, `include/`, `asm/`, `Makefile`, `config/` or `scripts/`. Enable it with `git config core.hooksPath .githooks`; it needs `objdiff-cli`.
- Never commit game executables, disc images, extracted assets, generated assembly or build outputs ([docs/REPOSITORY.md](docs/REPOSITORY.md)).

## Join the Wild 9 Community

Looking for other people who love this 90s classic? Join the [Wild 9 Discord server](https://discord.gg/K6rAR5SH3)!

It's a place where fans can share knowledge, speedrunning strategies and guides, discover secrets, discuss glitches, explore lost media, and keep the Wild 9 community alive.

**Note:** This is an independent community server, not owned or managed by me. It has been around since before the Wild9Recomp and Wild9-Decompilation projects began. Everyone is welcome, whether you're a speedrunner, a casual player, or simply a fan of the game.

## License

The project's source code, scripts, configuration and documentation are licensed under the GNU Affero General Public License version 3 or later; see [LICENSE.md](LICENSE.md). Code taken from other decompilation projects is listed with its license in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

The Wild 9 executable, disc data, artwork, audio and other game assets are copyrighted by their rights holders and are not licensed by this project. The Wild 9 (c) 1998 Shiny.
