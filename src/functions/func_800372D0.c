// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_800372D0(ScriptCtx* ctx) {
    s32 result = 0;
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C_inline();
    u8 field = func_8003BE8C_inline();
    u8 op = func_8003BE8C_inline();
    s32 value = func_8003BF48_inline();
    s32 var;

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        var = func_80036C18(ent->data, field);
        switch (op) {
        case 2:
            if (var == value) {
                result = 1;
            }
            break;
        case 3:
            if (var != value) {
                result = 1;
            }
            break;
        case 4:
            if (var < value) {
                result = 1;
            }
            break;
        case 5:
            if (var <= value) {
                result = 1;
            }
            break;
        case 6:
            if (var > value) {
                result = 1;
            }
            break;
        case 7:
            if (var >= value) {
                result = 1;
            }
            break;
        }
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
