// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/wVaJG

#include "functions.h"
#include "globals.h"

void func_80010254(void) {
    func_80010254_Line* line;
    u32* ot;

    line = func_8001E920(2 * sizeof(func_80010254_Line));
    if (line != NULL) {
        func_8001EBF8(line);

        line->xy0 = 0x00140010;
        line->xy1 = 0x00140130;
        line->xy2 = 0x00E00130;
        line->rgbc.word = 0x8080;
        line->rgbc.c.code = 0x48;
        ot = &DAT_800779A4[0][10];
        line->pad = 0x55555555;
        line->tag = *ot | 0x05000000;
        *ot = (u32)line & 0xFFFFFF;
        line++;

        line->xy0 = 0x00140010;
        line->xy1 = 0x00E00010;
        line->xy2 = 0x00E00130;
        line->rgbc.word = 0x8080;
        line->rgbc.c.code = 0x48;
        ot = &DAT_800779A4[0][10];
        line->pad = 0x55555555;
        line->tag = *ot | 0x05000000;
        *ot = (u32)line & 0xFFFFFF;
    }
}
