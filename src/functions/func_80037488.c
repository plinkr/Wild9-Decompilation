// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_80037488(ScriptCtx* ctx) {
    s32 result = 0;
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C_inline();
    u8 field = func_8003BE8C_inline();
    u8 mode = func_8003BE8C_inline();
    s32 mask = func_8003BF48_inline();
    s32 bits;

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        bits = func_80036C18(ent->data, field) & mask;
        switch (mode) {
        case 1:
            if (bits != 0) {
                result = 1;
            }
            break;
        case 0:
            if (bits == 0) {
                result = 1;
            }
            break;
        case 2:
            if (bits == mask) {
                result = 1;
            }
            break;
        case 3:
            if (bits != mask) {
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
