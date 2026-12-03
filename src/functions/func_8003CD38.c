// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8003CD38(void) {
    s32 i;
    s32 j;

    j = 0;
    for (i = 0; i < 35; i++) {
        while (j < D_80077A44->count &&
               !(D_80077848[j] == 1 &&
                 (D_80077A0C[j] == 0 || D_80077A0C[j] == 1))) {
            j++;
        }
        if (j < D_80077A44->count) {
            D_8007C160[i]->unk14 =
                (D_8007792C[j].vx << 12) -
                (D_8006FE08[(-D_80077808 + 0x400) & 0xFFF] >> 16) * 268;
            D_8007C160[i]->unk18 = (D_8007792C[j].vy - 16) << 12;
            D_8007C160[i]->unk1C =
                (D_8007792C[j].vz << 12) -
                (D_8006FE08[(-D_80077808 + 0x800) & 0xFFF] >> 16) * 268;
            D_8007C160[i]->sprite->unk4 = 0x80;
            D_8007C160[i]->unk3A = -D_80077808 + 0x400;
            j++;
        } else {
            D_8007C160[i]->unk14 = 0;
            D_8007C160[i]->unk18 = -10000 * 0x1000;
            D_8007C160[i]->unk1C = 0;
            D_8007C160[i]->sprite->unk4 = 1;
        }
    }
}
