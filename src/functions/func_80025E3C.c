// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Queues `str` for func_80025CE8: copies it into the D_800778F0 buffer (as
// far as the buffer allows) and records it in the next D_8007B8C8 entry.
void func_80025E3C(u8* str, s32 x, s32 y, u32 arg3, s32 index) {
    if (arg3 < 9 && D_8007C8C0[index].obj != NULL && D_800777CC < 50 &&
        D_80077A68 < D_80077B48 + 49) {
        D_8007B8C8[D_800777CC].unk0 = D_800778F0 + D_80077A68;
        D_8007B8C8[D_800777CC].x = x;
        D_8007B8C8[D_800777CC].y = y;
        D_8007B8C8[D_800777CC].unkC = arg3;
        D_8007B8C8[D_800777CC].unk10 = index;
        D_800777CC++;
        while (*str != 0 && D_80077A68 < D_80077B48 + 49) {
            D_800778F0[D_80077A68++] = *str++;
        }
        D_800778F0[D_80077A68++] = 0;
    }
}
