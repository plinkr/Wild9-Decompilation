// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "path.h"
#include "world.h"

void func_8002D8EC(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    Entity* first = ScriptSelectEntity(ent, ctx->unk8[4]);
    EntityData* data = first->data;
    Entity* second = ScriptSelectEntity(ent, ctx->unk8[5]);
    EntityData* secondData = second->data;
    func_80043764_Spot* spot;
    PathState* state;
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
    if (!(secondData->props.flags & 0x80)) {
        second->matrix.t[0] = secondData->pathState.x = data->pathState.x;
        second->matrix.t[1] = secondData->pathState.y = data->pathState.y;
        second->matrix.t[2] = secondData->pathState.z = data->pathState.z;
    } else {
        EntityCopyTransform(first, second, 0);
    }
    spot = data->unk334;
    kind = ctx->unk8[6];
    for (i = 0; i < data->unk30C[5]; i++, spot++) {
        if (spot->unk0 == kind) {
            if (!(secondData->props.flags & 0x80)) {
                second->matrix.t[0] = secondData->pathState.x = spot->unk4[0];
                second->matrix.t[1] = secondData->pathState.y = spot->unk4[1];
                second->matrix.t[2] = secondData->pathState.z = spot->unk4[2];
                return;
            }
            state = &secondData->pathState;
            value = data->pathState.angle;
            dx = spot->unk4[0] - state->x;
            dz = spot->unk4[2] - state->z;
            dist = ApproxDist2d(dx, dz);
            angle = Atan2(dx, dz) - value;
            angle = ABS(angle);
            if (angle < 0x400) {
                dist = -dist;
            }
            PathMove(state, dist, 0);
            state->y = spot->unk4[1];
            ent->matrix.t[1] = spot->unk4[1];
            return;
        }
    }
}
