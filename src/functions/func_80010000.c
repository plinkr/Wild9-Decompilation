// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/xKTeB

#include "types.h"
#include "decomp.h"
#include "globals.h"

void func_80010000(void) {
    D_8007B350_Type* base;
    s32 temp_v0;
    s32 temp_v1;

    base = &D_8007B350.vars;

    if (base->unkF0 != 0) {
        temp_v1 = D_8007C788[0].unk4;
        base->unk3C = 0x3C;

        if (temp_v1 != 0) {
            base->unk40 = 0x384;
            return;
        }

        temp_v0 = base->unk40 - 1;
        base->unk40 = temp_v0;
        if (temp_v0 <= 0) {
            base->unk110 = 1;
            D_8007754C = 2;
        }
    } else {
        base->unk40 = 0x384;

        if ((D_8007C788[0].unk4 & 0x30000000) ||
            (((D_8007C788[0].unk4 & 0x3000) == 0x3000) &&
             (base->unk3C < 0x3C))) {
            if (base->unk3C > 0) {
                base->unk3C = base->unk3C - 1;
                return;
            }
            return;
        }

        D_8007B350.vars.unk3C = 0x3C;
    }
}
