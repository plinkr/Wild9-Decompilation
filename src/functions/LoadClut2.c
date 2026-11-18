// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/gpu/ext.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"

u16 LoadClut2(u32* clut, s32 x, s32 y) {
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.w = 0x10;
    rect.h = 1;
    LoadImage(&rect, clut);
    return GetClut(x, y);
}
