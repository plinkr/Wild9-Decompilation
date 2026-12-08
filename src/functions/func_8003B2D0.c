// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "gte.h"
#include "script.h"
#include "world.h"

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

    count = (s8)*g_ScriptPc;
    g_ScriptPc++;
    x = func_8003BF08_inline();
    y = func_8003BF08_inline();
    z = func_8003BF08_inline();
    i = count;
    ent = ScriptSelectEntity(ent, func_8003BF08_inline());
    if (ent == NULL) {
        return 1;
    }
    child = ent->parts;
    data = ent->data;
    while (i-- != 0) {
        if (child->next == NULL) {
            break;
        }
        child = child->next;
    }
    gte_SetRotMatrix(&ent->matrix);
    gte_ldlvl(child->matrix.t);
    gte_rtir();
    gte_stlvnl(&v);
    if (x != -1) {
        ctx->unk8[x] = (v.vx << 12) + data->pathState.x;
    }
    if (y != -1) {
        ctx->unk8[y] = (v.vy << 12) + data->pathState.y;
    }
    if (z != -1) {
        ctx->unk8[z] = (v.vz << 12) + data->pathState.z;
    }
    return 1;
}
