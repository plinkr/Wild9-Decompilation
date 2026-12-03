// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_8003C2B4(s32 delta) {
    s32 i;

    D_8007BF40[2] += delta;
    D_8007B2D0[2] += delta;
    D_8007D420[2] += delta;
    D_8007D410[2] += delta;
    D_8007D3E0[2] += delta;
    for (i = 0; i < 2; i++) {
        if (D_8007BD18[i].unk8 != 0) {
            D_8007BD18[i].unk8 += delta;
        }
    }
    for (i = 0; i < D_80077A44->count; i++) {
        D_80077AFC[i].vz += delta;
    }
}
