// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "collision_box.h"

s32 func_80037A08(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    KxpsBox box;
    VECTOR offset;
    EntityData* data;

    SCRIPT_READ8(box.type);
    SCRIPT_READ8(box.unk1);
    offset.vx = func_8003BF24_inline();
    offset.vy = func_8003BF24_inline();
    offset.vz = func_8003BF24_inline();
    box.halfZ = box.halfX = func_8003BF24_inline();
    box.halfY = func_8003BF24_inline();
    data = ent->data;
    if (data->unk4.half[0] & ENTITY_NEW) {
        return 1;
    }
    box.centerX.half =
        (ent->matrix.m[0][0] * offset.vx + ent->matrix.m[0][1] * offset.vy +
         ent->matrix.m[0][2] * offset.vz) >>
        12;
    box.centerY.half =
        (ent->matrix.m[1][0] * offset.vx + ent->matrix.m[1][1] * offset.vy +
         ent->matrix.m[1][2] * offset.vz) >>
        12;
    box.centerZ.half =
        (ent->matrix.m[2][0] * offset.vx + ent->matrix.m[2][1] * offset.vy +
         ent->matrix.m[2][2] * offset.vz) >>
        12;
    CollisionBoxAdd(ent->data, ent->matrix.t, &box);
    return 1;
}
