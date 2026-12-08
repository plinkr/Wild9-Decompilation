// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003B014(ScriptCtx* ctx) {
    s32 mode;
    s32 step;
    EntityData* data;
    EntityData* other;
    s32 angle;
    func_80018B7C_Out res;

    mode = func_8003BE8C_inline();
    step = func_8003BE8C_inline();
    step = ctx->unk8[step];
    data = ctx->unk44->data;
    if (data->unk2CC.unk0 == 0 || !(data->props.unk11C & 1)) {
        return 1;
    }
    other = data->props.unk120->data;
    if (mode == 1) {
        step = 10 - step;
    }
    if (step < 0) {
        data->unk2CC.unk24 = other->unk2CC.unk24 - (other->unk2CC.unk3C << 12) +
                             (data->unk2CC.unk3C << 12);
    } else {
        data->unk2CC.unk24 = other->unk2CC.unk24 - (other->unk2CC.unk3C << 12) +
                             ((data->unk2CC.unk3C * step / 10) << 12);
    }
    angle = func_80018B7C(&data->unk2CC, &other->unk2CC, &res);
    if (res.unk18 == -1) {
        angle = -angle;
    }
    if (data->props.unk128 == -1) {
        angle += (other->props.unk48 + data->props.unk48) << 11;
        if (step >= 0 && step < 6) {
            angle -= (data->props.unk48 << 12) * (5 - step) / 5;
        }
    } else {
        angle -= (other->props.unk48 + data->props.unk48) << 11;
        if (step >= 0 && step < 6) {
            angle += (data->props.unk48 << 12) * (5 - step) / 5;
        }
    }
    func_80017F00(&data->unk2CC, angle, data->props.unk48);
    data->props.velocity[0].speed = other->props.velocity[0].speed;
    data->props.velocity[1].speed = other->props.velocity[1].speed;
    data->props.velocity[2].speed = other->props.velocity[2].speed;
    data->props.velocity[0].targetSpeed = other->props.velocity[0].targetSpeed;
    data->props.velocity[1].targetSpeed = other->props.velocity[1].targetSpeed;
    data->props.velocity[2].targetSpeed = other->props.velocity[2].targetSpeed;
    data->props.velocity[0].unkC = 0;
    data->props.velocity[1].unkC = 0;
    data->props.velocity[2].unkC = 0;
    data->props.unkAC = 0;
    return 1;
}
