// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80021120(s32 arg0) {
    s32 i;

    for (i = 0; i < 100; i++) {
        if (!(D_8007C2D8[i].flags & 1)) {
            D_8007C2D8[i].flags = 0;
        }
    }
    D_80077584 = (arg0 + 15) & ~15;
}
