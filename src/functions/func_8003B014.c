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
    if (data->unk2CC.unk0 == 0 || !(data->unk190.unk11C & 1)) {
        return 1;
    }
    other = data->unk190.unk120->data;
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
    if (data->unk190.unk128 == -1) {
        angle += (other->unk190.unk48 + data->unk190.unk48) << 11;
        if (step >= 0 && step < 6) {
            angle -= (data->unk190.unk48 << 12) * (5 - step) / 5;
        }
    } else {
        angle -= (other->unk190.unk48 + data->unk190.unk48) << 11;
        if (step >= 0 && step < 6) {
            angle += (data->unk190.unk48 << 12) * (5 - step) / 5;
        }
    }
    func_80017F00(&data->unk2CC, angle, data->unk190.unk48);
    data->unk190.unk4C[0].unk0 = other->unk190.unk4C[0].unk0;
    data->unk190.unk4C[1].unk0 = other->unk190.unk4C[1].unk0;
    data->unk190.unk4C[2].unk0 = other->unk190.unk4C[2].unk0;
    data->unk190.unk4C[0].unk4 = other->unk190.unk4C[0].unk4;
    data->unk190.unk4C[1].unk4 = other->unk190.unk4C[1].unk4;
    data->unk190.unk4C[2].unk4 = other->unk190.unk4C[2].unk4;
    data->unk190.unk4C[0].unkC = 0;
    data->unk190.unk4C[1].unkC = 0;
    data->unk190.unk4C[2].unkC = 0;
    data->unk190.unkAC = 0;
    return 1;
}
