// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002E754(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    CollisionBox* box = data->contactBox;
    Entity* other = data->contact;
    EntityData* otherData = other->data;
    s32 height = box->bounds.max[1] - box->bounds.min[1];
    s32 top = height >> 12;
    s32 y = (other->matrix.t[1] - box->bounds.min[1]) >> 12;
    s32 half = height >> 13;
    s32 speed;

    if (y < half) {
        speed = ((y * -35) / half - 35) << 12;
    } else if (top - (height >> 16) < y &&
               -(otherData->props.velocity[1].unk14 >> 1) < -0x46000) {
        speed = -otherData->props.velocity[1].unk14 >> 1;
    } else {
        speed = -0x46000;
    }
    otherData->props.unkAC = 0;
    otherData->props.velocity[1].unkC += speed;
    if (!(otherData->props.flags & 0x40000)) {
        otherData->props.unk44 = 0x1A;
    }
}
