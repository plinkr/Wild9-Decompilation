// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003469C(ScriptCtx* ctx) {
    u8 count;
    u8 flags;
    s32 value;
    Entity* ent;
    Entity* node;

    count = func_8003BE8C_inline();
    flags = func_8003BE8C_inline();
    value = func_8003BEA8_inline();
    ent = ctx->unk44;
    if (flags & 0x80) {
        // !FAKE: a u16 `value` gives the lhu too, but adds a register copy.
        value = ctx->unk8[value] & 0xFFFF;
        flags &= 0x7F;
    }
    node = ent->unk8;
    while (count-- != 0) {
        if (node == NULL) {
            break;
        }
        node = node->next;
    }
    if (node == NULL) {
        D_80077558++;
        return 1;
    }
    if (flags & 1) {
        node->unk38 = value;
    }
    if (flags & 2) {
        node->unk3A = value;
    }
    if (flags & 4) {
        node->unk3C = value;
    }
    return 1;
}
