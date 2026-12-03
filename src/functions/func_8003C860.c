// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8003C860(void) {
    s32 y;
    s32 shade;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_8007D198[i] >= 0) {
            if (D_8007D198[i] == 0) {
                D_8007C2C0[i]->unk14 =
                    ((func_8001F7B4() & 0x1FFF) - 0x1000) << 12;
                if (D_80077A44 != &D_8006F8B4 || (func_8001F7B4() & 1)) {
                    y = -(func_8001F7B4() & 0x7FF) - 0x300;
                } else {
                    y = (func_8001F7B4() & 0x7FF) + 0x300;
                }
                D_8007C2C0[i]->unk18 = y << 12;
                D_8007C2C0[i]->sprite->unk4 = func_8001F7B4() & 0x7F;
            } else {
                D_8007C2C0[i]->unk14 += (D_80077B88 >> 1) << 12;
                if (D_8007D198[i] < 9) {
                    shade = D_8007D198[i] * 32 - 1;
                } else if (D_8007D198[i] < 16) {
                    shade = 0x200 - D_8007D198[i] * 32;
                } else {
                    D_8007D198[i] = -(func_8001F7B4() & 0x3F);
                    shade = 0;
                }
                D_8007C2C0[i]->unkC.c.r = shade;
                D_8007C2C0[i]->unkC.c.g = shade;
                D_8007C2C0[i]->unkC.c.b = shade;
            }
        }
        D_8007D198[i]++;
    }
}
