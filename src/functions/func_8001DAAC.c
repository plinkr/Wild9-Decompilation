// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8001DAAC(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_8007C100[i].unk4 != 0) {
            if (--D_8007C100[i].unk4 > 0) {
                func_8001D96C(i, D_8007C100[i].unk0);
            } else {
                func_8001D96C(i, 0);
                D_8007C100[i].unk0 = 0;
            }
        }
        if (D_8007C100[i].unkC != 0) {
            if (--D_8007C100[i].unkC > 0) {
                func_8001D9B8(i, D_8007C100[i].unk8);
            } else {
                func_8001D9B8(i, 0);
                D_8007C100[i].unk8 = 0;
            }
        }
    }
}
