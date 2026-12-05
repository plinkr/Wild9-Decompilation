// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8002D360(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    Entity* target;
    EntityData* targetData;
    func_80019718_State* state;
    func_80033908_Obj* obj;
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

    data->unk190.unk46 = 0;
    data->unk190.unkB0 = 0;
    if (data->unk3B4.unk0 == NULL) {
        return;
    }
    if (data->unk190.unk0 & 0x80) {
        targetData = data->unk3B4.unk0->data;
        state = &targetData->unk2CC;
        obj = &targetData->unk190;
        if (targetData->unk0 != data->unk3B4.unk8) {
            data->unk3B4.unk0 = NULL;
            return;
        }
        x = state->unk20;
        dx = (x - data->unk2CC.unk20) >> 12;
        y = state->unk24 - (obj->unk36 << 11);
        dy = (y - data->unk2CC.unk24) >> 12;
        heading = -func_800228AC(dx, dy);
        diff = (data->unk190.unkBE[0].unk2 - heading) & 0xFFF;
        if (diff != 0) {
            if (diff > 0x800) {
                diff = 0x5B;
            } else {
                diff = -0x5B;
            }
        }
        angle = (data->unk190.unkBE[0].unk2 + diff) & 0xFFF;
        data->unk190.unkBE[0].unk2 = angle;
        data->unk190.unk4C[0].unk4 = data->unk190.unk4C[0].unk0 =
            func_80024300((s16)D_8006FE08[angle], data->unk190.unk8, 12);
        data->unk190.unk4C[1].unk4 = data->unk190.unk4C[1].unk0 =
            func_80024300(D_8006FE08_HI(angle), data->unk190.unk8, 12);
        return;
    }
    data->unk190.unk0 &= ~0x20;
    target = data->unk3B4.unk0;
    data->unk190.unk46 = 0;
    data->unk190.unkB0 = 0;
    targetData = target->data;
    x = target->unk18.t[0];
    dx = x - ent->unk18.t[0];
    dz = target->unk18.t[2] - ent->unk18.t[2];
    y = target->unk18.t[1] - (targetData->unk190.unk36 << 11);
    dy = y - ent->unk18.t[1];
    pitch = ratan2(dy >> 12, func_80022870(dx, dz) >> 12);
    yaw = ratan2(dx >> 12, dz >> 12);
    data->unk190.unkBE[0].unk4 = ((pitch + 0x800) & 0xFFF) - 0x800;
    data->unk190.unkBE[1].unk4 = ((yaw + 0x1000) & 0xFFF) - 0x800;
    data->unk190.unkBE[0].unk2 =
        ((data->unk190.unkBE[0].unk2 + 0x800) & 0xFFF) - 0x800;
    data->unk190.unkBE[1].unk2 =
        ((data->unk190.unkBE[1].unk2 + 0x800) & 0xFFF) - 0x800;
    ent->unk18.m[0][0] = data->unk190.unkEA[0] << 4;
    ent->unk18.m[1][0] = 0;
    ent->unk18.m[2][0] = 0;
    ent->unk18.m[0][1] = 0;
    ent->unk18.m[1][1] = data->unk190.unkEA[1] << 4;
    ent->unk18.m[2][1] = 0;
    ent->unk18.m[0][2] = 0;
    ent->unk18.m[1][2] = 0;
    ent->unk18.m[2][2] = data->unk190.unkEA[2] << 4;
    ent->unk18.pad = 0;
    ent->unk18.t[0] = 0;
    ent->unk18.t[1] = 0;
    ent->unk18.t[2] = 0;
    {
        s32 ang;
        s32 sc;
        s32 s;
        s32 c;
        s32 t;

        ang = data->unk190.unkBE[0].unk2 & 0xFFF;
        if (ang != 0) {
            sc = D_8006FE08[ang];
            s = sc >> 16;
            c = (s16)sc;
            t = ent->unk18.m[1][0];
            ent->unk18.m[1][0] = (t * c - ent->unk18.m[2][0] * s) >> 12;
            ent->unk18.m[2][0] = (t * s + ent->unk18.m[2][0] * c) >> 12;
            t = ent->unk18.m[1][1];
            ent->unk18.m[1][1] = (t * c - ent->unk18.m[2][1] * s) >> 12;
            ent->unk18.m[2][1] = (t * s + ent->unk18.m[2][1] * c) >> 12;
            t = ent->unk18.m[1][2];
            ent->unk18.m[1][2] = (t * c - ent->unk18.m[2][2] * s) >> 12;
            ent->unk18.m[2][2] = (t * s + ent->unk18.m[2][2] * c) >> 12;
        }
    }
    {
        s32 ang;
        s32 sc;
        s32 s;
        s32 c;
        s32 t;

        ang = data->unk190.unkBE[1].unk2 & 0xFFF;
        if (ang != 0) {
            sc = D_8006FE08[ang];
            s = sc >> 16;
            c = (s16)sc;
            t = ent->unk18.m[0][0];
            ent->unk18.m[0][0] = (t * c + ent->unk18.m[2][0] * s) >> 12;
            ent->unk18.m[2][0] = (ent->unk18.m[2][0] * c - t * s) >> 12;
            t = ent->unk18.m[0][1];
            ent->unk18.m[0][1] = (t * c + ent->unk18.m[2][1] * s) >> 12;
            ent->unk18.m[2][1] = (ent->unk18.m[2][1] * c - t * s) >> 12;
            t = ent->unk18.m[0][2];
            ent->unk18.m[0][2] = (t * c + ent->unk18.m[2][2] * s) >> 12;
            ent->unk18.m[2][2] = (ent->unk18.m[2][2] * c - t * s) >> 12;
        }
    }
    scale = (data->unk190.unk8 >> 4) / data->unk190.unkEA[0];
    data->unk190.unk4C[0].unk4 = data->unk190.unk4C[0].unk0 =
        -ent->unk18.m[0][2] * scale;
    data->unk190.unk4C[1].unk4 = data->unk190.unk4C[1].unk0 =
        -ent->unk18.m[1][2] * scale;
    data->unk190.unk4C[2].unk4 = data->unk190.unk4C[2].unk0 =
        -ent->unk18.m[2][2] * scale;
}
