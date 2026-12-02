// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80033710(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* other;
    u8 op;
    s8 result;

    op = *D_8007782C;
    D_8007782C += 4;
    result = 0;
    if (data->unk3B4.unk0 != NULL) {
        other = data->unk3B4.unk0->data;
        if (other->unk0 == data->unk3B4.unk8) {
            switch (op) {
            case 0x10:
                if (data->unk2CC.unkC == other->unk2CC.unkC) {
                    result = 1;
                }
                break;

            case 0x11:
                if (data->unk2CC.unkC != other->unk2CC.unkC) {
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
