// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"

void func_8002D360(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    Entity* target;
    EntityData* targetData;
    PathState* state;
    EntityProps* obj;
    s16 heading;
    s32 diff;
    s16 angle;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 scale;
    s32 pitch;
    s32 yaw;
    s32 x;
    s32 y;

    data->props.unk46 = 0;
    data->props.unkB0 = 0;
    if (data->target.entity == NULL) {
        return;
    }
    if (data->props.flags & 0x80) {
        targetData = data->target.entity->data;
        state = &targetData->pathState;
        obj = &targetData->props;
        if (targetData->generation != data->target.generation) {
            data->target.entity = NULL;
            return;
        }
        x = state->x;
        dx = (x - data->pathState.x) >> 12;
        y = state->y - (obj->height << 11);
        dy = (y - data->pathState.y) >> 12;
        heading = -Atan2(dx, dy);
        diff = (data->props.rot[0].angle - heading) & 0xFFF;
        if (diff != 0) {
            if (diff > 0x800) {
                diff = 0x5B;
            } else {
                diff = -0x5B;
            }
        }
        angle = (data->props.rot[0].angle + diff) & 0xFFF;
        data->props.rot[0].angle = angle;
        data->props.velocity[0].targetSpeed = data->props.velocity[0].speed =
            func_80024300((s16)D_8006FE08[angle], data->props.unk8, 12);
        data->props.velocity[1].targetSpeed = data->props.velocity[1].speed =
            func_80024300(D_8006FE08_HI(angle), data->props.unk8, 12);
        return;
    }
    data->props.flags &= ~0x20;
    target = data->target.entity;
    data->props.unk46 = 0;
    data->props.unkB0 = 0;
    targetData = target->data;
    x = target->matrix.t[0];
    dx = x - ent->matrix.t[0];
    dz = target->matrix.t[2] - ent->matrix.t[2];
    y = target->matrix.t[1] - (targetData->props.height << 11);
    dy = y - ent->matrix.t[1];
    pitch = ratan2(dy >> 12, ApproxDist2d(dx, dz) >> 12);
    yaw = ratan2(dx >> 12, dz >> 12);
    data->props.rot[0].target = ((pitch + 0x800) & 0xFFF) - 0x800;
    data->props.rot[1].target = ((yaw + 0x1000) & 0xFFF) - 0x800;
    data->props.rot[0].angle =
        ((data->props.rot[0].angle + 0x800) & 0xFFF) - 0x800;
    data->props.rot[1].angle =
        ((data->props.rot[1].angle + 0x800) & 0xFFF) - 0x800;
    ent->matrix.m[0][0] = data->props.axisScale[0] << 4;
    ent->matrix.m[1][0] = 0;
    ent->matrix.m[2][0] = 0;
    ent->matrix.m[0][1] = 0;
    ent->matrix.m[1][1] = data->props.axisScale[1] << 4;
    ent->matrix.m[2][1] = 0;
    ent->matrix.m[0][2] = 0;
    ent->matrix.m[1][2] = 0;
    ent->matrix.m[2][2] = data->props.axisScale[2] << 4;
    ent->matrix.pad = 0;
    ent->matrix.t[0] = 0;
    ent->matrix.t[1] = 0;
    ent->matrix.t[2] = 0;
    {
        s32 ang;
        s32 sc;
        s32 s;
        s32 c;
        s32 t;

        ang = data->props.rot[0].angle & 0xFFF;
        if (ang != 0) {
            sc = D_8006FE08[ang];
            s = sc >> 16;
            c = (s16)sc;
            t = ent->matrix.m[1][0];
            ent->matrix.m[1][0] = (t * c - ent->matrix.m[2][0] * s) >> 12;
            ent->matrix.m[2][0] = (t * s + ent->matrix.m[2][0] * c) >> 12;
            t = ent->matrix.m[1][1];
            ent->matrix.m[1][1] = (t * c - ent->matrix.m[2][1] * s) >> 12;
            ent->matrix.m[2][1] = (t * s + ent->matrix.m[2][1] * c) >> 12;
            t = ent->matrix.m[1][2];
            ent->matrix.m[1][2] = (t * c - ent->matrix.m[2][2] * s) >> 12;
            ent->matrix.m[2][2] = (t * s + ent->matrix.m[2][2] * c) >> 12;
        }
    }
    {
        s32 ang;
        s32 sc;
        s32 s;
        s32 c;
        s32 t;

        ang = data->props.rot[1].angle & 0xFFF;
        if (ang != 0) {
            sc = D_8006FE08[ang];
            s = sc >> 16;
            c = (s16)sc;
            t = ent->matrix.m[0][0];
            ent->matrix.m[0][0] = (t * c + ent->matrix.m[2][0] * s) >> 12;
            ent->matrix.m[2][0] = (ent->matrix.m[2][0] * c - t * s) >> 12;
            t = ent->matrix.m[0][1];
            ent->matrix.m[0][1] = (t * c + ent->matrix.m[2][1] * s) >> 12;
            ent->matrix.m[2][1] = (ent->matrix.m[2][1] * c - t * s) >> 12;
            t = ent->matrix.m[0][2];
            ent->matrix.m[0][2] = (t * c + ent->matrix.m[2][2] * s) >> 12;
            ent->matrix.m[2][2] = (ent->matrix.m[2][2] * c - t * s) >> 12;
        }
    }
    scale = (data->props.unk8 >> 4) / data->props.axisScale[0];
    data->props.velocity[0].targetSpeed = data->props.velocity[0].speed =
        -ent->matrix.m[0][2] * scale;
    data->props.velocity[1].targetSpeed = data->props.velocity[1].speed =
        -ent->matrix.m[1][2] * scale;
    data->props.velocity[2].targetSpeed = data->props.velocity[2].speed =
        -ent->matrix.m[2][2] * scale;
}
