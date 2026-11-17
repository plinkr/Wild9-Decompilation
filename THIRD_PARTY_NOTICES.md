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
them.

Used here:

- The LIBPAD functions in `src/functions/` whose header says `Ported from
  eternal-silver-sssc-decomp`, from `decomp/SLUS_006.28/src/libpad_*.c`.
- The `PadIntRP`, `PadIntr`, `PadSio`, `PadActInfo`, `PadCombInfo` and
  `PadInfo` types in `include/psyq/libpad.h`, from
  `decomp/SLUS_006.28/include/psyq_private.h`.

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
