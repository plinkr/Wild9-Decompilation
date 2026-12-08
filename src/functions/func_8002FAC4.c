// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "frame.h"

void func_8002FAC4(ScriptCtx* ctx) {
    s32 value;
    EntityData* data = ctx->unk44->data;
    s32 amp = ctx->unk8[4];
    s32 freq = ctx->unk8[5];
    s32 phase = ctx->unk8[6];
    s32 flags = ctx->unk8[7];
    func_80019718_State* state = &data->unk2CC;

    if (amp == 0) {
        return;
    }
    if (flags < 0) {
        value = ((g_LogicFrameCount * freq) >> 16) + phase;
        value = (D_8006FE08[value & 0xFFF] >> 16) << 4;
        if (flags & 0x20000000) {
            ctx->unk8[5] = value;
        }
        value = value * (amp >> 1);
    } else {
        value = (((g_LogicFrameCount * freq) >> 20) + (phase << 1)) & 0x1FF;
        if (value >= 0x100) {
            value = 0x200 - value;
        }
        if (flags & 0x20000000) {
            ctx->unk8[5] = value;
        }
        value *= amp << 8;
        value -= amp << 15;
    }
    value &= 0xFFFF0000;
    if (flags & 0x20000000) {
        ctx->unk8[4] = value;
    }
    if (flags & 0x10000000) {
        return;
    }
    if (flags & 0x40000000) {
        if (flags & 1) {
            data->props.rot[0].angle = value >> 16;
            data->props.rot[0].target = value >> 16;
        }
        if (flags & 2) {
            data->props.rot[1].angle = value >> 16;
            data->props.rot[1].target = value >> 16;
        }
        if (flags & 4) {
            data->props.rot[2].angle = value >> 16;
            data->props.rot[2].target = value >> 16;
        }
    } else {
        if (flags & 1) {
            value = (data->unk3E0->unk20 << 12) + value - state->unk20;
            data->props.velocity[0].speed = value;
        }
        if (flags & 2) {
            data->props.velocity[1].speed =
                (data->unk3E0->unk24 << 12) + value - state->unk24;
        }
        if (flags & 4) {
            data->props.velocity[2].speed =
                (data->unk3E0->unk28 << 12) + value - state->unk28;
        }
    }
}
