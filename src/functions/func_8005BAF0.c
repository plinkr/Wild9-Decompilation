// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 func_8005BAF0(RECT* rect, u32* data) {
    s32 words;
    s32 blocks;
    s32 rest;

    func_8005C620();
    rect->w =
        rect->w < 0 ? 0 : (rect->w > D_80075478.w ? D_80075478.w : rect->w);
    rect->h =
        rect->h < 0 ? 0 : (rect->h > D_80075478.h ? D_80075478.h : rect->h);
    words = (rect->w * rect->h + 1) / 2;
    if (words <= 0) {
        return -1;
    }
    rest = words % 16;
    blocks = words / 16;
    while (!(*D_80075580 & 0x04000000)) {
        if (func_8005C654()) {
            return -1;
        }
    }
    *D_80075580 = 0x04000000;
    *D_8007557C = 0x01000000;
    *D_8007557C = 0xC0000000;
    *D_8007557C = *(u32*)&rect->x;
    *D_8007557C = *(u32*)&rect->w;
    while (!(*D_80075580 & 0x08000000)) {
        if (func_8005C654()) {
            return -1;
        }
    }
    while (--rest != -1) {
        *data++ = *D_8007557C;
    }
    if (blocks) {
        *D_80075580 = 0x04000003;
        *D_80075584 = data;
        *D_80075588 = (blocks << 16) | 0x10;
        *D_8007558C = 0x01000200;
    }
    return 0;
}
