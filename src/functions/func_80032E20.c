// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "script.h"
#include "path.h"

s32 func_80032E20(ScriptCtx* ctx) {
    u8 kind;
    s32 flags;
    u8 op;
    s32 value;
    EntityData* data;
    s32 result;
    s8 found;
    s32 mode;

    SCRIPT_READ8(kind);
    flags = func_8003BE8C_inline();
    op = flags & 0x7F;
    value = func_8003BF24_inline() << 12;
    data = ctx->unk44->data;
    mode = flags & 0x80;
    if (kind == 0x18) {
        if (data->props.unk45 == -1) {
            result = func_80018FC4(&data->pathState, mode | 1);
        } else {
            result = func_80018FC4(&data->pathState, mode | 2);
        }
    } else if (kind == 0x19) {
        if (data->props.unk45 == -1) {
            result = func_80018FC4(&data->pathState, mode | 2);
        } else {
            result = func_80018FC4(&data->pathState, mode | 1);
        }
    } else {
        result = func_80018FC4(&data->pathState, mode | 3);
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
