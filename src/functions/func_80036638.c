// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80036638(ScriptCtx* ctx) {
    s32 result = 0;
    u8 mode = func_8003BE8C_inline();
    s32 value = func_8003BF24_inline();
    EntityData* data = ctx->unk44->data;
    func_80033908_Obj* obj = &data->unk190;

    value <<= 12;
    switch (mode) {
    case 4:
        if (obj->unkAC < value) {
            result = 1;
        }
        break;
    case 5:
        if (obj->unkAC <= value) {
            result = 1;
        }
        break;
    case 6:
        if (obj->unkAC > value) {
            result = 1;
        }
        break;
    case 7:
        if (obj->unkAC >= value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
