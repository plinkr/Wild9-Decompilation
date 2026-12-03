// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8003BA2C(Entity* ent) {
    if (D_8007B350.vars.unkC8 & 0x400) {
        func_80052ED4(D_800777A8, 4, NULL, &D_8007C218, 0);
    } else {
        func_80052ED4(D_800777A8, 0, NULL, &D_8007C218, 0);
    }
}
