// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8002C4C0(ScriptCtx* ctx) {
    s32 base[3];
    EntityData* data = ctx->unk44->data;
    func_8004C8F0_Obj* trail = data->unk3E4;
    Entity* target = data->unk3D8;
    EntityData* other = target->data;
    EntityData* holder;
    func_8004C8F0_Point* point;

    if (data->unk3D4 != NULL) {
        return;
    }
    if (other->unk190.unk3A & 8) {
        point = &trail->unk1C[data->unk3DC->unk5];
        point->unk0 |= 1;
        point->unk1C[0] = 0;
        point->unk1C[1] = 0;
        point->unk1C[2] = 0;
        return;
    }
    if (ctx->unk8[4] < 2 && !(other->unk190.unk3A & 4) &&
        other->unk190.unk0 >= 0 && !(other->unk4.half[0] & 0x11)) {
        data->unk3D4 = target;
        other->unk190.unk0 |= 4;
        other->unk4.half[0] |= 0x40;
        data->unk160[0] = 0;
        holder = data->unk3D0->data;
        D_80077864 = target;
        base[0] = func_8002AA9C(&holder->unk2CC, &other->unk2CC.unk20);
        base[1] = other->unk2CC.unk24 - trail->unk4[1];
        D_8007B350.vars.unkEC = func_80022870(base[0], base[1]);
        holder->unk160[8] = 0;
        data->unk190.unkBE[0].unk8 = 0x11;
        data->unk190.unkBE[0].unkA = 0x93;
        data->unk190.unkBE[0].unk4 = 0;
        data->unk190.unkBE[0].unk6 = 0;
        data->unk190.unkBE[0].unkC = 0xF5C;
        data->unk190.unkBE[0].unk0 = (data->unk190.unkBE[0].unk0 | 0xC) & ~1;
        D_80077AF8 = 0xBB8000;
        data->unk190.unkBE[0].unk2 = -func_800228AC(base[0], base[1]) + 0x800;
    }
}
