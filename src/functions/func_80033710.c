// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80033710(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* other;
    u8 op;
    s8 result;

    op = *g_ScriptPc;
    g_ScriptPc += 4;
    result = 0;
    if (data->target.entity != NULL) {
        other = data->target.entity->data;
        if (other->generation == data->target.generation) {
            switch (op) {
            case 0x10:
                if (data->pathState.pathIndex == other->pathState.pathIndex) {
                    result = 1;
                }
                break;

            case 0x11:
                if (data->pathState.pathIndex != other->pathState.pathIndex) {
                    result = 1;
                }
                break;
            }
        }
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
