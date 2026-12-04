// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_4.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
static inline s32 gpu_reset(s32 mode) {
    D_800755B0 = SetIntrMask(0);
    D_800755A4 = 0;
    D_800755A0 = D_800755A4;
    switch (mode & 7) {
    case 0:
    case 5:
        *D_8007558C = 0x401;
        *D_8007559C |= 0x800;
        *D_80075580 = 0;
        func_8005CC78(D_80078548, 0, 0x100);
        func_8005CC78((void*)D_8007F700, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_8007558C = 0x401;
        *D_8007559C |= 0x800;
        *D_80075580 = 0x02000000;
        *D_80075580 = 0x01000000;
        break;
    }
    SetIntrMask(D_800755B0);
    return !(mode & 7) ? func_8005C798(mode) : 0;
}

s32 func_8005C654(void) {
    if (D_800755B4 < VSync(-1) || D_800755B8[0]++ > 0xF0000) {
        *D_80075580;
        printf(D_800696E4, (D_800755A0 - D_800755A4) & 0x3F, *D_80075580,
               *D_8007558C, *D_80075584);
        gpu_reset(1);
        return -1;
    }
    return 0;
}
