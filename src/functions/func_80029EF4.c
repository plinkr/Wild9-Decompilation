// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Runs, in a temporary context, the script at the offset that unkF8's record
// gives for `arg1` (0: none); bit 3 of unk4 lets case 7 run once. The context
// takes the 16 words at unkF8.unk8 (unk8 and unk44) and gives them back.
void func_80029EF4(EntityData* data, s32 arg1) {
    ScriptCtx ctx;
    s32 offset;
    s32 i;
    s32* src;
    s32* dst;

    if (data->unkF8.unk54 == NULL) {
        return;
    }
    switch (arg1) {
    case 1:
        offset = data->unkF8.unk54->unk3A;
        break;
    case 2:
        offset = data->unkF8.unk54->unk3C;
        break;
    case 3:
        offset = data->unkF8.unk54->unk3E;
        break;
    case 4:
        offset = data->unkF8.unk54->unk46;
        break;
    case 6:
        offset = data->unkF8.unk54->unk40;
        break;
    case 7:
        offset = 0;
        if (!(data->unk4.half[0] & 8)) {
            data->unk4.half[0] |= 8;
            offset = data->unkF8.unk54->unk42;
        }
        break;
    case 8:
        offset = data->unkF8.unk54->unk44;
        break;
    default:
        g_ErrorCount++;
        offset = 0;
        break;
    }
    if (offset != 0) {
        src = data->unkF8.unk8;
        dst = ctx.unk8;
        for (i = 0; i < 16; i++) {
            *dst++ = *src++;
        }
        ctx.unk4C = data->unkF8.unk4C;
        ctx.unk50 = data->unkF8.unk50;
        ctx.unk54 = data->unkF8.unk54;
        ctx.pc = data->unkF8.unk4C + offset;
        ctx.unk58 = 1;
        ctx.unk5C = NULL;
        ctx.unk60 = NULL;
        ScriptThreadRun(&ctx);
        src = ctx.unk8;
        dst = data->unkF8.unk8;
        for (i = 0; i < 16; i++) {
            *dst++ = *src++;
        }
    }
}
