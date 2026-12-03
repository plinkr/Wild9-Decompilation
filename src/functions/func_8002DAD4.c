// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8002DAD4(ScriptCtx* ctx) {
    s32 mid[3];
    Entity* ent = ctx->unk44;
    Entity* first = func_8001BC64(ent, ctx->unk8[4]);
    Entity* second = func_8001BC64(ent, ctx->unk8[5]);
    s32 list = ctx->unk8[6];
    s32 kind = ctx->unk8[7];
    EntityData* data;
    EntityData* secondData;
    func_80019718_State* state;
    func_80027E24_Box* box;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 angle;
    s32 value;
    s32 i;

    if (list >= 8 || first == NULL || second == NULL) {
        return;
    }
    func_8001BD14(first, second, 0);
    data = first->data;
    box = data->unk314[list];
    for (i = 0; i < data->unk30C[list]; i++, box = box->next) {
        if (box->unk5 == kind) {
            mid[0] = (box->unk8.min[0] + box->unk8.max[0]) >> 1;
            mid[1] = (box->unk8.min[1] + box->unk8.max[1]) >> 1;
            mid[2] = (box->unk8.min[2] + box->unk8.max[2]) >> 1;
            secondData = second->data;
            state = &secondData->unk2CC;
            value = data->unk2CC.unk34;
            dx = mid[0] - state->unk20;
            dz = mid[2] - state->unk28;
            dist = func_80022870(dx, dz);
            angle = func_800228AC(dx, dz) - value;
            angle = angle >= 0 ? angle : -angle;
            if (angle < 0x400) {
                dist = -dist;
            }
            func_80017F00(state, dist, 0);
            state->unk24 = mid[1];
            ent->unk18.t[1] = mid[1];
            return;
        }
    }
}
