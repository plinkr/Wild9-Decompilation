// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_800335F0(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    u8 mode;
    s32 anim;
    s16 frame;
    s8 result = 0;

    D_8007782C_READ8(mode);
    anim = func_8003BE8C_inline();
    frame = func_8003BEA8_inline();
    switch (mode) {
    case 0:
        if (func_800335B0(ent, anim, frame)) {
            result = 1;
        }
        break;

    case 1:
        if (!func_800335B0(ent, anim, frame)) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
