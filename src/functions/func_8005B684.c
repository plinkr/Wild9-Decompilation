// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 func_8005B684(RECT* rect, u32 color) {
    rect->w = rect->w < 0
                  ? 0
                  : (rect->w > D_80075478.w - 1 ? D_80075478.w - 1 : rect->w);
    rect->h = rect->h < 0
                  ? 0
                  : (rect->h > D_80075478.h - 1 ? D_80075478.h - 1 : rect->h);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        D_80078500[0] = ((u32)D_80078528 & 0xFFFFFF) | 0x08000000;
        D_80078500[1] = 0xE3000000;
        D_80078500[2] = 0xE4FFFFFF;
        D_80078500[3] = 0xE5000000;
        D_80078500[4] = 0xE6000000;
        D_80078500[5] =
            0xE1000000 | (*D_80075580 & 0x7FF) | ((color >> 31) << 10);
        D_80078500[6] = (color & 0xFFFFFF) | 0x60000000;
        D_80078500[7] = *(u32*)&rect->x;
        D_80078500[8] = *(u32*)&rect->w;
        D_80078528[0] = 0x03FFFFFF;
        D_80078528[1] = func_8005BE30(3) | 0xE3000000;
        D_80078528[2] = func_8005BE30(4) | 0xE4000000;
        D_80078528[3] = func_8005BE30(5) | 0xE5000000;
    } else {
        D_80078500[0] = 0x05FFFFFF;
        D_80078500[1] = 0xE6000000;
        D_80078500[2] =
            0xE1000000 | (*D_80075580 & 0x7FF) | ((color >> 31) << 10);
        D_80078500[3] = (color & 0xFFFFFF) | 0x02000000;
        D_80078500[4] = *(u32*)&rect->x;
        D_80078500[5] = *(u32*)&rect->w;
    }
    func_8005BDE8(D_80078500);
    return 0;
}
