// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003BA74(ScriptCtx* ctx) {
    EntityData* data;
    s32 mode;
    u8 index;
    s32 value;
    s32 volume;

    mode = *g_ScriptPc;
    g_ScriptPc += 2;
    SCRIPT_READ8(index);
    data = ctx->unk44->data;
    value = ctx->unk8[index];
    volume = data->props.hitPoints;
    switch (mode) {
    case 0:
        D_800777A8 = value;
        D_800777D4 = ctx->unk54->hitPoints;
        func_800539C0(&D_8007C218, 0);
        break;
    case 1:
        data->unk400 = func_8003BA2C;
        func_800539C0(&D_8007C218, (volume * 999) / D_800777D4);
        if (D_8007B350.vars.unkC8 & 0x400) {
            func_80052ED4(D_800777A8, 4, NULL, &D_8007C218, 0);
        } else {
            func_80052ED4(D_800777A8, 0, NULL, &D_8007C218, 0);
        }
        break;
    }
    return 1;
}
