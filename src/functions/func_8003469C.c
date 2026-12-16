// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003469C(ScriptCtx* ctx) {
    u8 count;
    u8 flags;
    u16 value;
    Entity* ent;
    Entity* node;

    count = func_8003BE8C_inline();
    flags = func_8003BE8C_inline();
    value = func_8003BEA8_inline();
    ent = ctx->unk44;
    if (flags & 0x80) {
        value = ctx->unk8[value];
        flags &= 0x7F;
    }
    node = ent->parts;
    while (count-- != 0) {
        if (node == NULL) {
            break;
        }
        node = node->next;
    }
    if (node == NULL) {
        g_ErrorCount++;
        return 1;
    }
    if (flags & 1) {
        node->unk38.half[0] = value;
    }
    if (flags & 2) {
        node->unk38.half[1] = value;
    }
    if (flags & 4) {
        node->unk3C = value;
    }
    return 1;
}
