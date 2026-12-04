// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "script.h"

// Script opcode: stores a halfword (or the register it names, flag 0x40) into
// field `flags & 0x3F` of node `index` of the ATX2 list, of every node when
// `index` is negative; flag 0x80 picks the level's list over the object's.
s32 func_8003ABF4(ScriptCtx* ctx) {
    s32 flags;
    s32 index;
    s32 value;
    EntityData* data;
    s32 count;
    func_8003ABF4_Node* node;

    flags = func_8003BE8C_inline();
    index = func_8003BF08_inline();
    value = func_8003BF24_inline();
    data = ctx->unk44->data;
    if (flags & 0x80) {
        count = D_80077810;
        node = D_800778C4;
    } else {
        count = data->unk3F4;
        node = data->unk3F0;
    }
    if (index >= count) {
        return 1;
    }
    if (index >= 0) {
        while (index != 0) {
            node = node->next;
            index--;
        }
        count = index + 1;
    } else {
        index = 0;
    }
    if (flags & 0x40) {
        value = ctx->unk8[value];
    }
    for (; index < count; index++, node = node->next) {
        switch (flags & 0x3F) {
        case 0:
            node->unk8 = value;
            node->unk4 |= 1;
            break;
        case 1:
            node->unkA = value;
            break;
        case 2:
            node->unkC = value;
            node->unk4 |= 1;
            break;
        case 3:
            node->unkE = value;
            node->unk4 |= 1;
            break;
        case 4:
            node->unk10 = value;
            break;
        case 5:
            node->unk12 = value;
            break;
        }
    }
    return 1;
}
