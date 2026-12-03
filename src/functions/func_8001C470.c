// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8001C470(func_8001C470_Xy* xy, s32 count) {
    s32 clip;
    s32 code;
    s32 i;
    s32 maxX;
    s32 maxY;
    s16 x;
    s16 y;

    clip = -1;
    maxX = D_80081258.unkC;
    maxY = D_80081258.unkE;
    for (i = 0; i < count; i++) {
        x = xy->v.x;
        y = xy->v.y;
        code = x < 0;
        if (y < 0) {
            code |= 4;
        }
        if (maxX < x) {
            code |= 2;
        }
        if (maxY < y) {
            code |= 8;
        }
        clip &= code;
        if (clip == 0) {
            return 0;
        }
        xy++;
    }
    return clip;
}
