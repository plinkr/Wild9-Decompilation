# Wild 9 Decompilation

Matching decompilation of Wild 9 for the Sony PlayStation 1, NTSC-U executable `SLUS_004.25`

[![Code](https://bytematch.dev/plinkr/Wild9-Decompilation.svg?mode=shield&label=Code&measure=matched_code_percent)](https://bytematch.dev/plinkr/Wild9-Decompilation)
[![Functions](https://bytematch.dev/plinkr/Wild9-Decompilation.svg?mode=shield&label=Functions&measure=matched_functions)](https://bytematch.dev/plinkr/Wild9-Decompilation)

<img width="1800" height="841" alt="Wild 9" src="https://github.com/user-attachments/assets/8414f47b-1f38-42c5-b154-d4ccd9990c5a" />

## Overview

The project rewrites the Wild 9 executable (MIPS R3000A machine code) as C source that compiles to the same bytes as the original.

`src/main.c` lists every function in ROM order: an `#include` of its C file under `src/functions/`, an `INCLUDE_ASM` entry that assembles its disassembly, or the `INCLUDE_UNIT` line of its translation unit. Every function except the hand-written assembly listed in `config/handwritten_functions.txt` is in C. The executable holds three kinds of code, each built with its own toolchain (see [Pipelines](#pipelines)): the game, the Sony PsyQ 4.2 library and the library's LIBSN objects.

Two images are built and compared with `SLUS_004.25`:

- `make relink` links the translation units, one object per remaining function, the header and the data into a new executable. This is the gate.
- `make build` patches each C function's bytes over an image assembled from the disassembly, as a per-function check.

What is not done yet:

- Most of the Sony library is still linked as one object per function. The translation units in `UNITS` (see [Translation units](#translation-units)) rebuild an original object whole: every C module of the game, the C of LIBETC and LIBC2 and a few other library objects.
- The data segment is still assembled from the disassembly of the original (`asm/data/`). Only the translation units and a few function files define their data in C.
- A few functions keep a `// !FAKE:` workaround (`grep -rl '!FAKE' src` lists them).

Progress is published on [decomp.dev](https://decomp.dev/plinkr/Wild9-Decompilation). For a playable native PC recompilation, see [Wild 9 Recomp](https://github.com/plinkr/Wild9Recomp).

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

splat overwrites the tracked `include/include_asm.h` with its own template whenever it runs. Restore it before committing:

```bash
git checkout -- include/include_asm.h
```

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
make relink           # link build/relink/SLUS_004.25 from per-function objects and units and compare it
make shift-test       # relink with padding inserted and check that every reference moved
make match-unit       # link each translation unit in its ROM range and compare it
```

`make split` runs splat on `config/slus_004.25/splat.yaml`, then `scripts/split_800_functions.py` writes each function to `asm/nonmatchings/main/<function>.s`. Their stamps are `build/.splat.stamp` and `build/.split-functions.stamp`: editing `splat.yaml` or `symbols/slus_004.25.txt` reruns both (see [Naming](#naming)). splat also rewrites `include/include_asm.h`; the recipe puts the repository's copy back.

`make original-verify` links the disassembly with no C. It proves the disassembly and the toolchain before any C is involved, and its ELF gives the per-function steps the original addresses.

`make build` copies that reference image and, for every function `src/main.c` includes as C, runs `make match` and writes the function's bytes at its ROM offset. The functions of a translation unit whose files are retired keep the reference bytes there: `make match-unit` and `make relink` check them.

`make relink` links, in ROM order, the C object of every promoted function, the assembly object of every `INCLUDE_ASM` entry, the translation units of `UNITS`, the header (`scripts/prepare_header.py` turns its entry point and `.text` size into symbols) and the data segment split into one section per object (`scripts/split_data.py`, `config/data_aliases.txt`). `scripts/gen_link_script.py` writes the linker script. The output is padded to a 2048-byte boundary and compared with the original.

`make shift-test` relinks with `SHIFT_BYTES` zero bytes (default 16) before `SHIFT_AT` (default `firstfile`; a function, the first function of a unit, an entry point or a data label with a section of its own, by its current name; a bss symbol past the last `.sbss` label cannot take padding and moves with it) and checks that every symbol and reference after it moved, that every `%gp_rel` access still reaches its target and that the header follows. It lists the references the linker cannot move (`scripts/shift_test.py`).

Every C object depends on every header under `include/`, so a header change rebuilds every function on the next `make build`, `make verify` or `make relink`; `make match` rebuilds only its function. Nothing tracks the files of `tools/maspsx`: after changing maspsx, remove `build/functions/` and `build/units/`.

### Translation units

A translation unit is one C file per original object: `src/sdk/<library>/<object>.c` for the Sony library or `src/game/<module>.c` for the game. `make relink` links each unit listed in `UNITS` in the `Makefile` in place of the functions and data labels it defines, and of the anonymous literals and jump tables (`jtbl_` labels) `config/unit_labels.txt` assigns to it. A string literal GCC puts in an initialized section after a named object stays in that object's section, so it covers the labels splat gave those literals (the main module's short strings in `.sdata`). Its functions must be consecutive in the ROM: the unit's `.text` takes the place of its first function. `src/sdk/` units build with the Sony library toolchain, `src/sdk/libsn/` units with LIBSN's and `src/game/` units with the game's.

A unit defines its object's data in C and goes through two stages:

1. It includes its functions' files from `src/functions/`, which stay the per-function check (`make match`, `make verify`, the objdiff report). Its data is global: the function files still build on their own against the externs in `include/globals.h`.
2. Once it matches as a whole, its function files are retired: the unit holds the bodies in ROM order, the data only its functions use is `static` (a common stays a tentative definition) and leaves `globals.h`, a game unit's API (the data and functions other modules use) moves to `include/<module>.h` (`frame.h`, `lines.h`, `main.h`; `game/pad` has no header yet), and `src/main.c` has one `INCLUDE_UNIT("<unit>");` line in place of the functions. `make build` and `make verify` no longer cover them; `make match-unit` and `make relink` do, and objdiff counts the unit as one entry. Every unit of `UNITS` is at this stage, with one exception for data: the compressed table of `sdk/libpress/build`, a binary blob, still comes from the disassembly.

A tentative definition (`s32 g_FileReadFlags;`) stays a common in the unit's object, as the original assembler left it: `scripts/prepare_function_asm.py` drops the storage maspsx gives it and emits `.comm`. Two units may define the same common (`g_FileReadFlags` in `game/cd` and `game/music`, which both reach it through `$gp`); the link resolves it to one address, the data label of the image that holds it or, past the image, the bss symbol `gen_link_script.py` defines, and `make match-unit` places it at its original address like an undefined symbol.

`make match-unit UNIT=game/pad` compiles the unit, links it alone at its ROM range (its `.text` at its first function, each data section at the address of the symbols it defines, a section with no symbol at its jump tables or `unit_labels.txt` label) and compares its code and initialized data with the original, after checking that every function and data symbol lies at its original address. On a mismatch it prints a verdict and the first differing bytes for each function. Without `UNIT` it checks every unit.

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

To build one function and compare it, with its jump tables and the data its file defines, with the original:

```bash
make match FUNCTION=CdRead
```

```text
CdRead: MATCH
```

A mismatch prints `MISMATCH` and the first differing bytes: offset in the function counted from 1, original byte, built byte, in decimal. To compare instructions, disassemble the built object and read it next to `asm/nonmatchings/main/<function>.s`:

```bash
source scripts/binutils-env.sh
mipsel-linux-gnu-objdump -dr build/functions/CdRead.o
```

`make objdiff-config` writes `objdiff.json`, the project file of [objdiff](https://github.com/encounter/objdiff), which shows each function next to its target. `tools/m2c` gives a first draft to rewrite, not source to keep:

```bash
.venv/bin/python tools/m2c/m2c.py -t mipsel-gcc-c asm/nonmatchings/main/DrawSyncGpuTime.s
```

`tools/asm-differ` and `tools/decomp-permuter` are available as submodules; the repository does not configure them.

### Working on a function

1. Edit `src/functions/<function>.c`. Follow [docs/STYLE.md](docs/STYLE.md); shared declarations live in the headers (prototypes in `include/functions.h`, globals in `include/globals.h`, game types in `include/decomp.h`, the API of a retired game unit in `include/<module>.h`, Sony's in `include/psyq/`).
2. Run `make match FUNCTION=<function>` until it prints `MATCH`.
3. For a function still included as `INCLUDE_ASM`, promote it:

   ```bash
   make promote FUNCTION=<function>
   ```

   `make promote` matches the function, checks it with `make validate`, replaces its `INCLUDE_ASM` line in `src/main.c` with `#include "functions/<function>.c"`, then runs `make check-prototypes`, `make c`, `make build`, `make verify`, `make relink` and `make objdiff-report`. If a step fails, it restores `src/main.c`. The updated `.decomp/report.json` is committed with the function.

4. Before committing, run:

   ```bash
   make format
   make check-prototypes
   make validate
   make verify
   make match-unit
   make relink
   ```

   `make format` applies `.clang-format`, adds the SPDX line where it is missing and sorts the declarations of `functions.h` and `globals.h`; it must not change the generated code. `make c` compiles `src/main.c` as one translation unit to check that the functions compile together; its object is not linked.

`make validate` checks every function file and translation unit against the source policy (`scripts/validate_source.py`): no inline assembly that emits instructions, no assembler directives, no fixed offsets and, in game code, no cast of a member's address to another type; a function file defines one function. `make validate FUNCTION=<function>` or `UNIT=<unit>` checks one. It reports the files listed in `VALIDATE_ACCEPTED` in the `Makefile` (a function, or a unit by its path under `src/`), whose instruction assembly the maintainer accepted, without failing; a function listed there stays accepted once its unit holds it, as long as the unit's instruction assembly lies in accepted functions only (`MemMove` in `game/cdd`). `make check-prototypes` compares the prototypes of `include/functions.h` and of the unit headers in `PROTOTYPE_HEADERS` (`Makefile`) with the definitions in `src/functions/` and in the units.

### Pipelines

`scripts/layout.py` decides which toolchain builds a function (`.venv/bin/python scripts/layout.py toolchain <function>` prints it): everything from `_bu_init` (`0x800571C4`) on is the Sony library, everything before it is game code, and the `LIBSN.LIB` objects of `config/sdk_objects.txt` (`PCopen` to `__do_global_dtors`, `PCread` to `_SN_write`) form a third class. `scripts/psyq_map.py map` (run by hand) lists the library's objects and function names from `tools/psx_psyq_signatures`; `map --objects > config/sdk_objects.txt` regenerates that file.

Game functions:

```text
src/functions/<function>.c
    -> cpp of GCC 2.8.1 PSX
    -> GCC 2.8.1 PSX, -O2 -G8 -fno-builtin
    -> scripts/prepare_function_asm.py: maspsx (ASPSX 2.67), one section per
       data object
    -> GNU as 2.42, -O1 -G0
    -> scripts/link_function.py: link at the original address
    -> scripts/match_function.py: compare with the original
```

Sony library functions:

```text
src/functions/<function>.c
    -> cpp of GCC 2.8.1 PSX
    -> cc1 of GCC cygnus-2.7.2 pre970318, -O2 -G0 -fno-builtin
    -> scripts/prepare_sdk_asm.py: `move` as `addu`, `div`/`rem` expanded
       as the original assembler did
    -> GNU as 2.42 in reorder mode, -O2 -G0, no maspsx
    -> scripts/link_function.py, scripts/match_function.py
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

A translation unit goes through the same steps as one object: the toolchain of its directory, then `scripts/match_unit.py` in place of the per-function link and compare.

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

Functions listed in `config/handwritten_functions.txt` were hand-written assembly in the original (BIOS call stubs, vector jumps, GTE helpers with fixed registers, trapping arithmetic). They stay as `INCLUDE_ASM` permanently, are also tagged `handwritten` and count as matched and complete, because the original assembly is their source; the script stops if one of them has a file in `src/functions/`. Add a function there only when the assembly proves it cannot come from the compiler, with the reason on its line.

A translation unit whose function files are retired is one entry, `main/<unit>`: its base is the unit object and its target the assembly of its functions in ROM order, so each function still counts once. It counts as complete when `make relink` links it (it is in `UNITS`) and all its data is in C, that is, every unit but `sdk/libpress/build`. The functions that still have their own file are matched, not complete.

`make objdiff-report` writes `.decomp/report.json` and prints the totals of each category.

## Project structure

```text
src/main.c                   Every function in ROM order: #include of its C file, INCLUDE_ASM
                             or the INCLUDE_UNIT line of its translation unit
src/functions/               One C file per decompiled function not yet in a unit
src/sdk/, src/game/          Translation units (UNITS)
include/                     types.h, decomp.h (game types), functions.h, globals.h,
                             game unit headers (frame.h, lines.h), helper headers
                             (gte.h, prim.h, rotate.h),
                             psyq/ (Sony's declarations),
                             include_asm.h and *.inc (written by splat)
config/
  handwritten_functions.txt  Functions that stay as assembly, with the reason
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
make generate-includes # rewrite src/main.c with INCLUDE_ASM for every function: discards every promoted function
make clean             # remove build/ and asm/nonmatchings/main/
make distclean         # also remove .venv
```

## Contributing

- Follow [docs/STYLE.md](docs/STYLE.md): typed members instead of fixed offsets, names only on evidence, `// !FAKE:` on every workaround.
- Keep one function per file under `src/functions/`; a translation unit holds its functions once its files are retired.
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
