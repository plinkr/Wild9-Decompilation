// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_8003C9FC(void) {
    s32 i;
    s32 j;

    D_8007B350.vars.unk30C = 2;
    D_8007B350.vars.unk310 = 0;
    D_80077990 = 10;
    D_800778BC = -1;
    D_8007D3E0[0] = 0;
    D_80077A60 = NULL;
    D_8007D3E0[1] = 0;
    D_8007D3E0[2] = 0;
    for (i = 0; i < 2; i++) {
        D_8007BD18[i].unk14 = 0;
        for (j = 0; j < 20; j++) {
            D_8007BD18[i].unkC4[j] = NULL;
        }
    }
}
