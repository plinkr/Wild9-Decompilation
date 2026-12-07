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
            data->unk190.unkBE[0].unk2 = value >> 16;
            data->unk190.unkBE[0].unk4 = value >> 16;
        }
        if (flags & 2) {
            data->unk190.unkBE[1].unk2 = value >> 16;
            data->unk190.unkBE[1].unk4 = value >> 16;
        }
        if (flags & 4) {
            data->unk190.unkBE[2].unk2 = value >> 16;
            data->unk190.unkBE[2].unk4 = value >> 16;
        }
    } else {
        if (flags & 1) {
            value = (data->unk3E0->unk20 << 12) + value - state->unk20;
            data->unk190.unk4C[0].unk0 = value;
        }
        if (flags & 2) {
            data->unk190.unk4C[1].unk0 =
                (data->unk3E0->unk24 << 12) + value - state->unk24;
        }
        if (flags & 4) {
            data->unk190.unk4C[2].unk0 =
                (data->unk3E0->unk28 << 12) + value - state->unk28;
        }
    }
}
