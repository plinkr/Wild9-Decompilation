// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "script.h"

s32 func_80033004(ScriptCtx* ctx) {
    u8 kind;
    u8 op;
    s32 value;
    EntityData* data;
    s32 result;
    s8 found;

    D_8007782C_READ8(kind);
    op = func_8003BE8C_inline();
    value = func_8003BF24_inline() << 12;
    data = ctx->unk44->data;
    if (kind == 0x18) {
        if (data->unk190.unk45 == -1) {
            result = func_800192A0(&data->unk2CC, 0);
        } else {
            result = func_800192A0(&data->unk2CC, 1);
        }
    } else if (kind == 0x19) {
        if (data->unk190.unk45 == -1) {
            result = func_800192A0(&data->unk2CC, 1);
        } else {
            result = func_800192A0(&data->unk2CC, 0);
        }
    } else {
        result = func_800192A0(&data->unk2CC, 2);
    }
    found = 0;
    switch (op) {
    case 4:
        if (result < value) {
            found = 1;
        }
        break;

    case 5:
        if (result <= value) {
            found = 1;
        }
        break;

    case 6:
        if (result > value) {
            found = 1;
        }
        break;

    case 7:
        if (result >= value) {
            found = 1;
        }
        break;
    }
    D_8007B350.vars.unk31C = result;
    if (!found) {
        func_8003BF84_inline();
    }
    return 1;
}
