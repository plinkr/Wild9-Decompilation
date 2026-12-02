// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8002CB48(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    EntityData* other = data->unk3D8->data;
    s32 value;
    s32 high;
    s32 low;

    switch (ctx->unk8[8]) {
    case 0:
    case 1:
        func_800286C4(ent, data->unk3D8);
        break;

    case 2:
        if (data->unk190.unk0 & 0x200) {
            value = D_8006FE08[data->unk2CC.unk36 & 0xFFF];
            high = value >> 16;
            low = (s16)value;
            data->unk190.unk4C[0].unk0 += high * 150;
            data->unk190.unk4C[1].unk0 = -(low * 300);
            other->unk190.unk4C[1].unk0 = -(low * 600);
            other->unk190.unk4C[0].unk0 += high * 400;
        } else {
            data->unk190.unk4C[1].unk0 = -300 * 4096;
            other->unk190.unk4C[1].unk0 = -600 * 4096;
        }
        break;
    }
}
