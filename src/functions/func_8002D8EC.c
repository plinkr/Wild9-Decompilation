// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8002D8EC(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    Entity* first = func_8001BC64(ent, ctx->unk8[4]);
    EntityData* data = first->data;
    Entity* second = func_8001BC64(ent, ctx->unk8[5]);
    EntityData* secondData = second->data;
    func_80043764_Spot* spot;
    func_80019718_State* state;
    s32 kind;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 angle;
    s32 value;
    s32 i;

    if (first == NULL || second == NULL) {
        return;
    }
    if (!(secondData->unk190.unk0 & 0x80)) {
        second->unk18.t[0] = secondData->unk2CC.unk20 = data->unk2CC.unk20;
        second->unk18.t[1] = secondData->unk2CC.unk24 = data->unk2CC.unk24;
        second->unk18.t[2] = secondData->unk2CC.unk28 = data->unk2CC.unk28;
    } else {
        func_8001BD14(first, second, 0);
    }
    spot = data->unk334;
    kind = ctx->unk8[6];
    for (i = 0; i < data->unk30C[5]; i++, spot++) {
        if (spot->unk0 == kind) {
            if (!(secondData->unk190.unk0 & 0x80)) {
                second->unk18.t[0] = secondData->unk2CC.unk20 = spot->unk4[0];
                second->unk18.t[1] = secondData->unk2CC.unk24 = spot->unk4[1];
                second->unk18.t[2] = secondData->unk2CC.unk28 = spot->unk4[2];
                return;
            }
            state = &secondData->unk2CC;
            value = data->unk2CC.unk34;
            dx = spot->unk4[0] - state->unk20;
            dz = spot->unk4[2] - state->unk28;
            dist = func_80022870(dx, dz);
            angle = func_800228AC(dx, dz) - value;
            angle = angle >= 0 ? angle : -angle;
            if (angle < 0x400) {
                dist = -dist;
            }
            func_80017F00(state, dist, 0);
            state->unk24 = spot->unk4[1];
            ent->unk18.t[1] = spot->unk4[1];
            return;
        }
    }
}
