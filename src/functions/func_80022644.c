// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80022644(s32* pos, s32 arg1, s32 arg2) {
    s32 a = arg1 < 0 ? -arg1 : arg1;
    s32 b = D_8006C388[1] < 0 ? -D_8006C388[1] : D_8006C388[1];

    if (a >= b) {
        if (arg2 != 0) {
            D_8007758C = 1;
        }
        D_80077588 = arg1 > 0 ? 2 : -2;
        D_8006C388[1] = arg1;
        D_8007CDC8[0] = pos[0];
        D_8007CDC8[1] = pos[1];
        D_8007CDC8[2] = pos[2];
    }
}
