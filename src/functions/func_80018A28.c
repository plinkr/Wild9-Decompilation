// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80018A28(func_80019718_State* src, func_80019718_State* dst) {
    if (IS_BAD_PTR((u32)src)) {
        D_80077558 += 1;
        return;
    }
    if (IS_BAD_PTR((u32)dst)) {
        D_80077558 += 1;
        return;
    }
    dst->unk0 = src->unk0;
    dst->unk4 = src->unk4;
    dst->unk8.half[0] = 0;
    dst->unk8.half[1] = 0;
    dst->unkC = src->unkC;
    dst->unkE = src->unkE;
    dst->unk10 = src->unk10;
    dst->unk14 = src->unk14;
    dst->unk18 = src->unk18;
    dst->unk1C = src->unk1C;
    dst->unk20 = src->unk20;
    dst->unk24 = src->unk24;
    dst->unk28 = src->unk28;
    dst->unk2C = src->unk2C;
    dst->unk30 = src->unk30;
    dst->unk34 = src->unk34;
    dst->unk36 = src->unk36;
    dst->unk39 = src->unk39;
    dst->unk3A[0] = src->unk3A[0];
    dst->unk3A[1] = src->unk3A[1];
}
