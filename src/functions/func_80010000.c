// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/xKTeB

#include "types.h"
#include "decomp.h"
#include "globals.h"

void func_80010000(void) {
    D_8007B350_Type* base;
    s32 temp_v0;
    s32 temp_v1;

    base = &D_8007B350;

    if (base->unkF0 != 0) {
        temp_v1 = D_8007C78C[0];
        base->unk0[15] = 0x3C;

        if (temp_v1 != 0) {
            base->unk0[16] = 0x384;
            return;
        }

        temp_v0 = base->unk0[16] - 1;
        base->unk0[16] = temp_v0;
        if (temp_v0 <= 0) {
            base->unk110 = 1;
            D_8007754C = 2;
        }
    } else {
        base->unk0[16] = 0x384;

        if ((D_8007C78C[0] & 0x30000000) ||
            (((D_8007C78C[0] & 0x3000) == 0x3000) && (base->unk0[15] < 0x3C))) {
            if (base->unk0[15] > 0) {
                base->unk0[15] = base->unk0[15] - 1;
                return;
            }
            return;
        }

        D_8007B350.unk0[15] = 0x3C;
    }
}
