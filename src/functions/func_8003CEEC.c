// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/DY5eg

#include "types.h"
#include "globals.h"
#include "decomp.h"
#include "functions.h"

void func_8003CEEC(void) {
    s32* grid;
    s32 i;
    s32 j;
    s32 cell;
    s32 r;

    D_80077838 = 1;
    grid = D_80077AC4;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            if (i >= 6 && i < 10 && j >= 6 && j < 10) {
                grid[i * 16 + j] = 1;
            } else {
                grid[i * 16 + j] = 0;
            }
        }
    }

    for (i = 0; i < D_80077A44->count; i++) {
        D_80077848[i] = 0;
        D_80077AFC[i].vx = func_8001F7B4() & 0x7FFF;
        D_80077AFC[i].vz = func_8001F7B4() & 0x7FFF;
        cell = (D_80077AFC[i].vx >> 11) * 16 + (D_80077AFC[i].vz >> 11);
        if (D_80077AC4[cell] == D_80077838) {
            D_80077920[i] = (func_8001F7B4() & 3) + 1;
            continue;
        }
        D_80077AC4[cell] = D_80077838;
        D_80077920[i] = 0;
        D_80077AC0[i] = func_8001F7B4() & 0xFFF;
        D_80077B5C[i] = 0;
        if (D_80077A44 == &D_8006FA94) {
            D_80077B60[i] = 0;
        }
        D_80077A0C[i] = func_8001F7B4() & 1;
        if ((func_8001F7B4() & 0xFFF) >= 0xE75) {
            if (D_80077A44 == &D_8006F9A4 &&
                (func_8001F7B4() & 0xFFF) >= 0xE75) {
                D_80077A0C[i] = 4;
            } else {
                D_80077A0C[i] += 2;
                if (D_80077A44->unk40 == 1 && D_80077A0C[i] == 2) {
                    D_80077AC0[i] = 0;
                }
            }
        }
        r = func_8001F7B4();
        D_80077AFC[i].vy = 0;
        D_80077AFC[i].vx = ((D_80077AFC[i].vx - 0x4000) & -0x800) + (r & 0x3FF);
        r = func_8001F7B4();
        D_80077AFC[i].vz = ((D_80077AFC[i].vz - 0x4000) & -0x800) + (r & 0x3FF);
    }
}
