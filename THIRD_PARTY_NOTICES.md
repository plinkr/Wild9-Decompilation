# Third-party notices

The files listed here contain code or type definitions taken from other
decompilation projects under licenses compatible with this project's
AGPL-3.0-or-later. Each such file names its source in its header (`Ported from
<project> <path>`). The C was adapted to this project's names, addresses and
headers and re-verified byte for byte against `SLUS_004.25`.

These projects decompile Sony Computer Entertainment's PsyQ libraries. The
licenses below cover their authors' work, not Sony's code.

## eternal-silver-sssc-decomp

<https://github.com/bashalarmistdecomp/eternal-silver-sssc-decomp>, a matching
decompilation of *Lunar: Silver Star Story Complete* (`SLUS_006.28`), taken at
commit `a8a4aaa`. Its `NOTICE.md` states that its C derives from the game's
program and Sony's PsyQ 4.5 libraries, and that its license grants nothing in
them. Its own files credit sotn-decomp, psyz and psy-q-decomp for parts
they match; their notices are in its `LICENSES/` directory.

Used here:

- The files under `src/sdk/` whose header says `Ported from
  eternal-silver-sssc-decomp`, from `decomp/SLUS_006.28/src/lib*.c`.
- From `decomp/SLUS_006.28/include/psyq_private.h`: the `PadIntRP`, `PadIntr`,
  `PadSio`, `PadActInfo`, `PadCombInfo` and `PadInfo` types in
  `include/psyq/libpad.h`; the `GpuEnv`, `GpuTable` and `GpuQue` types in
  `include/psyq/libgpu.h`; the types in `include/psyq/libapi.h` (except
  `DeviceTable`) and `include/psyq/libetc.h`; `SpuVoiceReg`, `SpuRXX`,
  `SpuUnion` and `SPU_MALLOC` in `include/psyq/libspu.h`; `CdAlarm`, `CdlDIR`
  and `CdlLBA` in `include/psyq/libcd.h`.
- The `PadState*`, `InfoMode*` and `InfoAct*` constants in
  `include/psyq/libpad.h`, from the comments of
  `decomp/SLUS_006.28/src/libpad_padentry_1.c` and `libpad_padentry_2.c`.
- The names of the external data of `src/sdk/libpad/padmain.c` and
  `src/sdk/libpad/padif.c`, from `docs/spec/code/subsystems/psyq/libpad.md`.
- The `StFREE` to `StBUSY` constants in `include/psyq/libcd.h`, from the
  comments of `decomp/SLUS_006.28/src/libcd_c_011_1.c`.
- The names of `GPU_printf`, `GEnv`, `_qin` and `_qout` in
  `src/sdk/libgpu/sys.c`, from
  `docs/spec/code/subsystems/psyq/libgpu-libgs.md`.

```text
MIT License

Copyright (c) 2026 Bash Alarmist

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## psy-q-decomp

<https://github.com/sozud/psy-q-decomp>, a decompilation of Sony's PsyQ
libraries, one file per library object, taken at commit `9545d7a`.

Used here:

- The files under `src/sdk/` whose header says `Ported from psy-q-decomp`, from
  the file under `src/` that each header names. `src/sdk/libcd/cdread.c` comes
  from the 4.0 branch of `src/cd/cdread.c`.
- The `CdReadAttr`, `CdIntr` and `CdInitTab` types and the `CdlMAX*` constants
  in `include/psyq/libcd.h`, from `src/cd/cdread.c`, `src/cd/bios.c` and
  `src/cd/libcd.h`.
- The labels of `src/sdk/libcard/patch.s`, `src/sdk/libcard/end.s` and
  `src/sdk/libgte/patchgte.s`, from `src/card/gnu/patch.s`, `src/card/gnu/end.s`
  and `src/gte/gnu/patchgte.s`.
- The `DeviceTable` type in `include/psyq/libapi.h`, from
  `src/api/gnu/first.c`.
- `include/psyq/libds.h`, from `src/ds/dscb.c`.
- `include/psyq/libpress.h`, from `src/press/libpress.c`.
- `include/psyq/libc2.h`, from `src/c/sprintf.c`.
- The constants and `spu_short_delay` in `include/psyq/libspu.h`, from
  `src/spu/libspu_40.h` and `src/spu/libspu_i.h`.
- `HwCdRom`, `HwSPU`, `EvSpCOMP` and `EvSpDR` in `include/psyq/libapi.h`, from
  `include/psxsdk/kernel.h`.

```text
MIT License

Copyright (c) 2024 the psy-q-decomp contributors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice (including the next
paragraph) shall be included in all copies or substantial portions of the
Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## sotn-decomp

<https://github.com/Xeeynamo/sotn-decomp>, taken at commit `3a0957b`. The
repository is AGPL-3.0; this project is AGPL-3.0-or-later.

Used here: the `CdlCB`, `CdlLOC`, `CdlATV` and `StHEADER` types in
`include/psyq/libcd.h`, following its `include/psxsdk/libcd.h`, and the
public types in `include/psyq/libgpu.h`, following its
`include/psxsdk/libgpu.h`.

## dcb_decomp

<https://github.com/ReGame-Labs/dcb_decomp>, a matching decompilation of
*Digimon Digital Card Battle* (`SLUS_013.28`), taken at commit `6c9caf1`. Its
`src/main/psyq/` holds the PsyQ 4.7 library objects the game links, one file
per object.

Used here:

- `src/sdk/libc2/printf.c`, from `src/main/psyq/libc2_printf.c`.
- `src/sdk/libc2/prnt.c`, from `src/main/psyq/libc2_prnt.c`.
- `SetDrawStp`, `get_mode`, `LIMIT` and parts of `SetDrawEnv` and `SetDrawEnv2`
  in `src/sdk/libgpu/sys.c`, from `src/main/psyq/libgpu_p33.c` and
  `src/main/psyq/libgpu_sys_2.c`.
- `src/sdk/libgpu/p00.c`, from `src/main/psyq/libgpu_p00.c`.
- `src/sdk/libpress/build.c`, from `src/main/psyq/libgpu_sys_3.c`.
- The names `_ramsize` and `_stacksize` in `src/sdk/libsn/snmain.s`, from
  `src/main/main.c`.

```text
MIT License

Copyright (c) 2026 ReGame Labs

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## xenogears

<https://github.com/EtherAura/xenogears>, a decompilation of *Xenogears*,
taken at commit `21faace`. It is GPL-3.0-or-later, which section 13 of both
licenses allows to combine with this project's AGPL-3.0-or-later. The file
header here credits the xenogears contributors.

Used here: `src/sdk/libgte/fog_02.c`, from `src/main/psyq/libgte/fog_02.c`.

## Tools and toolchain

These are used to build or to decompile, and none of their files is tracked
in this repository. Each stays under its own license.

- The Git submodules under `tools/` (`.gitmodules`): asm-differ,
  decomp-permuter, m2c, m2ctx, maspsx (the fork
  <https://github.com/plinkr/maspsx>), mipsmatch and psx_psyq_signatures. Each
  has its license file in its own tree, except psx_psyq_signatures, which has
  none.
- The downloads of `make toolchain`, extracted into the untracked
  `tools/toolchain/`: the GCC 2.8.1 PSX and GCC 2.7.2 PSX builds of
  `decompals/old-gcc` release `0.17`, the GCC cygnus-2.7.2 `pre970318` build
  of `sozud/psy-q-compilers` release `v1.0.0`, and the Ubuntu Noble packages
  `binutils-mipsel-linux-gnu` and `libsframe1` (GNU binutils 2.42).
