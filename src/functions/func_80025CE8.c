// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Draws the strings func_80025E3C queued in D_8007B8C8, one character at a
// time, each advancing by the width func_800259E0 returns.
void func_80025CE8(void) {
    s32 i;

    if (D_8007C8C0[0].obj == NULL) {
        return;
    }
    for (i = 0; i < D_800777CC; i++) {
        s32 x = D_8007B8C8[i].x;
        u8* str = D_8007B8C8[i].unk0;
        s32 y = D_8007B8C8[i].y;
        D_8006E448_Entry* colors = &D_8006E448[D_8007B8C8[i].unkC];
        s32 index = D_8007B8C8[i].unk10;

        if (D_8007C8C0[index].obj != NULL) {
            while (*str != 0) {
                x += func_800259E0(*str++, x, y, colors, index);
            }
        }
    }
}
