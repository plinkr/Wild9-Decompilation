# Wild 9 Decompilation

Matching decompilation of Wild 9 for the Sony PlayStation 1, NTSC-U executable `SLUS_004.25`

[![Code](https://bytematch.dev/plinkr/Wild9-Decompilation.svg?mode=shield&label=Code&measure=matched_code_percent)](https://bytematch.dev/plinkr/Wild9-Decompilation)
[![Functions](https://bytematch.dev/plinkr/Wild9-Decompilation.svg?mode=shield&label=Functions&measure=matched_functions)](https://bytematch.dev/plinkr/Wild9-Decompilation)

<img width="1800" height="841" alt="Wild 9" src="https://github.com/user-attachments/assets/8414f47b-1f38-42c5-b154-d4ccd9990c5a" />

## Overview

The project rewrites the Wild 9 executable (MIPS R3000A machine code) as C source that compiles to the same bytes as the original, one function at a time.

Each decompiled function lives in its own file under `src/functions/` and is promoted into `src/main.c`, where it replaces the `INCLUDE_ASM` entry of its disassembly; the functions not decompiled yet stay as assembly. The build compiles and links every promoted function on its own at its original address, checks it against the original and patches its bytes over the original image; the result must be identical to `SLUS_004.25`.

The executable holds two kinds of code, each built with its own toolchain: the game code with GCC 2.8.1 PSX and `maspsx` (ASPSX 2.67), the Sony library (PsyQ 4.2) with the Cygnus GCC 2.7.2 snapshot `pre970318` and GNU as. [Matching](#matching) describes both.

The work is in progress: see the [decomp.dev progress report](https://decomp.dev/plinkr/Wild9-Decompilation). For a playable native PC recompilation, see [Wild 9 Recomp](https://github.com/plinkr/Wild9Recomp).

This repository is not a playable game. It contains no game executable or other copyrighted game data; you need your own copy of the game to build it.

## Requirements

An x86_64 Linux host with:

```bash
# Debian or Ubuntu
sudo apt install git make python3 python3-pip python3-venv curl binutils zstd file clang-format

# Arch Linux, Manjaro or CachyOS
sudo pacman -S git make python python-pip curl binutils zstd file clang
```

`make promote`, `make objdiff-report` and the pre-commit hook also need `objdiff-cli` in `PATH`; the [objdiff releases](https://github.com/encounter/objdiff/releases) provide it. Building, matching and verifying do not need it.

The original executable, from a legally obtained NTSC-U copy of the game, must be at `iso/us/SLUS_004.25`:

```text
Size:    425984 bytes
SHA-1:   1dac75ee3a0ef5a62e025a85183076fa1a6cf824
SHA-256: ab280169ed52906589b8353a00c5cb4e9851da21d1023c98569de51958a44012
```

[Original executable](#original-executable) shows how to extract it from a disc image.

## Quick start

```bash
git clone --recursive https://github.com/plinkr/Wild9-Decompilation.git
cd Wild9-Decompilation
make install
mkdir -p iso/us
cp /path/to/SLUS_004.25 iso/us/SLUS_004.25
make
make verify
```

`make` installs the toolchain, disassembles the executable and builds `build/SLUS_004.25`; `make verify` prints `MATCH` when the build is identical to the original. The sections below explain each step.

## Setup

### Submodules

The tools under `tools/` are Git submodules. If you cloned without `--recursive`, initialize them:

```bash
make tools
```

- `maspsx`: run by the build on the game code, to assemble it as ASPSX did.
- `psx_psyq_signatures`: read by `scripts/psyq_map.py` to identify the Sony library.
- `m2c`, `m2ctx`, `asm-differ`, `decomp-permuter`, `mipsmatch`: aids for decompiling; the build does not use them.

### Python environment

```bash
make install
```

This creates `.venv` and installs the pinned dependencies of `requirements.txt` (`splat64`, `spimdisasm` and those of `asm-differ`). Run the scripts with `.venv/bin/python`, or activate the environment first with `source .venv/bin/activate`.

### Toolchain

```bash
make toolchain
make check-toolchain
```

`make toolchain` downloads GCC 2.8.1 PSX (`decompals/old-gcc` release `0.17`), the Cygnus GCC 2.7.2 snapshot `pre970318` (`sozud/psy-q-compilers` release `v1.0.0`) and the Ubuntu Noble packages of GNU binutils 2.42 for `mipsel-linux-gnu`, checks the SHA-256 sums of the two compiler archives and extracts everything into `tools/toolchain/`. Nothing is installed system-wide, and `make` runs this step itself when the toolchain is missing. `make check-toolchain` reports which of the three are present. To install the toolchain by hand, see `docs/TOOLCHAIN.md`.

The Makefile puts the private binutils in `PATH` and `LD_LIBRARY_PATH` for its recipes. To run `mipsel-linux-gnu-as` and the other tools outside Make, load them into your shell first:

```bash
source scripts/binutils-env.sh
```

### Original executable

To extract `SLUS_004.25` from a Redump-style dump and check it:

```bash
mkdir -p iso/us
.venv/bin/python scripts/extract_psx_exe.py "/path/to/Wild 9 (USA).cue" iso/us/SLUS_004.25
sha1sum iso/us/SLUS_004.25
```

The script takes the `.cue` or the `.bin` of the data track, follows `SYSTEM.CNF` to the boot executable and writes it to the given path, or to the current directory when none is given. `sha1sum` must print the SHA-1 listed under [Requirements](#requirements).

An executable extracted another way, for example with DuckStation's disc browser, works too: copy it to `iso/us/SLUS_004.25`.

## Build

```bash
make split            # disassemble the executable and split it into functions
make original-verify  # assemble the disassembly alone and compare it
make build            # build build/SLUS_004.25 with the promoted functions
make verify           # compare build/SLUS_004.25 with the original
make relink           # link one object per function and compare the image
make shift-test       # relink with padding and check that everything moved
```

`make split` runs splat, which disassembles the code segment into one file, `asm/800.s`, plus the data files; `scripts/split_800_functions.py` then writes each function to `asm/nonmatchings/main/<function>.s`. `make split-functions` repeats only the second step. `make` runs both when their outputs are missing.

splat also rewrites `include/include_asm.h` from its own template; restore the tracked file with `git checkout -- include/include_asm.h` before committing.

`make original-verify` assembles and links the disassembly, with no C, into `build/SLUS_004.25.original` and compares it with the original. This all-assembly reference proves the disassembly and the toolchain before any C is involved.

`make build` starts from that reference and, for every function `src/main.c` includes, runs `make match` and patches the function's bytes over it. `make c` compiles `src/main.c` as one translation unit, to check that the promoted functions compile together; its object is not linked.

`make relink` is the first step towards a real rebuild: it links one object per function in ROM order (the C object of each promoted function, the assembly of each `INCLUDE_ASM` entry assembled on its own) with the header and data objects, through a linker script `scripts/gen_link_script.py` writes, and compares the image with the original. It is the gate: a change is done when `make relink` prints `MATCH`. Data a function file defines (a module's `static` tables, `scripts/data_symbols.py`) is linked at its ROM address and its initialized bytes are compared by `make match`.

`make shift-test` relinks with `SHIFT_BYTES` zero bytes before `SHIFT_AT` (a function, or a data label such as a `jtbl_` or a `D_` in `.data`/`.sdata`) and checks that every symbol and reference moved, that every `%gp_rel` access still reaches its target, and that the header's entry point and `.text` size follow (`scripts/shift_test.py`).

`make generate-includes` regenerates `src/main.c` with an `INCLUDE_ASM` entry for every function, which discards every promoted function. Use it only to start the translation unit over.

## Matching

To build one function and compare it with the original:

```bash
make match FUNCTION=func_800101A4
```

A match prints:

```text
func_800101A4: MATCH
```

A mismatch prints `MISMATCH` and the first differing bytes (offset in the function counted from 1, original byte, built byte, in decimal). To compare instructions instead, disassemble the built object and read it next to `asm/nonmatchings/main/<function>.s`:

```bash
source scripts/binutils-env.sh
mipsel-linux-gnu-objdump -dr build/functions/func_800101A4.o
```

`make objdiff-config` writes `objdiff.json`, the project file of [objdiff](https://github.com/encounter/objdiff), which shows each function next to its target.

### Pipelines

`scripts/layout.py` decides which toolchain builds a function: everything from `_bu_init` (`0x800571C4`) on is the Sony library (PsyQ 4.2; `scripts/psyq_map.py map` lists its objects and function names), everything before it is game code.

Game functions:

```text
src/functions/<function>.c
    -> C preprocessor (CPP)
    -> GCC 2.8.1 PSX, -O2 -G8 -fno-builtin
    -> scripts/prepare_function_asm.py (small-data handling and ASPSX
       delay-slot store preparation via scripts/aspsx_delay_slot.py)
    -> maspsx (ASPSX 2.67 translation)
    -> GNU assembler 2.42 (mipsel-linux-gnu-as)
    -> scripts/link_function.py (standalone link at original address)
    -> scripts/match_function.py (byte comparison against original binary)
```

Sony library functions:

```text
src/functions/<function>.c
    -> C preprocessor (CPP)
    -> cc1 of GCC cygnus-2.7.2 pre970318, -O2 -G0 -fno-builtin
    -> scripts/prepare_sdk_asm.py (`move` written as `addu`, `div` and `rem`
       expanded as the original assembler did)
    -> GNU assembler 2.42 in reorder mode (-O2 -G0), no maspsx
    -> scripts/link_function.py, scripts/match_function.py
```

`-fno-builtin` keeps calls to the library's `memcpy`, `strcpy`, `strlen` and the like as calls: GCC would otherwise treat those names as builtins it may expand or fold.

Sony shipped the library prebuilt. Its compiler, a Cygnus GCC 2.7.2 snapshot of March 1997, fills branch delay slots itself but leaves the epilogue's `jr $ra` slot and global addressing to the assembler, which is why the library's `jr $ra` slots, `$at` addressing and load-delay `nop` placement differ from the game code.

`scripts/aspsx_delay_slot.py` restores the ASPSX expansion of bare macro stores that belong in a jump delay slot (`lui $at,%hi(sym)` hoisted before the jump, `sw $reg,%lo(sym)($at)` in the slot), only where the reference assembly proves that the store is a delay-slot instruction.

`tools/maspsx` points to a fork (`github.com/plinkr/maspsx`) that adds the ASPSX `nop` between `mflo`/`mfhi`, a load and a `mult`/`div`. The Makefile does not track the maspsx files: after changing them, remove `build/functions/` and `build/SLUS_004.25`, then run `make build`.

### Naming a function

A function is called `func_XXXXXXXX` after its address until `symbols/slus_004.25.txt` names it; the Sony library functions carry their PsyQ names. The scripts look addresses up through `scripts/layout.py`. To name a function:

1. Add it to `symbols/slus_004.25.txt`:

   ```text
   Name = 0x8005xxxx; // type:func
   ```

2. Split again, and restore the header splat rewrites:

   ```bash
   rm build/.splat.stamp build/.split-functions.stamp
   make prepare
   git checkout -- include/include_asm.h
   ```

3. Rename `src/functions/func_XXXXXXXX.c` with `git mv` and replace the identifier in `src/`, `include/` and `config/handwritten_functions.txt`.

4. Run `make verify`.

### Per-function compiler flags

A function the original compiled with different flags declares them in its own C file, on a line of its own:

```c
// CFLAGS: <flag>
```

The `%.gcc.s` rule appends those flags to the compiler command. Only flags listed in `FUNCTION_CFLAGS_ALLOWED` in the `Makefile` are accepted; anything else stops the build. The directive applies to the standalone pipeline (`make match`, `make build`, `make verify`); `src/main.c` (`make c`) is one translation unit and ignores it.

No function uses a flag yet and the allowed list is empty. Add a flag only when the C is already correct and the flag is the only remaining difference, verified by matching with and without it. The Sony library compiler rejects GCC 2.8.1 options such as `-mno-split-addresses`.

### Progress categories

`scripts/generate_objdiff_config.py` puts every function in the `main` category and in one of:

- `game`: game code, everything before `0x800571C4`.
- `sdk`: the Sony library linked after the game (libapi, libetc, libc, libgpu, libgte, libspu, libcd, libpress, ...), from `_bu_init` (`0x800571C4`) on.

Functions listed in `config/handwritten_functions.txt` were hand-written assembly in the original (BIOS call stubs and a few routines with `$at` and trapping arithmetic). They stay as `INCLUDE_ASM` permanently, are also tagged `handwritten`, and count as matched because the original assembly is their source. Add a function there only when the assembly proves it cannot come from the compiler, and give the reason on its line.

`make objdiff-report` writes `.decomp/report.json` and prints the totals of each category.

## Development workflow

1. Pick a function that `src/main.c` still includes as assembly:

   ```c
   INCLUDE_ASM("asm/nonmatchings/main", func_XXXXXXXX);
   ```

   Its disassembly is `asm/nonmatchings/main/func_XXXXXXXX.s`; if the directory is missing, run `make split-functions`.

2. Write `src/functions/func_XXXXXXXX.c`:

   ```c
   #include "functions.h"
   #include "globals.h"

   void func_XXXXXXXX(void) {
   }
   ```

   Use the types of `include/types.h` and follow `docs/STYLE.md`. Shared declarations live in the headers: prototypes in `include/functions.h`, globals in `include/globals.h`, game types in `include/decomp.h` and Sony's in `include/psyq/`.

   m2c gives a first draft to rewrite, not source to keep:

   ```bash
   .venv/bin/python tools/m2c/m2c.py -t mipsel-gcc-c asm/nonmatchings/main/func_XXXXXXXX.s
   ```

3. Run `make match FUNCTION=func_XXXXXXXX` until it prints `MATCH` ([Matching](#matching) shows how to read a mismatch). `tools/asm-differ` and `tools/decomp-permuter` can help with the last differences; the repository does not configure them, see their READMEs.

4. Promote the function:

   ```bash
   make promote FUNCTION=func_XXXXXXXX
   ```

   `make promote` matches the function again, replaces its `INCLUDE_ASM` line in `src/main.c` with `#include "functions/func_XXXXXXXX.c"`, then runs `make check-prototypes`, `make c`, `make build`, `make verify`, `make relink` and `make objdiff-report`. If any step fails, it restores `src/main.c`. The last step needs `objdiff-cli` and updates `.decomp/report.json`, which is committed with the function.

5. Run `make format`, then `make verify` again. `make format` applies `.clang-format`, adds the SPDX line to C files and headers that lack it, and sorts the declarations in `functions.h` and `globals.h`. A formatting change must not alter the generated assembly.

## Project structure

```text
src/
  main.c                     Translation unit: promoted functions and INCLUDE_ASM entries
  functions/                 One C file per decompiled function

include/
  types.h                    Fixed-width integer types (u8, s8, u16, s16, u32, s32)
  decomp.h                   Game types and macros
  functions.h                Function prototypes
  globals.h                  Global variable declarations
  gte.h                      GTE (COP2) inline assembly for game code
  prim.h                     Packed stores into PsyQ GPU primitives
  rotate.h                   MATRIX rotation macros
  script.h                   Script stream readers that the opcode handlers inline
  movie.h                    Inline helper shared by the movie player functions
  pad_tables.h               The pad module's static tables
  psyq/                      Types and declarations of the Sony PsyQ libraries
  include_asm.h              INCLUDE_ASM and INCLUDE_RODATA (generated by splat)
  macro.inc, labels.inc,     Assembler macros (generated by splat)
  gte_macros.inc

config/
  handwritten_functions.txt  Functions that were hand-written assembly
  data_aliases.txt           Second names of data objects (make relink)
  slus_004.25/splat.yaml     splat disassembly and split configuration
  slus_004.25/toolchain.json Toolchains of the game and the Sony library, for
                             reference (not read by the build)

symbols/slus_004.25.txt      Function names (the entry point and the PsyQ names)
undefined_*_auto.txt         Linker symbol definitions generated by splat
requirements.txt             Pinned Python dependencies
compile_flags.txt            Compiler flags for clangd and clang-tidy
.decomp/report.json          objdiff progress report published to decomp.dev
.githooks/pre-commit         Regenerates the report on commit
.github/workflows/           Validates the report and uploads it for decomp.dev

scripts/
  binutils-env.sh            Puts the private binutils in PATH and LD_LIBRARY_PATH
  extract_psx_exe.py         Extracts the boot executable from a disc image
  inspect_psx_exe.py         Prints the PS-X EXE header (make info)
  normalize_splat_config.py  Normalizes the splat configuration (make create-config)
  split_800_functions.py     Splits asm/800.s into one file per function (lui/ori addresses as symbols)
  prepare_header.py          Makes the PS-X EXE header's entry point and size symbols
  generate_include_asm.py    Regenerates src/main.c (make generate-includes)
  layout.py                  Game and Sony library boundary, name to address lookup
  psyq_map.py                Identifies PsyQ 4.2 objects and function names
  prepare_function_asm.py    Prepares a game function's GCC output for maspsx
  prepare_sdk_asm.py         Prepares a Sony library function's output for GNU as
  prepare_main_asm.py        Prepares the GCC output of src/main.c (make c)
  aspsx_delay_slot.py        ASPSX expansion of delay-slot macro stores
  data_symbols.py            One section per data object a function file defines
  link_function.py           Links one function (and its jump tables) at its original address
  match_function.py          Compares one function and its jump tables with the original executable
  jump_tables.py             Finds the jump tables a function's assembly references
  promote_function.py        Replaces an INCLUDE_ASM entry with the C include
  check_prototypes.py        Checks functions.h against the C definitions
  sort_declarations.py       Sorts the declarations of functions.h and globals.h
  generate_objdiff_config.py Writes objdiff.json for the progress report
  gen_link_script.py         Writes the linker script of make relink
  split_data.py              Splits the data segment into one section per object (make relink)
  shift_test.py              Relinks with padding before a function or data label and checks every reference moved

docs/
  STYLE.md                   Coding, naming and comment conventions
  TOOLCHAIN.md               Installing the toolchain by hand
  REPOSITORY.md              What the repository may contain

tools/                       Decompilation tool submodules; toolchain/ holds the
                             in-tree compilers and binutils
```

Generated files stay out of Git: the disassembly (`asm/`), splat's linker script (`linker/`), the build outputs (`build/`), `objdiff.json`, the toolchain (`tools/toolchain/`), `.venv/`, and the checksums `make fingerprint` writes to `config/slus_004.25/`.

## Useful commands

```bash
make help                           # List the main targets
make tools                          # Initialize the Git submodules
make install                        # Create .venv and install the Python dependencies
make toolchain                      # Install GCC 2.8.1, GCC pre970318 and binutils 2.42 in-tree
make check-toolchain                # Report whether the in-tree toolchain is present
make versions                       # Print the Python, splat and spimdisasm versions
make info                           # Print the PS-X EXE header fields
make fingerprint                    # Record the SHA-1 and SHA-256 of the executable
make split                          # Run splat and regenerate the per-function assembly
make split-functions                # Regenerate asm/nonmatchings/main/ from asm/800.s
make generate-includes              # Regenerate src/main.c with INCLUDE_ASM entries
make original-verify                # Build and verify the all-assembly reference
make build                          # Build the executable with the promoted functions
make verify                         # Compare build/SLUS_004.25 with the original
make relink                         # Link one object per function and compare the image
make shift-test                     # Relink with SHIFT_BYTES before SHIFT_AT and check every reference moved
make c                              # Compile src/main.c as one translation unit
make match FUNCTION=func_XXXXXXXX   # Build and match one function
make promote FUNCTION=func_XXXXXXXX # Promote a matched function into src/main.c
make check-prototypes               # Check functions.h against the C definitions
make sort-declarations              # Sort the declarations in functions.h and globals.h
make objdiff-config                 # Write objdiff.json for objdiff
make objdiff-report                 # Write .decomp/report.json (needs objdiff-cli)
make format                         # Format the C files and headers
make clean                          # Remove build/ and asm/nonmatchings/main/
make distclean                      # Also remove the Python virtual environment
```

## Contributing

- Keep one function per file under `src/functions/`, and the promoted functions in address order in `src/main.c`.
- Follow `docs/STYLE.md`.
- Before opening a pull request, run `make format`, `make check-prototypes`, `make verify` and `make relink`.
- `.githooks/pre-commit` regenerates `.decomp/report.json` when a commit touches the sources or the tooling. Enable it with `git config core.hooksPath .githooks`; it needs `objdiff-cli`.
- Never commit game executables, disc images, extracted assets, generated assembly or build outputs (`docs/REPOSITORY.md`).

## License

The project's source code, scripts, configuration and documentation are licensed under the GNU Affero General Public License version 3 or later; see `LICENSE.md`. Code taken from other decompilation projects is listed with its license in `THIRD_PARTY_NOTICES.md`.

The Wild 9 executable, disc data, artwork, audio and other game assets are copyrighted by their rights holders and are not licensed by this project. The Wild 9 (c) 1998 Shiny.
