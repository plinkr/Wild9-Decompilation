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

- The files under `src/functions/` and `src/sdk/` whose header says `Ported
  from eternal-silver-sssc-decomp`, from `decomp/SLUS_006.28/src/lib*.c`.
- The `PadIntRP`, `PadIntr`, `PadSio`, `PadActInfo`, `PadCombInfo` and
  `PadInfo` types in `include/psyq/libpad.h`, the `GpuEnv`, `GpuTable` and
  `GpuQue` types in `include/psyq/libgpu.h`, and the types in
  `include/psyq/libapi.h`, `include/psyq/libetc.h` and
  `include/psyq/libspu.h`, from `decomp/SLUS_006.28/include/psyq_private.h`.
- `include/psyq/libcd_sys.h`, from `decomp/SLUS_006.28/src/libcd_sys_6.c`.
- `include/psyq/libcd_bios.h`, from `decomp/SLUS_006.28/src/libcd_bios_1.c`.
- `include/psyq/libgpu_sys.h`, from `decomp/SLUS_006.28/src/libgpu_sys_5.c`.
- `include/psyq/libc2_putchar.h`, from
  `decomp/SLUS_006.28/src/libc2_putchar.c`.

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
libraries, one file per library object, taken at commit `a3f7da2`.

Used here:

- The functions in `src/functions/` whose header says `Ported from
  psy-q-decomp`, from the file under `src/` that each header names. Five of
  them (`CdRead`, `CdReadBreak` and three helpers) come from the 4.0 branch
  of `src/cd/cdread.c`.
- The `CdReadAttr` type in `include/psyq/libcd.h`, from `src/cd/cdread.c`.
- `include/psyq/libapi_first.h` and the `DeviceTable` type in
  `include/psyq/libapi.h`, from `src/api/gnu/first.c`.
- `include/psyq/libc2.h`, from `src/c/sprintf.c`.
- `include/psyq/libspu_gaks.h`, from `src/spu/sr_gaks.c`, and
  `include/psyq/libspu_n2p.h`, from `src/spu/s_n2p.c`.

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

- `src/functions/printf.c`, from `src/main/psyq/libc2_printf.c`.
- `src/functions/prnt.c`, from `src/main/psyq/libc2_prnt.c`.
- `src/functions/func_8005B3A0.c`, from `src/main/psyq/libgpu_sys_2.c`.
- `src/functions/DecDCTvlcBuild.c`, from `src/main/psyq/libgpu_sys_3.c`.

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

Used here: `src/functions/SetFogNearFar.c`, from
`src/main/psyq/libgte/fog_02.c`.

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
