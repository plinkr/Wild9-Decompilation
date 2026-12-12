// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "path.h"
#include "world.h"

void func_8002DAD4(ScriptCtx* ctx) {
    s32 mid[3];
    Entity* ent = ctx->unk44;
    Entity* first = ScriptSelectEntity(ent, ctx->unk8[4]);
    Entity* second = ScriptSelectEntity(ent, ctx->unk8[5]);
    s32 list = ctx->unk8[6];
    s32 kind = ctx->unk8[7];
    EntityData* data;
    EntityData* secondData;
    PathState* state;
    CollisionBox* box;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 angle;
    s32 value;
    s32 i;

    if (list >= 8 || first == NULL || second == NULL) {
        return;
    }
    EntityCopyTransform(first, second, 0);
    data = first->data;
    box = data->boxLists[list];
    for (i = 0; i < data->boxCounts[list]; i++, box = box->next) {
        if (box->unk5 == kind) {
            mid[0] = (box->bounds.min[0] + box->bounds.max[0]) >> 1;
            mid[1] = (box->bounds.min[1] + box->bounds.max[1]) >> 1;
            mid[2] = (box->bounds.min[2] + box->bounds.max[2]) >> 1;
            secondData = second->data;
            state = &secondData->pathState;
            value = data->pathState.angle;
            dx = mid[0] - state->x;
            dz = mid[2] - state->z;
            dist = ApproxDist2d(dx, dz);
            angle = Atan2(dx, dz) - value;
            angle = ABS(angle);
            if (angle < 0x400) {
                dist = -dist;
            }
            PathMove(state, dist, 0);
            state->y = mid[1];
            ent->matrix.t[1] = mid[1];
            return;
        }
    }
}
