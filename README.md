# Wild 9 Decompilation

Matching decompilation of Wild 9 for the Sony PlayStation 1, NTSC-U executable `SLUS_004.25`

[![Code](https://bytematch.dev/plinkr/Wild9-Decompilation.svg?mode=shield&label=Code&measure=matched_code_percent)](https://bytematch.dev/plinkr/Wild9-Decompilation)
[![Functions](https://bytematch.dev/plinkr/Wild9-Decompilation.svg?mode=shield&label=Functions&measure=matched_functions)](https://bytematch.dev/plinkr/Wild9-Decompilation)

<img width="1800" height="841" alt="Wild 9" src="https://github.com/user-attachments/assets/8414f47b-1f38-42c5-b154-d4ccd9990c5a" />

## Overview

The project rewrites the Wild 9 executable (MIPS R3000A machine code) as C source that compiles to the same bytes as the original.

The source is one translation unit per original object, and `config/link_order.txt` lists the units in link order. The hand-written assembly of the original (`config/handwritten_functions.txt`) is assembly here too, in `.s` units; everything else is C. [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) describes the game's modules and how it runs. The executable holds three kinds of code, each built with its own toolchain (see [Pipelines](#pipelines)): the game, the Sony PsyQ 4.2 library and the library's LIBSN objects.

`make` compiles the units and links them into `build/SLUS_004.25`. It reads neither the original executable nor its disassembly; `make verify` compares the result with your copy of `SLUS_004.25`.

What is not done yet:

- The boundaries of some modules, and the module of some variables (`src/game/shared.c`), are not known.
- Some functions, variables and struct members still have placeholder names ([Naming](#naming)).
- A few functions keep a `// !FAKE:` workaround (`grep -rl '!FAKE' src` lists them).

Progress is published on [decomp.dev](https://decomp.dev/plinkr/Wild9-Decompilation) and [bytematch.dev](https://bytematch.dev/plinkr/Wild9-Decompilation). For a playable native PC recompilation, see [Wild 9 Recomp](https://github.com/plinkr/Wild9Recomp).

This repository is not a playable game. It contains no game executable, disc image or extracted assets. You need your own copy of the game to verify the build and to run it.

## Requirements

An x86_64 Linux host with:

```bash
# Debian or Ubuntu
sudo apt install git make python3 python3-venv curl binutils zstd perl diffutils clang-format

# Arch Linux, Manjaro or CachyOS
sudo pacman -S git make python curl binutils zstd perl diffutils clang
```

`curl`, `ar` (binutils) and `tar` with zstd fetch and unpack the toolchain, `perl` edits splat's linker script, `cmp` (diffutils) compares the images and `clang-format` serves `make format`. Building alone needs neither `perl` nor `clang-format`. The compilers and the MIPS binutils themselves are downloaded into the tree by `make toolchain`; [docs/TOOLCHAIN.md](docs/TOOLCHAIN.md) installs them by hand.

`make objdiff-report` and the pre-commit hook also need `objdiff-cli` in `PATH`, from the [objdiff releases](https://github.com/encounter/objdiff/releases). Building and verifying do not.

`make verify` and the other checks against the original need the executable of your own NTSC-U copy of the game in `iso/us/SLUS_004.25`:

```text
Size:    425984 bytes
SHA-1:   1dac75ee3a0ef5a62e025a85183076fa1a6cf824
SHA-256: ab280169ed52906589b8353a00c5cb4e9851da21d1023c98569de51958a44012
```

The Makefile only checks that the file exists; `make split` stops on a SHA-1 that differs from the one in `config/slus_004.25/splat.yaml`.

## Setup

```bash
git clone --recursive https://github.com/plinkr/Wild9-Decompilation.git
cd Wild9-Decompilation
make
```

This installs the toolchain when it is missing (`make toolchain`) and builds `build/SLUS_004.25`. To compare it with the original:

```bash
mkdir -p iso/us
cp /path/to/SLUS_004.25 iso/us/SLUS_004.25
make verify
```

`make verify` ends with `MATCH` when the two files are identical.

- `make install` creates `.venv` and installs the pinned `requirements.txt` (splat64 and spimdisasm). The checks that read the disassembly need it: `make split`, `make original-verify`, `make match-unit` and objdiff. `make`, `make verify` and `make shift-test` do not.
- If you cloned without `--recursive`, run `make tools` to initialize the submodules. The build needs `tools/maspsx`, a fork that adds ASPSX `nop` placements; `tools/decomp-permuter` and `tools/psx_psyq_signatures` are decompilation aids.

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
make                  # build/SLUS_004.25, from src/, include/ and config/
make verify           # compare it with the original
make shift-test       # link with padding inserted and check that every reference moved
make split            # disassemble the original into asm/, one file per function
make original-verify  # link the disassembly alone and compare it
make match-unit       # link each translation unit in its ROM range and compare it
```

`make` links the header (`src/header.s`) and the units in the order of `config/link_order.txt`, which is the original link order. `scripts/link_units.py` writes the linker script: sections in that order, the alignment the original linker gave them, and the commons in the order of `config/commons.txt`. It stops when `src/` and the list do not have the same units, or a common is missing from `commons.txt`. The output is padded to a 2048-byte boundary.

`make shift-test` links again with `SHIFT_BYTES` zero bytes (default 16) before `SHIFT_AT` (default `firstfile`; a symbol at the start of a unit's section, the first `config/unit_labels.txt` label of a unit, or a common) and checks that every symbol and reference after it moved, that every `%gp_rel` access still reaches its target and that the header follows. It lists the references the linker cannot move (`scripts/shift_test.py`). Use a multiple of 16: the sections of the Sony library and the `.bss` variables are aligned to 16, so a smaller shift does not move them all by the same amount. A large one (2048 before the first function) stops at an assertion: the hand-written `game/blend` builds some addresses with `lui` and `ori`, which needs a low half below `0x8000`.

`make split` runs splat on `config/slus_004.25/splat.yaml`, then `scripts/split_800_functions.py` writes each function to `asm/nonmatchings/main/<function>.s`. Editing `splat.yaml` or `symbols/slus_004.25.txt` reruns both the next time a check needs them (see [Naming](#naming)).

`make original-verify` links the disassembly with no C. It proves the disassembly, and its ELF gives `make match-unit` the original addresses.

Every C object depends on every header under `include/`, so a header change recompiles every C unit, and so does a change of the `Makefile`, which holds the flags.

### Translation units

A translation unit is one source file per original object: `src/sdk/<library>/<object>` for the Sony library or `src/game/<module>` for the game, `.c` or, for the hand-written code, `.s`. Its directory selects its toolchain. To add one, create the file and give it a line in `config/link_order.txt`.

A C unit holds its functions in ROM order and its object's data. The data only its functions use is `static` (a common stays a tentative definition), and a game unit's API, the data and functions other modules use, is in `include/<module>.h` (the prototypes of `game/pad`, `game/polys` and `game/blend` are in `functions.h`).

Five units are not original objects as far as is known: `game/shared` (the commons whose module is not known), `game/sine_table`, `game/zero_block` (a 4 KB gap in the code), and `game/mod_800239D8` and `game/blend`. `mod_800239D8` is one empty function between the gap and the hand-written `blend`; it may belong to that assembly file.

A tentative definition (`s32 g_FileReadFlags;`) stays a common in the unit's object, as the original assembler left it: `scripts/prepare_function_asm.py` drops the storage maspsx gives it and emits `.comm`. Two units may define the same common (`g_FileReadFlags` in `game/cd` and `game/music`, which both reach it through `$gp`); `scripts/link_units.py` gives it one address, in the order of `config/commons.txt`, and `make match-unit` places it at its original address like an undefined symbol.

#### Module map

`config/game_modules.txt` divides the game code into its original modules: one line per module with its first and last function, its file, a certainty (`proven`, `bounded` or `open`) and the evidence. Its header defines the format. `config/sdk_objects.txt` lists the PsyQ objects of the library.

Nothing in the image names the game's modules. `scripts/module_bounds.py` derives their boundaries from what the image keeps: small data reached through `$gp` only in the module that defines it, the link order of `.sdata` and of the `.lcomm` statics, literals pooled per module, the alignment of jump tables, the handwritten code and the 4 KB zero block. Its docstring states each rule.

```bash
.venv/bin/python scripts/module_bounds.py map          # fewest module starts and the window of each
.venv/bin/python scripts/module_bounds.py constraints  # every constraint and its evidence
.venv/bin/python scripts/module_bounds.py check        # validate config/game_modules.txt
.venv/bin/python scripts/module_bounds.py sdk          # library padding and data per object
```

The commands read the disassembly: run `make split` first.

## Matching

`make match-unit UNIT=game/pad` compiles the unit, links it alone at its ROM range (its `.text` where its first symbol lies in the original, each data section at the address of the symbols it defines, a section with no symbol at its first `config/unit_labels.txt` label) and compares its code and initialized data with the original, after checking that every function and data symbol lies at its original address. Without `UNIT` it checks every unit. A unit of commons only (`game/shared`) has nothing to compare and prints `MATCH`; `make verify` checks it.

```bash
make match-unit UNIT=game/pad
```

On a mismatch it prints a verdict and the first differing bytes for each function: offset counted from 1, original byte, built byte. To compare instructions, disassemble the built object and read it next to `asm/nonmatchings/main/<function>.s`:

```bash
source scripts/binutils-env.sh
mipsel-linux-gnu-objdump -dr build/units/game/pad.o
```

`make objdiff-config` writes `objdiff.json`, the project file of [objdiff](https://github.com/encounter/objdiff), which shows each function next to its target.

`tools/decomp-permuter` is available as a submodule; the repository does not configure it.

### Working on a function

1. Edit the function in its unit, `src/game/<module>.c` or `src/sdk/<library>/<object>.c`. Follow [docs/STYLE.md](docs/STYLE.md); shared declarations live in the headers (prototypes in `include/functions.h`, globals in `include/globals.h`, game types in `include/decomp.h`, the API of a game unit in `include/<module>.h`, Sony's in `include/psyq/`).
2. Run `make match-unit UNIT=<unit>` until it prints `MATCH`.
3. Before committing, run:

   ```bash
   make format
   make check-prototypes
   make validate
   make verify
   make match-unit
   make shift-test
   ```

   `make format` applies `.clang-format`, adds the SPDX line where it is missing and sorts the declarations of `functions.h` and `globals.h`; it must not change the generated code.

`make validate` checks every C unit against the source policy (`scripts/validate_source.py`): no inline assembly that emits instructions, no assembler directives, no fixed offsets and, in game code, no cast of a member's address to another type. `make validate UNIT=<unit>` checks one. The names in `VALIDATE_ACCEPTED` (`Makefile`), a function or a unit by its path under `src/`, are reported without failing: the maintainer accepted their instruction assembly (`MemMove` in `game/cdd`). `make check-prototypes` compares the prototypes of the headers in `PROTOTYPE_HEADERS` (`Makefile`) with the definitions in the units.

### Pipelines

The directory of a unit selects its toolchain: `src/game/`, `src/sdk/` or `src/sdk/libsn/`. In the image, the Sony library is everything from `_bu_init` (`0x800571C4`) on. `scripts/psyq_map.py map` (run by hand) lists the library's objects and function names from `tools/psx_psyq_signatures`; `map --objects > config/sdk_objects.txt` regenerates that file.

Game units:

```text
src/game/<module>.c
    -> cpp of GCC 2.8.1 PSX
    -> GCC 2.8.1 PSX, -O2 -G8 -fno-builtin
    -> scripts/prepare_function_asm.py: maspsx (ASPSX 2.67), one section per
       data object
    -> GNU as 2.42, -O1 -G0
```

Sony library units:

```text
src/sdk/<library>/<object>.c
    -> cpp of GCC 2.8.1 PSX
    -> cc1 of GCC cygnus-2.7.2 pre970318, -O2 -G0 -fno-builtin
    -> scripts/prepare_sdk_asm.py: `move` as `addu`, `div`/`rem` expanded
       as the original assembler did
    -> GNU as 2.42 in reorder mode, -O2 -G0, no maspsx
```

LIBSN units (`sdk/libsn/read` and `sdk/libsn/write`, which hold `PCread` and `PCwrite`):

```text
src/sdk/libsn/<object>.c
    -> cpp of GCC 2.8.1 PSX
    -> cc1 of GCC 2.7.2 PSX, -O2 -G0 -fno-builtin
    -> scripts/prepare_function_asm.py and maspsx, no small data
    -> GNU as 2.42, -O1 -G0
```

In game code only the small data a unit defines is reached through `$gp`, as in the original.

An assembly unit is only assembled, with the assembler flags of its directory.

GNU as pads each section of a Sony library unit to 16 bytes, which is the padding between the library's objects in the original.

Sony shipped the library prebuilt. Its compiler fills branch delay slots itself but leaves the `jr $ra` slot and global addressing to the assembler, so the library's `jr $ra` slots, `$at` addressing and load-delay `nop` placement differ from the game code. LIBSN is SN Systems' library, built like a game: the stock GCC 2.7.2 leaves empty a branch delay slot that the other two compilers fill, and ASPSX never fills the slot of `jr $ra`.

`-fno-builtin` keeps calls to the library's `memcpy`, `strcpy`, `strlen` and the like as calls.

### Naming

A symbol keeps its placeholder until there is evidence for a name ([docs/STYLE.md](docs/STYLE.md), "Naming"): `func_XXXXXXXX` for a function or an entry point, `D_XXXXXXXX` for a data object, a type named after its global or function (`func_XXXXXXXX_Out`), `unkXX` for a member. The Sony library functions carry their PsyQ names.

`symbols/slus_004.25.txt` holds every name the image has, and splat writes them into the disassembly. A function is `type:func`, an entry point inside a function `type:label`, and a data object or a bss symbol has no type (splat accepts no data type there):

```text
ScriptThreadRun = 0x8003BDAC; // type:func
BlendKeyRotQuarter = 0x8002445C; // type:label
g_ScriptPc = 0x8007782C;
```

An entry point that C code takes the address of (`BlendKeyRotQuarter`, 0xC bytes into the hand-written `BlendKeyRotThreeQuarters`) is a `type:label` line even before it has a name: `scripts/split_800_functions.py` makes it a global label of its function's `.s` file. Every script finds an address from this file and from splat's output, never from a name's digits: a stale name fails `make match-unit` instead of resolving to its old address.

Rename with one command, a batch at a time:

```bash
.venv/bin/python scripts/rename_symbols.py batch.csv --dry-run
.venv/bin/python scripts/rename_symbols.py batch.csv
```

The CSV has the columns `old,new,kind,evidence`, one row per name; `kind` is `func`, `label`, `data`, `type`, `member` (`Type.member`, when that member name is declared once) or `macro`. The script refuses a row without evidence, a new name already in the tree, `main` (a directory in every `asm/nonmatchings/main` path) and a batch that would leave the old name anywhere, including an identifier built from it (`D_8007782C_READ8` needs a row of its own). Then it writes `symbols/slus_004.25.txt`, replaces the word in the files git tracks in `src/`, `include/`, `config/`, `docs/`, `scripts/`, the `Makefile` and this file (`git add` a new unit before renaming its symbols), formats the C it changed, splits again and checks that splat no longer writes the old name. Run the gates after each batch: `make verify`, `make match-unit`, `make shift-test`, `make validate`, `make check-prototypes`.

`scripts/naming_report.py` prints how many game and library functions, `globals.h` externs, data the units define, and types and members of `decomp.h` and the game units' headers have a name.

### Progress categories

`scripts/generate_objdiff_config.py` writes one entry per translation unit that has functions, `main/<unit>`: its base is the unit object and its target the disassembly of its functions in ROM order. Every entry is in the `main` category and in one of:

- `game`: game code, before `0x800571C4`.
- `sdk`: the Sony library, including LIBSN, from `_bu_init` (`0x800571C4`) on.

Functions listed in `config/handwritten_functions.txt` were hand-written assembly in the original (BIOS call stubs, vector jumps, GTE helpers with fixed registers, trapping arithmetic). Their source is the assembly of their unit (`src/<unit>.s`), which is also tagged `handwritten`; the script stops if the assembly units do not hold exactly these functions. Add a function there only when the assembly proves it cannot come from the compiler, with the reason on its line.

`make objdiff-report` writes `.decomp/report.json` and prints the totals of each category.

## Project structure

```text
src/header.s                 The PS-X EXE header
src/sdk/, src/game/          Translation units: C, and assembly where the original was
include/                     types.h, decomp.h (game types), functions.h, globals.h,
                             game unit headers (frame.h, lines.h), helper headers
                             (gte.h, prim.h, rotate.h),
                             psyq/ (Sony's declarations),
                             macro.inc, gte_macros.inc (for the .s units)
config/
  link_order.txt             The translation units in link order
  commons.txt                The order of the commons
  handwritten_functions.txt  Functions whose source is assembly, with the reason
  data_aliases.txt           Second names of data objects
  game_modules.txt           The game's modules (scripts/module_bounds.py)
  sdk_objects.txt            The PsyQ objects (scripts/psyq_map.py map --objects)
  unit_labels.txt            Labels of the units' literals and jump tables
  slus_004.25/splat.yaml     splat configuration and expected SHA-1
symbols/slus_004.25.txt      Names of functions, entry points and data objects
scripts/                     Build scripts; each one's docstring says what it does
tools/                       Submodules: maspsx, decomp-permuter,
                             psx_psyq_signatures
docs/                        ARCHITECTURE.md, SCRIPTS.md, BUGS.md, STYLE.md,
                             TOOLCHAIN.md, REPOSITORY.md
.decomp/report.json          objdiff progress report
.githooks/pre-commit         Regenerates the report on commit
.github/workflows/           build.yml builds without the ROM and checks the SHA-1;
                             decomp-progress.yml uploads the report for decomp.dev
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
```

## Other commands

`make help` lists the main targets. Not covered above:

```bash
make info              # print the PS-X EXE header (scripts/inspect_psx_exe.py)
make versions          # print the Python, splat and spimdisasm versions
make clean             # remove build/, asm/ and linker/
make distclean         # also remove .venv
```

## Contributing

- Follow [docs/STYLE.md](docs/STYLE.md): typed members instead of fixed offsets, names only on evidence, `// !FAKE:` on every workaround.
- Write a function in its translation unit, in ROM order.
- Run the commands of [Working on a function](#working-on-a-function) before opening a pull request; `make verify` must print `MATCH`.
- `.githooks/pre-commit` regenerates and stages `.decomp/report.json` when a commit touches `src/`, `include/`, `symbols/`, `Makefile`, `config/` or `scripts/`. Enable it with `git config core.hooksPath .githooks`; it needs `objdiff-cli`, the original executable and `.venv`.
- Never commit game executables, disc images, extracted assets, generated assembly or build outputs ([docs/REPOSITORY.md](docs/REPOSITORY.md)).

## Join the Wild 9 Community

Looking for other people who love this 90s classic? Join the [Wild 9 Discord server](https://discord.gg/K6rAR5SH3)!

It's a place where fans can share knowledge, speedrunning strategies and guides, discover secrets, discuss glitches, explore lost media, and keep the Wild 9 community alive.

**Note:** This is an independent community server, not owned or managed by me. It has been around since before the Wild9Recomp and Wild9-Decompilation projects began. Everyone is welcome, whether you're a speedrunner, a casual player, or simply a fan of the game.

## License

The project's source code, scripts, configuration and documentation are licensed under the GNU Affero General Public License version 3 or later; see [LICENSE.md](LICENSE.md). Code taken from other decompilation projects is listed with its license in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

The Wild 9 executable, disc data, artwork, audio and other game assets are copyrighted by their rights holders and are not licensed by this project. The Wild 9 (c) 1998 Shiny.
