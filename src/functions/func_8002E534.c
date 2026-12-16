// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "camera.h"

void func_8002E534(ScriptCtx* ctx) {
    s32 pos[3][3];
    EntityData* data = ctx->unk44->data;
    EntityData* otherData = data->contact->data;
    CollisionBox* otherBox = otherData->contactBox;
    CollisionBox* box = data->contactBox;
    s32 value;

    pos[0][0] = (otherBox->bounds.min[0] + otherBox->bounds.max[0]) >> 13;
    pos[0][2] = (otherBox->bounds.min[2] + otherBox->bounds.max[2]) >> 13;
    pos[1][0] = (box->bounds.min[0] + box->bounds.max[0]) >> 13;
    pos[1][2] = (box->bounds.min[2] + box->bounds.max[2]) >> 13;
    pos[2][0] = pos[0][0] - pos[1][0];
    pos[2][2] = pos[0][2] - pos[1][2];
    value = ApproxDist2d(pos[2][0], pos[2][2]);
    if ((box->bounds.max[0] >> 12) - pos[1][0] - 500 < value) {
        otherData->props.velocity[0].speed = -pos[2][0] << 8;
        otherData->props.velocity[2].speed = -pos[2][2] << 8;
    }
}
