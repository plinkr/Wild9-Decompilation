# Repository policy

This is a clean-room matching-decompilation project. The repository contains
source code, configuration, scripts, documentation and Git submodules for the
tools.
Code ported from other projects is listed in `THIRD_PARTY_NOTICES.md`.

The source is C, except the functions that were assembly in the original
(`config/handwritten_functions.txt`): their source is assembly, written from the
disassembly with named symbols, under `src/game/` and `src/sdk/`. The data the
code needs (tables, strings) is in the source too.

Original Wild 9 binaries, disc images, extracted copyrighted assets and the
generated disassembly stay outside version control; `.gitignore` excludes
them (`/iso/`, `SLUS_*`, `*.bin`, `/assets/`, `/asm/` and similar patterns).

The checks compare with a copy of the game that you provide (see
"Requirements" in `README.md`).
