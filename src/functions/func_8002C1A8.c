// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8002C1A8(ScriptCtx* ctx, Entity* a, Entity* b) {
    s32 base[3];
    EntityData* data = a->data;
    EntityData* other = b->data;
    EntityData* holder = data->unk3D0->data;
    s32 value;
    s32 delta;

    if ((D_8007C788[0].unk0 & 1) && (D_80077AF8 -= 0x64000) < 0x7D0000) {
        D_80077AF8 = 0x7D0000;
    } else if ((D_8007C788[0].unk0 & 2) && (D_80077AF8 += 0x64000) > 0xFA0000) {
        D_80077AF8 = 0xFA0000;
    }
    if (D_8007B350.vars.unkEC > D_80077AF8 &&
        (D_8007B350.vars.unkEC -= 0x96000) < D_80077AF8) {
        D_8007B350.vars.unkEC = D_80077AF8;
    } else if (D_8007B350.vars.unkEC < D_80077AF8 &&
               (D_8007B350.vars.unkEC += 0x96000) > D_80077AF8) {
        D_8007B350.vars.unkEC = D_80077AF8;
    }
    base[0] = -func_80024300(
        D_8007B350.vars.unkEC,
        D_8006FE08[data->unk190.unkBE[0].unk2 & 0xFFF] >> 16, 12);
    base[1] =
        func_80024300(D_8007B350.vars.unkEC,
                      (s16)D_8006FE08[data->unk190.unkBE[0].unk2 & 0xFFF], 12);
    base[0] -= func_8002AA9C(&other->unk2CC, &data->unk2CC.unk20);
    base[1] = other->unk2CC.unk24 + base[1] - data->unk2CC.unk24;
    func_80017F00(&data->unk2CC, base[0], data->unk190.unk48);
    data->unk2CC.unk24 += base[1];
    if (data->unk2CC.unk24 >= data->unk2CC.unk18) {
        data->unk2CC.unk24 = data->unk2CC.unk18;
    }
    if (D_8007C788[0].unk0 & 8) {
        data->unk190.unkBE[0].unk6 -= 8;
    } else if (D_8007C788[0].unk0 & 4) {
        data->unk190.unkBE[0].unk6 += 8;
    }
    if (data->unk190.unkBE[0].unk6 < 0) {
        holder->unk160[8] = 1;
    } else if (data->unk190.unkBE[0].unk6 > 0) {
        holder->unk160[8] = -1;
    } else if (data->unk190.unkBE[0].unk2 == data->unk190.unkBE[0].unk4) {
        holder->unk160[8] = 0;
    }
    if (holder->unk190.unk44 != 0xC && holder->unk190.unk44 != 0x1F) {
        holder->unk190.unk44 = 0x1F;
        func_8004F5F4(2, 0x3FFF, func_80034920(&holder->unkF8), 1);
    }
    value = func_8002AA9C(&holder->unk2CC, &data->unk2CC.unk20);
    holder->unk190.unk4C[0].unk0 = value;
    holder->unk190.unk4C[0].unk4 = value;
    delta = data->unk2CC.unk24 - holder->unk2CC.unk24;
    holder->unk190.unk4C[2].unk0 = 0;
    holder->unk190.unk4C[2].unk4 = 0;
    holder->unk190.unk4C[0].unkC = 0;
    holder->unk190.unk4C[1].unkC = 0;
    holder->unk190.unk4C[2].unkC = 0;
    holder->unk190.unk4C[0].unk10 = 0;
    holder->unk190.unk4C[1].unk10 = 0;
    holder->unk190.unk4C[2].unk10 = 0;
    holder->unk190.unkAC = 0;
    holder->unk190.unk4C[1].unk0 = delta;
    holder->unk190.unk4C[1].unk4 = delta;
    holder->unk190.unk0 &= 0xE7FFFFFF;
}
