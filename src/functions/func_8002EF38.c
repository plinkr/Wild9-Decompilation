// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

void func_8002EF38(ScriptCtx* ctx, Entity* ent, EntityData* data,
                   func_8002EF38_Point* points) {
    VECTOR pos;
    VECTOR v;
    s32 height;
    s32 radius;
    s32 radius2;
    s32 angle;
    s32 step;
    s32 limit;
    s32 over;
    s32 i;

    height = ctx->unk8[4];
    radius = ctx->unk8[5];
    radius2 = ctx->unk8[6];
    pos.vx = ent->unk18.t[0] >> 12;
    pos.vy = ent->unk18.t[1] >> 12;
    pos.vz = ent->unk18.t[2] >> 12;
    gte_SetRotMatrix(D_80077BA4);
    func_80024240(&pos, &pos);
    pos.vx += D_80077BA4->t[0];
    pos.vy += D_80077BA4->t[1];
    pos.vz += D_80077BA4->t[2];
    gte_SetTransVector(&pos);
    angle = 0;
    step = -0x1000 / 6;
    limit = (data->unk2CC.unk18 - data->unk2CC.unk24) >> 12;
    for (i = 0; i < 6; i++) {
        v.vx = ((D_8006FE08[angle & 0xFFF] >> 16) * radius) >> 12;
        v.vy = height;
        v.vz = ((s16)D_8006FE08[angle & 0xFFF] * radius) >> 12;
        func_80022708(&v.vx, data->unk190.unkBE[0].unk2);
        func_80022780(&v.vx, data->unk2CC.unk34);
        angle += step;
        points->v.vx = v.vx;
        points->v.vy = v.vy;
        points->v.vz = v.vz;
        points++;
    }
    angle = 0;
    step = -0x1000 / 6;
    for (i = 0; i < 6; i++) {
        v.vx = ((D_8006FE08[angle & 0xFFF] >> 16) * radius2) >> 12;
        v.vy = 0x2000;
        v.vz = ((s16)D_8006FE08[angle & 0xFFF] * radius2) >> 12;
        func_80022708(&v.vx, data->unk190.unkBE[0].unk2);
        func_80022780(&v.vx, data->unk2CC.unk34);
        over = v.vy - limit;
        if (over > 0) {
            points->v.vx = ((0x2000 - over) * v.vx) >> 13;
            points->v.vy = limit;
            points->v.vz = ((0x2000 - over) * v.vz) >> 13;
        } else {
            points->v.vx = v.vx;
            points->v.vy = v.vy;
            points->v.vz = v.vz;
        }
        angle += step;
        points++;
    }
}
