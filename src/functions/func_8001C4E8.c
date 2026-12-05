// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

func_8001C4E8_Line* func_8001C4E8(
    func_8001C4E8_Line* line, func_8001C470_Xy* xy, u32 color) {
    u32* ot;

    if (func_8001C470(xy, 2) != 0) {
        return line;
    }
    line->xy[0] = xy[0];
    line->xy[1] = xy[1];
    line->rgbc.word = color;
    line->rgbc.c.code = 0x40;
    ot = &DAT_800779A4[0][10];
    line->tag = *ot | 0x03000000;
    *ot = (u32)line & 0xFFFFFF;
    return line - 1;
}
