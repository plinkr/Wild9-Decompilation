// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "collision_box.h"

s32 func_8003BBA0(ScriptCtx* ctx) {
    KxpsBox arg;
    VECTOR offset;
    Entity* ent;
    EntityData* data;
    u8 index1;
    u8 index2;
    s32 width;
    s32 height;

    ent = ctx->unk44;
    arg.type = func_8003BE8C_inline();
    arg.unk1 = func_8003BE8C_inline();
    g_ScriptPc++;
    SCRIPT_READ8(index1);
    SCRIPT_READ8(index2);
    width = ctx->unk8[index1];
    height = ctx->unk8[index2];
    data = ent->data;
    if (data->unk4.half[0] & ENTITY_NEW) {
        return 1;
    }
    offset.vx = 0;
    offset.vy = -height;
    offset.vz = 0;
    arg.halfX = width;
    arg.halfZ = width;
    arg.halfY = height;
    arg.centerX.half =
        (ent->matrix.m[0][0] * offset.vx + ent->matrix.m[0][1] * offset.vy +
         ent->matrix.m[0][2] * offset.vz) >>
        12;
    arg.centerY.half =
        (ent->matrix.m[1][0] * offset.vx + ent->matrix.m[1][1] * offset.vy +
         ent->matrix.m[1][2] * offset.vz) >>
        12;
    arg.centerZ.half =
        (ent->matrix.m[2][0] * offset.vx + ent->matrix.m[2][1] * offset.vy +
         ent->matrix.m[2][2] * offset.vz) >>
        12;
    CollisionBoxAdd(ent->data, ent->matrix.t, &arg);
    return 1;
}
