// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80034788(ScriptCtx* ctx) {
    Entity* node = ctx->unk44->parts;
    u8 count;
    u8 mode;

    count = func_8003BE8C_inline();
    mode = func_8003BE8C_inline();
    while (count-- != 0) {
        if (node == NULL) {
            return 1;
        }
        node = node->next;
    }
    if (node == NULL) {
        return 1;
    }
    switch (mode) {
    case 0:
        node->unkC.half[0] |= PART_HIDE;
        break;

    case 1:
        node->unkC.half[0] &= ~PART_HIDE;
        break;
    }
    return 1;
}
