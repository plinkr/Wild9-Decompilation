// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "gte.h"
#include "script.h"

s32 func_8003B2D0(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    Entity* child;
    EntityData* data;
    VECTOR v;

    count = (s8)*D_8007782C;
    D_8007782C++;
    x = func_8003BF08_inline();
    y = func_8003BF08_inline();
    z = func_8003BF08_inline();
    i = count;
    ent = func_8001BC64(ent, func_8003BF08_inline());
    if (ent == NULL) {
        return 1;
    }
    child = ent->unk8;
    data = ent->data;
    while (i-- != 0) {
        if (child->next == NULL) {
            break;
        }
        child = child->next;
    }
    gte_SetRotMatrix(&ent->unk18);
    gte_ldlvl(child->unk18.t);
    gte_rtir();
    gte_stlvnl(&v);
    if (x != -1) {
        ctx->unk8[x] = (v.vx << 12) + data->unk2CC.unk20;
    }
    if (y != -1) {
        ctx->unk8[y] = (v.vy << 12) + data->unk2CC.unk24;
    }
    if (z != -1) {
        ctx->unk8[z] = (v.vz << 12) + data->unk2CC.unk28;
    }
    return 1;
}
