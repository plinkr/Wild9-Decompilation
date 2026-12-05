// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8001C40C(func_8001C40C_Line* line, func_8001C470_Xy* xy, u32 color) {
    u32* ot;

    line->xy[0] = xy[0];
    line->xy[1] = xy[1];
    line->xy[2] = xy[2];
    line->xy[3] = xy[3];
    line->rgbc.word = color;
    line->rgbc.c.code = 0x4C;
    ot = &DAT_800779A4[0][10];
    line->pad = 0x55555555;
    line->tag = *ot | 0x06000000;
    *ot = (u32)line & 0xFFFFFF;
}
