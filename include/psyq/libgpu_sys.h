// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_5.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBGPU_SYS_H
#define WILD9_PSYQ_LIBGPU_SYS_H

#include "functions.h"
#include "globals.h"

// SYS.OBJ's set_alarm (func_8005C620), inlined by the functions after it:
// the GPU timeout is 240 vertical blanks from now.
static inline void gpu_set_alarm(void) {
    D_800755B4 = VSync(-1) + 0xF0;
    D_800755B8[0] = 0;
}

#endif
