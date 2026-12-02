// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8004E388(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 to[3];

    if (D_800777E0 != NULL) {
        to[0] = D_800777E0->unk2CC.unk20;
        to[1] = D_800777E0->unk2CC.unk24 - (D_800777E0->unk190.unk36 << 12);
        to[2] = D_800777E0->unk2CC.unk28;
        func_800510C8(&D_80073E30, spot->unk4, to);
        func_80051194(&D_80073E30, spot->unk4, to);
    }
}
