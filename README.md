# Wild 9 Decompilation

Matching decompilation of Wild 9 for the Sony PlayStation 1, NTSC-U executable `SLUS_004.25`

[![Code](https://bytematch.dev/plinkr/Wild9-Decompilation.svg?mode=shield&label=Code&measure=matched_code_percent)](https://bytematch.dev/plinkr/Wild9-Decompilation)
[![Functions](https://bytematch.dev/plinkr/Wild9-Decompilation.svg?mode=shield&label=Functions&measure=matched_functions)](https://bytematch.dev/plinkr/Wild9-Decompilation)

<img width="1800" height="841" alt="8c46df32775afcc338f82c9abe645cc2" src="https://github.com/user-attachments/assets/8414f47b-1f38-42c5-b154-d4ccd9990c5a" />

## Overview

This project reconstructs the NTSC-U Wild 9 PlayStation 1 executable as matching C source and MIPS R3000A assembly. The primary goal is a byte-for-byte matching rebuild of the original executable (`SLUS_004.25`).

The codebase is structured around progressive decompilation. Matched functions are written as standalone C files under `src/functions/` and promoted into `src/main.c`, replacing the corresponding `INCLUDE_ASM` disassembly entries. Unmatched code remains as generated assembly slices. Each promoted function is independently compiled, linked, and matched against the original binary before being patched into the final rebuilt executable.

## Useful links

- [decomp.dev progress report](https://decomp.dev/plinkr/Wild9-Decompilation)
- [Wild 9 Recomp](https://github.com/plinkr/Wild9Recomp)

## Project status

Work in progress. See the [decomp.dev progress report](https://decomp.dev/plinkr/Wild9-Decompilation) for current coverage.

This repository is not a playable version of Wild 9. It contains the decompilation sources, build scripts, tools, and generated code required to reproduce the original executable from a legally obtained copy of the game. The original game executable and other copyrighted game assets are not included in this repository.

For a playable native PC recompilation of Wild 9, see [Wild 9 Recomp](https://github.com/plinkr/Wild9Recomp).

## Features

- Byte-for-byte matching rebuild against NTSC-U executable `SLUS_004.25`.
- Splat-based executable splitting and disassembly generation.
- Automated per-function assembly splitting (`split_800_functions.py`) into `asm/nonmatchings/main/`.
- GCC 2.8.1 PSX with `maspsx` (ASPSX 2.77) for the game code, and the Cygnus GCC 2.7.2 snapshot `pre970318` with GNU as for the Sony library (PsyQ 4.2).
- Isolated GNU binutils 2.42 environment targeting `mipsel-linux-gnu`.
- In-tree toolchain download and verification (`make toolchain`).
- Per-function standalone compilation, linking, and byte-exact verification.
- Automated function promotion workflow integrating matching C code into the main translation unit.
- Submodule integration for decompilation tools including `asm-differ`, `decomp-permuter`, `m2c`, `m2ctx`, `maspsx`, and `mipsmatch`.

## Requirements

The build and matching toolchain targets x86_64 Linux.

Host packages:

```bash
# Debian or Ubuntu
sudo apt install git make python3 python3-pip python3-venv curl binutils zstd file clang-format

# Arch Linux, Manjaro, or CachyOS
sudo pacman -S git make python python-pip curl binutils zstd file clang
```

Target game data:

A legally obtained original NTSC-U Wild 9 PlayStation executable must be placed at:

```text
iso/us/SLUS_004.25
```

Expected file identity:

```text
Size:    425984 bytes
SHA-1:   1dac75ee3a0ef5a62e025a85183076fa1a6cf824
SHA-256: ab280169ed52906589b8353a00c5cb4e9851da21d1023c98569de51958a44012
```

The original executable is not included in this repository.

## Setup

### 1. Clone the repository

Clone the repository with all Git submodules:

```bash
git clone --recursive https://github.com/plinkr/Wild9-Decompilation.git
cd Wild9-Decompilation
```

If the repository was cloned without `--recursive`, initialize the submodules:

```bash
make tools
```

### 2. Python environment

Create the Python virtual environment and install pinned dependencies:

```bash
make install
```

This installs `splat64` and `spimdisasm` into `.venv`.

Whenever you execute Python scripts or tools directly without Make, you must run them within this virtual environment. You can either activate the virtual environment in your current shell:

```bash
source .venv/bin/activate
python scripts/extract_psx_exe.py ...
```

Or invoke the virtual environment Python interpreter directly without activating:

```bash
.venv/bin/python scripts/extract_psx_exe.py ...
```

### 3. Toolchain installation

The matching build requires GCC 2.8.1 PSX, the Cygnus GCC 2.7.2 snapshot `pre970318` and GNU binutils 2.42 (`mipsel-linux-gnu`). All three are installed into `tools/toolchain/` without modifying system packages or requiring root access.

Install them with the Makefile:

```bash
make toolchain
```

This downloads the precompiled GCC 2.8.1 PSX archive (`decompals/old-gcc` release `0.17`), the `pre970318` compiler (`sozud/psy-q-compilers` release `v1.0.0`) and the Ubuntu Noble binutils 2.42 packages, validates their SHA-256 checksums, and extracts them into `tools/toolchain/`.

To verify that the in-tree toolchain is present:

```bash
make check-toolchain
```

If you prefer to download and unpack the packages manually, see `docs/TOOLCHAIN.md`.

### 4. Load the environment (required for commands without Make)

The Makefile automatically exports the private binutils `PATH` and `LD_LIBRARY_PATH` to all recipes, so executing `make` works without any manual environment setup.

However, to execute any commands without Make in your shell (such as `mipsel-linux-gnu-as`, `mipsel-linux-gnu-ld`, `mipsel-linux-gnu-objcopy`, or standalone compilation scripts), you must first load the binutils environment:

```bash
source scripts/binutils-env.sh
```

### 5. Install the original executable

Wild 9 (NTSC-U) ships as `SLUS_004.25`. You need this executable in `iso/us/` before building.

#### Extract it from your own Wild 9 disc image

If you have a Redump-style dump of Wild 9 (`.cue` + `.bin`, or a bare `.bin`), use the helper script in this repo:

```bash
.venv/bin/python scripts/extract_psx_exe.py "/path/to/Wild 9 (USA).cue"
```

The script reads the filesystem inside the dump, follows `SYSTEM.CNF` to the boot executable, and writes `SLUS_004.25` to the current directory. Then move it into place:

```bash
mkdir -p iso/us
mv SLUS_004.25 iso/us/SLUS_004.25
```

You can also pass the output path directly:

```bash
.venv/bin/python scripts/extract_psx_exe.py "/path/to/Wild 9 (USA).bin" iso/us/SLUS_004.25
```

#### Or copy it manually

If you already have `SLUS_004.25` extracted (for example from DuckStation's disc browser), just place it at:

```bash
mkdir -p iso/us
cp /path/to/SLUS_004.25 iso/us/SLUS_004.25
```

Either way, the final layout must be:

```text
iso/us/SLUS_004.25
```

### 6. Verify the toolchain

Verify the installed tools:

```bash
make versions
make check-toolchain
```

## Build

### Splat disassembly and per-function splitting

Disassemble the original binary and generate per-function assembly:

```bash
make split
```

Splat disassembles the main code segment into a single file, `asm/800.s`, but does not split it into functions. `make split` runs both stages:

1. Splat disassembles `iso/us/SLUS_004.25` into `asm/800.s` and data files.
2. `scripts/split_800_functions.py` writes each function from `asm/800.s` to `asm/nonmatchings/main/<function>.s`.

On a clean checkout, `make` (or `make all`) runs both stages automatically before building.

### Re-splitting functions without re-running Splat

If `asm/800.s` already exists and you only want to regenerate the per-function files under `asm/nonmatchings/main/`:

```bash
make split-functions
```

You can also run the script directly using the virtual environment:

```bash
.venv/bin/python scripts/split_800_functions.py asm/800.s asm/nonmatchings/main
```

### Recreating src/main.c (opt-in)

The repository provides a script to regenerate `src/main.c` with an `INCLUDE_ASM` stub for every function found in `asm/800.s`:

```bash
make generate-includes
```

Or run the script directly using the virtual environment:

```bash
.venv/bin/python scripts/generate_include_asm.py asm/800.s src/main.c
```

This is opt-in because `src/main.c` is the primary translation unit tracked in git. As functions are decompiled and matched, their `INCLUDE_ASM` calls are replaced with `#include "functions/func_XXXXXXXX.c"`. If `make split` or `make build` regenerated `src/main.c` automatically, it would wipe out all promoted C functions. Only run `make generate-includes` if you are bootstrapping from scratch or intentionally resetting the translation unit.

### Building and verifying

Build and verify the baseline all-assembly reference:

```bash
make original-verify
```

Build the target executable:

```bash
make build
```

Verify that the built executable matches the original:

```bash
make verify
```

The build process starts from the byte-exact reference and replaces promoted functions defined in `src/main.c`. Each promoted function is matched independently before its bytes are patched into the final executable.

## Matching

Each decompiled function lives in its own file under:

```text
src/functions/<function>.c
```

A function is called `func_XXXXXXXX` after its address until `symbols/slus_004.25.txt` names it (`Name = 0x8005xxxx; // type:func`); the Sony library functions carry their PsyQ names. The scripts look addresses up through `scripts/layout.py`. After adding a name, re-split (`rm build/.splat.stamp build/.split-functions.stamp && make prepare`, then `git checkout -- include/include_asm.h`), rename `src/functions/func_XXXXXXXX.c` with `git mv` and replace the identifier in `src/`, `include/` and `config/handwritten_functions.txt`.

To build and compare a standalone function against the original binary:

```bash
make match FUNCTION=func_XXXXXXXX
```

For example:

```bash
make match FUNCTION=func_800101A4
```

A successful match prints:

```text
func_800101A4: MATCH
```

The executable holds two kinds of code, built by different toolchains. `scripts/layout.py` decides which one builds a function: everything from `_bu_init` (`0x800571C4`) on is the Sony library (PsyQ 4.2; `scripts/psyq_map.py map` lists its objects and function names), everything before it is game code.

Game functions:

```text
src/functions/<function>.c
    -> C preprocessor (CPP)
    -> GCC 2.8.1 PSX, -O2 -G8 -fno-builtin
    -> scripts/prepare_function_asm.py (small-data handling and ASPSX
       delay-slot store preparation via scripts/aspsx_delay_slot.py)
    -> maspsx (ASPSX 2.77 translation)
    -> GNU assembler 2.42 (mipsel-linux-gnu-as)
    -> scripts/link_function.py (standalone link at original address)
    -> scripts/match_function.py (byte comparison against original binary)
```

Sony library functions:

```text
src/functions/<function>.c
    -> C preprocessor (CPP)
    -> cc1 of GCC cygnus-2.7.2 pre970318, -O2 -G0 -fno-builtin
    -> scripts/prepare_sdk_asm.py (`move` written as `addu`)
    -> GNU assembler 2.42 in reorder mode (-O2 -G0), no maspsx
    -> scripts/link_function.py, scripts/match_function.py
```

`-fno-builtin` keeps calls to the library's `memcpy`, `strcpy`, `strlen` and the like as calls: GCC would otherwise treat those names as builtins it may expand or fold.

Sony shipped the library prebuilt. Its compiler, a Cygnus GCC 2.7.2 snapshot of March 1997, fills branch delay slots itself but leaves the epilogue's `jr $ra` slot and global addressing to the assembler, which is why the library's `jr $ra` slots, `$at` addressing and load-delay `nop` placement differ from the game code.

`tools/maspsx` points to a fork (`github.com/plinkr/maspsx`) that adds the ASPSX `nop` between `mflo`/`mfhi`, a load and a `mult`/`div`. The Makefile does not track maspsx files: after changing them, rebuild the function objects.

`scripts/prepare_function_asm.py` also handles small-data preparation before invoking maspsx, and `scripts/aspsx_delay_slot.py` restores the ASPSX expansion of bare macro stores that belong in a jump delay slot (`lui $at,%hi(sym)` hoisted before the jump, `sw $reg,%lo(sym)($at)` in the slot). The delay-slot rewrite only applies where the reference assembly proves the store is a delay-slot instruction.

### Per-function compiler flags

Some parts of the original executable were compiled with different flags. A function that needs one declares it in its own C file, on a line of its own:

```c
// CFLAGS: <flag>
```

The `%.gcc.s` rule reads that line and appends the flags to the compiler command. Only flags listed in `FUNCTION_CFLAGS_ALLOWED` in the `Makefile` are accepted; anything else stops the build. The directive applies to the standalone pipeline (`make match`, `make build`, `make verify`), which produces the patched executable. `src/main.c` (`make c`) is one translation unit and ignores it.

No function uses a flag and the allowed list is empty. Add a flag to it only when a function proves it needs one; the Sony library compiler (GCC cygnus-2.7.2 pre970318) rejects GCC 2.8.1 options such as `-mno-split-addresses`.

Use the directive only when the C is already correct and the flag is the sole remaining difference, verified by matching with and without it.

### Progress categories

`scripts/generate_objdiff_config.py` puts every function in the `main` category and in one of:

- `game`: game code, everything before `0x800571C4`.
- `sdk`: the Sony library linked after the game (libapi, libetc, libc, libgpu, libgte, libspu, libcd, libpress, ...), from `_bu_init` (`0x800571C4`) on.

Functions listed in `config/handwritten_functions.txt` were hand-written assembly in the original (BIOS call stubs and a few routines with `$at` and trapping arithmetic). They stay as `INCLUDE_ASM` permanently, are also tagged `handwritten`, and count as matched and complete, because the original assembly is their source. Add a function there only when the assembly proves it cannot come from the compiler, and give the reason on its line.

`make objdiff-report` prints the totals for each category.

## Development Workflow

### 1. Decompiling a function

Find an unpromoted function in `src/main.c`. Unpromoted functions appear as:

```c
INCLUDE_ASM("asm/nonmatchings/main", func_XXXXXXXX);
```

The disassembled assembly generated by `make split` is located at:

```text
asm/nonmatchings/main/func_XXXXXXXX.s
```

If `asm/nonmatchings/main/` is missing, run `make split-functions` to regenerate it from `asm/800.s`.

Create a standalone C source file:

```bash
$EDITOR src/functions/func_XXXXXXXX.c
```

Write the C implementation using fixed-width types from `include/types.h` and shared declarations from `include/functions.h`, `include/globals.h`, and `include/decomp.h`.

### 2. Testing and matching

Compile and compare the function:

```bash
make match FUNCTION=func_XXXXXXXX
```

Iterate on the C code until `make match` reports `MATCH`. Decompilation helper submodules under `tools/` (such as `asm-differ` or `decomp-permuter`) can be used to analyze differences.

### 3. Promoting a matched function

Once `make match` succeeds, promote the function:

```bash
make promote FUNCTION=func_XXXXXXXX
```

`make promote` performs the following steps:
1. Verifies the standalone match with `make match`.
2. Replaces the `INCLUDE_ASM("asm/nonmatchings/main", func_XXXXXXXX);` line in `src/main.c` with `#include "functions/func_XXXXXXXX.c"`.
3. Rebuilds the executable with `make build`.
4. Runs `make verify` to ensure the entire binary matches byte-for-byte.
5. If verification fails, it automatically restores `src/main.c` from backup.

### 4. Formatting

Format C source and header files:

```bash
make format
```

This applies the `.clang-format` rules and prepends the project SPDX license identifier to any C or header file that lacks it:

```c
// SPDX-License-Identifier: AGPL-3.0-or-later
```

Do not alter code purely for formatting if the change modifies the generated assembly. Refer to `docs/STYLE.md` for coding and formatting conventions.

## Project Structure

```text
src/
  main.c
      Main translation unit containing promoted C includes and remaining INCLUDE_ASM macros.
  functions/
      Standalone C source files, one per decompiled function.

include/
  types.h
      Fixed-width integer types (u8, s8, u16, s16, u32, s32, bool).
  functions.h
      Shared function declarations.
  globals.h
      Shared game global variable declarations.
  decomp.h
      Decompilation helpers, hardware structures, and macros.
  include_asm.h
      INCLUDE_ASM and INCLUDE_RODATA macro definitions.
  macro.inc
      Assembler macros.
  labels.inc
      Assembler label declarations.
  gte_macros.inc
      PlayStation Geometry Transformation Engine (GTE) assembly macros.
  gte.h
      GTE inline assembly macros for game C code (gte_ldv0, gte_rtps, ...).
  psyq/
      Types and declarations of the Sony PsyQ libraries.

config/handwritten_functions.txt
      Functions that were hand-written assembly in the original; kept as INCLUDE_ASM.
config/slus_004.25/
  splat.yaml
      Splat disassembly and section split configuration.
  toolchain.json
      Game and Sony library toolchains, for reference (not read by the build).
  SLUS_004.25.sha1
      SHA-1 checksum of the original executable.
  SLUS_004.25.sha256
      SHA-256 checksum of the original executable.

symbols/
  slus_004.25.txt
      Named functions (splat `type:func`): the entry point and the PsyQ
      library names from `scripts/psyq_map.py map`.

scripts/
  binutils-env.sh
      Sets PATH and LD_LIBRARY_PATH for the private binutils 2.42 environment.
  extract_psx_exe.py
      Extracts the boot executable from a .cue/.bin disc image.
  split_800_functions.py
      Splits asm/800.s into per-function assembly files in asm/nonmatchings/main/.
  generate_include_asm.py
      Generates src/main.c with INCLUDE_ASM stubs from asm/800.s (opt-in).
  match_function.py
      Compares standalone function binary against the original executable.
  link_function.py
      Links a standalone function object at its original address.
  prepare_function_asm.py
      Prepares the GCC assembly of a game function before passing it to maspsx.
  prepare_sdk_asm.py
      Prepares the compiler output of a Sony library function for GNU as.
  layout.py
      Game/Sony library boundary and function name to address lookup; picks
      the toolchain for each function.
  psyq_map.py
      Identifies PsyQ 4.2 library objects and function names from signatures.
  prepare_main_asm.py
      Prepares main translation unit assembly output.
  aspsx_delay_slot.py
      ASPSX-compatible expansion of bare macro stores that belong in a jump
      delay slot (used by the two prepare scripts above).
  promote_function.py
      Replaces INCLUDE_ASM entries with C includes in src/main.c.
  normalize_splat_config.py
      Normalizes generated Splat split configuration.
  inspect_psx_exe.py
      Parses and displays PlayStation executable header information.
  check_prototypes.py
      Verifies header prototypes match C function signatures.
  sort_declarations.py
      Sorts declarations in header files.
  generate_objdiff_config.py
      Generates the objdiff project configuration used for progress reports.

docs/
  STYLE.md
      C style guide, naming conventions, and matching guidelines.
  TOOLCHAIN.md
      Detailed toolchain setup instructions and package references.
  REPOSITORY.md
      Repository clean-room reverse engineering policy.

tools/
  Git submodules for decompilation tooling and local toolchain files.
```

Generated assembly (`asm/`), per-function assembly (`asm/nonmatchings/main/`), linker scripts, object files, and build outputs (`build/`) are ignored by Git.

## Useful Commands

```bash
make help                           # Show available Makefile targets
make tools                          # Initialize the Git submodules
make install                        # Create .venv and install pinned Python dependencies
make toolchain                      # Install GCC 2.8.1, GCC pre970318 and binutils 2.42 in-tree
make check-toolchain                # Report whether the in-tree toolchain is present
make versions                       # Print Python, splat, and spimdisasm versions
make info                           # Display PS-X EXE header fields
make fingerprint                    # Record SHA-1 and SHA-256 of the target binary
make split                          # Run Splat and regenerate per-function ASM
make split-functions                # Regenerate asm/nonmatchings/main/ from asm/800.s
make generate-includes              # Regenerate src/main.c INCLUDE_ASM stubs
make original-verify                # Build and verify the baseline assembly reference
make build                          # Build the final executable with promoted functions
make verify                         # Compare build/SLUS_004.25 with the original
make match FUNCTION=func_XXXXXXXX   # Build and match a single function
make promote FUNCTION=func_XXXXXXXX # Promote a matched function in src/main.c
make check-prototypes               # Verify header prototypes against C definitions
make sort-declarations              # Sort declarations in functions.h and globals.h
make objdiff-report                 # Write .decomp/report.json (needs objdiff-cli)
make format                         # Format C/header files with clang-format
make clean                          # Remove build artifacts and nonmatchings
make distclean                      # Remove build artifacts and Python virtualenv
```

## Contributing

- Keep one decompiled function per file under `src/functions/<function>.c`.
- Keep promoted functions in original address order in `src/main.c`.
- Follow the conventions in `docs/STYLE.md`.
- Before submitting a pull request, run:
  ```bash
  make format
  make verify
  ```
- Do not commit original game executables, disc images, extracted assets, generated assembly, object files, or other build artifacts.

## License

Project source code, scripts, configuration, and documentation are licensed under the GNU Affero General Public License version 3. See `LICENSE.md`.

The Wild 9 executable, disc data, artwork, audio, and other original game assets are copyrighted by their respective rights holders and are not licensed by this project. The Wild 9 (c) 1998 Shiny.
