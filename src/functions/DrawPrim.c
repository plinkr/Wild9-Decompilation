// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void DrawPrim(void* p) {
    s32 len = ((P_TAG*)p)->len;

    D_80075470->sync(0);
    D_80075470->cwb((u32*)&((P_TAG*)p)->r0, len);
}
