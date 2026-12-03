// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_8003C1E4(s32 delta) {
    s32 i;

    D_8007BF40[0] += delta;
    D_8007B2D0[0] += delta;
    D_8007D420[0] += delta;
    D_8007D410[0] += delta;
    D_8007D3E0[0] += delta;
    for (i = 0; i < 2; i++) {
        if (D_8007BD18[i].unk0 != 0) {
            D_8007BD18[i].unk0 += delta;
        }
    }
    for (i = 0; i < D_80077A44->count; i++) {
        D_80077AFC[i].vx += delta;
    }
}
